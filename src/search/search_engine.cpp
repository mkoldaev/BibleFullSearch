#include "search/search_engine.hpp"
#include "search/ru_stemmer.hpp"
#include "text/utf8.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <unordered_set>

namespace bible::search {

namespace {

struct RawToken {
    size_t byte_start;
    size_t byte_len;
    std::string lower;
};

std::vector<RawToken> tokenize_text(std::string_view text, bool split_cjk) {
    std::vector<RawToken> tokens;
    size_t pos = 0;
    while (pos < text.size()) {
        size_t start = pos;
        char32_t cp = utf8::decode_next(text, pos);
        if (!utf8::is_word_char(cp)) {
            continue;
        }
        if (split_cjk && utf8::is_cjk_ideograph(cp)) {
            std::string lower;
            utf8::append_codepoint(lower, utf8::to_lower(cp, true));
            tokens.push_back({start, pos - start, std::move(lower)});
            continue;
        }
        std::string lower;
        utf8::append_codepoint(lower, utf8::to_lower(cp, true));
        size_t end = pos;
        while (pos < text.size()) {
            size_t prev = pos;
            char32_t c2 = utf8::decode_next(text, pos);
            if (!utf8::is_word_char(c2) || (split_cjk && utf8::is_cjk_ideograph(c2))) {
                pos = prev;
                break;
            }
            utf8::append_codepoint(lower, utf8::to_lower(c2, true));
            end = pos;
        }
        tokens.push_back({start, end - start, std::move(lower)});
    }
    return tokens;
}

bool starts_with(std::string_view s, std::string_view prefix) noexcept {
    return s.size() >= prefix.size() && s.substr(0, prefix.size()) == prefix;
}

std::string trim_spaces(std::string_view s) {
    size_t b = 0;
    while (b < s.size() && (s[b] == ' ' || s[b] == '\t' || s[b] == '\r' || s[b] == '\n')) {
        ++b;
    }
    size_t e = s.size();
    while (e > b && (s[e - 1] == ' ' || s[e - 1] == '\t' || s[e - 1] == '\r' || s[e - 1] == '\n')) {
        --e;
    }
    return std::string(s.substr(b, e - b));
}

// Find all case- and yo-insensitive substring occurrences in original UTF-8 text,
// returning exact byte spans in `orig`.
std::vector<HighlightSpan> find_phrase_spans(std::string_view orig, std::string_view needle_lower) {
    std::vector<HighlightSpan> spans;
    if (needle_lower.empty()) {
        return spans;
    }

    // Build normalized lowercase string along with original byte offset per codepoint
    std::string norm;
    norm.reserve(orig.size());
    std::vector<size_t> norm_to_orig;
    norm_to_orig.reserve(orig.size() + 1);

    size_t pos = 0;
    while (pos < orig.size()) {
        size_t orig_pos = pos;
        char32_t cp = utf8::decode_next(orig, pos);
        char32_t lcp = utf8::to_lower(cp, true);
        size_t before = norm.size();
        utf8::append_codepoint(norm, lcp);
        for (size_t k = before; k < norm.size(); ++k) {
            norm_to_orig.push_back(orig_pos);
        }
    }
    norm_to_orig.push_back(orig.size());

    size_t search_pos = 0;
    while (search_pos + needle_lower.size() <= norm.size()) {
        size_t found = norm.find(needle_lower, search_pos);
        if (found == std::string::npos) {
            break;
        }
        size_t o_start = norm_to_orig[found];
        size_t o_end = norm_to_orig[found + needle_lower.size()];
        if (o_end > o_start) {
            spans.push_back({o_start, o_end - o_start});
        }
        search_pos = found + needle_lower.size();
    }
    return spans;
}

void merge_spans(std::vector<HighlightSpan>& spans) {
    if (spans.size() <= 1) {
        return;
    }
    std::sort(spans.begin(), spans.end(), [](const HighlightSpan& a, const HighlightSpan& b) {
        if (a.byte_start != b.byte_start) return a.byte_start < b.byte_start;
        return a.byte_len > b.byte_len;
    });
    std::vector<HighlightSpan> merged;
    merged.reserve(spans.size());
    for (const auto& sp : spans) {
        if (merged.empty() || sp.byte_start > merged.back().byte_start + merged.back().byte_len) {
            merged.push_back(sp);
        } else {
            size_t end_cur = merged.back().byte_start + merged.back().byte_len;
            size_t end_new = sp.byte_start + sp.byte_len;
            if (end_new > end_cur) {
                merged.back().byte_len = end_new - merged.back().byte_start;
            }
        }
    }
    spans = std::move(merged);
}

} // namespace

SearchEngine::SearchEngine(const BibleDataset& dataset, bool async_build) : ds_(dataset) {
    if (async_build) {
        bg_thread_ = std::thread([this]() { build_index(); });
    } else {
        build_index();
    }
}

SearchEngine::~SearchEngine() {
    stop_requested_.store(true, std::memory_order_relaxed);
    if (bg_thread_.joinable()) {
        bg_thread_.join();
    }
}

void SearchEngine::ensure_indexed() const {
    if (index_ready_.load(std::memory_order_acquire)) {
        return;
    }
    std::unique_lock<std::mutex> lk(ready_mu_);
    ready_cv_.wait(lk, [this]() { return index_ready_.load(std::memory_order_acquire); });
}

size_t SearchEngine::indexed_terms() const {
    ensure_indexed();
    return stem_index_.size();
}

void SearchEngine::build_index() {
    const uint32_t n = ds_.verse_count;
    doc_len_.assign(n, 0);
    stem_index_.reserve(32768);
    exact_index_.reserve(65536);

    uint64_t total_tokens = 0;
    std::unordered_map<std::string, uint16_t> verse_stems;
    std::unordered_set<std::string> verse_exact;

    for (uint32_t vid = 0; vid < n; ++vid) {
        if ((vid & 0xFF) == 0 && stop_requested_.load(std::memory_order_relaxed)) {
            return;
        }
        auto tokens = tokenize_text(ds_.verse_text(vid), ds_.is_cjk);
        doc_len_[vid] = static_cast<uint16_t>(std::min<size_t>(tokens.size(), 65535));
        total_tokens += tokens.size();

        verse_stems.clear();
        verse_exact.clear();
        for (const auto& tok : tokens) {
            if (tok.lower.empty()) continue;
            verse_exact.insert(tok.lower);
            std::string st = ds_.use_ru_stemmer ? stem_russian(tok.lower) : tok.lower;
            verse_stems[st] += 1;
        }
        for (const auto& [st, tf] : verse_stems) {
            stem_index_[st].push_back({vid, tf});
        }
        for (const auto& ex : verse_exact) {
            exact_index_[ex].push_back(vid);
        }
    }

    if (stop_requested_.load(std::memory_order_relaxed)) {
        return;
    }

    avg_doc_len_ = n > 0 ? static_cast<double>(total_tokens) / static_cast<double>(n) : 1.0;

    sorted_vocab_.reserve(exact_index_.size());
    for (const auto& [word, _] : exact_index_) {
        sorted_vocab_.push_back(word);
    }
    std::sort(sorted_vocab_.begin(), sorted_vocab_.end());

    {
        std::lock_guard<std::mutex> lk(ready_mu_);
        index_ready_.store(true, std::memory_order_release);
    }
    ready_cv_.notify_all();
}

std::vector<SearchEngine::QueryTerm> SearchEngine::parse_terms(std::string_view q) const {
    std::vector<QueryTerm> terms;
    size_t pos = 0;
    while (pos < q.size()) {
        size_t start = pos;
        char32_t cp = utf8::decode_next(q, pos);
        if (!utf8::is_word_char(cp)) {
            continue;
        }
        if (ds_.is_cjk && utf8::is_cjk_ideograph(cp)) {
            std::string lower;
            utf8::append_codepoint(lower, utf8::to_lower(cp, true));
            QueryTerm qt;
            qt.lower = lower;
            qt.stem = std::move(lower);
            qt.is_prefix = false;
            terms.push_back(std::move(qt));
            continue;
        }
        std::string lower;
        utf8::append_codepoint(lower, utf8::to_lower(cp, true));
        bool is_prefix = false;
        while (pos < q.size()) {
            size_t prev = pos;
            char32_t c2 = utf8::decode_next(q, pos);
            if (c2 == '*') {
                is_prefix = true;
                break;
            }
            if (!utf8::is_word_char(c2) || (ds_.is_cjk && utf8::is_cjk_ideograph(c2))) {
                pos = prev;
                break;
            }
            utf8::append_codepoint(lower, utf8::to_lower(c2, true));
        }
        (void)start;
        if (!lower.empty()) {
            QueryTerm qt;
            qt.lower = std::move(lower);
            qt.stem = ds_.use_ru_stemmer ? stem_russian(qt.lower) : qt.lower;
            qt.is_prefix = is_prefix;
            terms.push_back(std::move(qt));
        }
    }
    return terms;
}

std::vector<HighlightSpan> SearchEngine::compute_highlights(
    std::string_view verse_text,
    const std::vector<QueryTerm>& terms,
    const std::string& exact_phrase_lower
) const {
    if (!exact_phrase_lower.empty()) {
        return find_phrase_spans(verse_text, exact_phrase_lower);
    }
    std::vector<HighlightSpan> spans;
    auto tokens = tokenize_text(verse_text, ds_.is_cjk);
    for (const auto& tok : tokens) {
        std::string st = ds_.use_ru_stemmer ? stem_russian(tok.lower) : tok.lower;
        for (const auto& qt : terms) {
            bool matched = false;
            if (qt.is_prefix) {
                matched = starts_with(tok.lower, qt.lower);
            } else {
                matched = (tok.lower == qt.lower) ||
                          (st == qt.stem) ||
                          starts_with(tok.lower, qt.lower);
            }
            if (matched) {
                spans.push_back({tok.byte_start, tok.byte_len});
                break;
            }
        }
    }
    merge_spans(spans);
    return spans;
}

std::vector<HighlightSpan> SearchEngine::highlight_verse(uint32_t verse_id, std::string_view query) const {
    if (verse_id >= ds_.verse_count) {
        return {};
    }
    std::string trimmed = trim_spaces(query);
    if (trimmed.empty()) {
        return {};
    }
    if (trimmed.size() >= 2 && trimmed.front() == '"' && trimmed.back() == '"') {
        std::string phrase = utf8::to_lower_string(trimmed.substr(1, trimmed.size() - 2), true);
        return find_phrase_spans(ds_.verse_text(verse_id), phrase);
    }
    auto terms = parse_terms(trimmed);
    return compute_highlights(ds_.verse_text(verse_id), terms, "");
}

SearchResponse SearchEngine::search(std::string_view query, size_t max_results) const {
    const auto t0 = std::chrono::steady_clock::now();
    SearchResponse resp;
    resp.query = trim_spaces(query);
    if (resp.query.empty()) {
        return resp;
    }

    // 1. Exact phrase search when enclosed in double quotes: "..."
    if (resp.query.size() >= 2 && resp.query.front() == '"' && resp.query.back() == '"') {
        std::string phrase_lower = utf8::to_lower_string(
            resp.query.substr(1, resp.query.size() - 2), true
        );
        if (!phrase_lower.empty()) {
            for (uint32_t vid = 0; vid < ds_.verse_count; ++vid) {
                auto spans = find_phrase_spans(ds_.verse_text(vid), phrase_lower);
                if (!spans.empty()) {
                    ++resp.total_matches;
                    if (resp.hits.size() < max_results) {
                        const auto& v = ds_.verses[vid];
                        resp.hits.push_back({
                            vid,
                            static_cast<uint16_t>(v.book_index + 1),
                            v.chapter_num,
                            v.verse_num,
                            static_cast<double>(spans.size()) * 10.0,
                            std::move(spans)
                        });
                    }
                }
            }
        }
        const auto t1 = std::chrono::steady_clock::now();
        resp.elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        return resp;
    }

    auto terms = parse_terms(resp.query);
    if (terms.empty()) {
        return resp;
    }

    ensure_indexed();

    const double N = static_cast<double>(ds_.verse_count);
    constexpr double k1 = 1.2;
    constexpr double b = 0.75;

    // Collect candidate postings per term (verse_id -> term BM25 score)
    std::vector<std::unordered_map<uint32_t, double>> per_term_scores(terms.size());

    for (size_t ti = 0; ti < terms.size(); ++ti) {
        const auto& qt = terms[ti];
        auto& scores = per_term_scores[ti];

        auto add_prefix_matches = [&](const std::string& pref, double weight) {
            auto it = std::lower_bound(sorted_vocab_.begin(), sorted_vocab_.end(), pref);
            size_t vocab_checked = 0;
            while (it != sorted_vocab_.end() && starts_with(*it, pref) && vocab_checked < 400) {
                auto eit = exact_index_.find(*it);
                if (eit != exact_index_.end()) {
                    double df = static_cast<double>(eit->second.size());
                    double idf = std::log((N - df + 0.5) / (df + 0.5) + 1.0);
                    for (uint32_t vid : eit->second) {
                        double dl = static_cast<double>(doc_len_[vid]);
                        double denom = 1.0 + k1 * (1.0 - b + b * dl / avg_doc_len_);
                        double sc = weight * idf * (1.0 + k1) / denom;
                        auto& cur = scores[vid];
                        if (sc > cur) cur = sc;
                    }
                }
                ++it;
                ++vocab_checked;
            }
        };

        if (qt.is_prefix) {
            add_prefix_matches(qt.lower, 1.0);
        } else {
            auto sit = stem_index_.find(qt.stem);
            if (sit != stem_index_.end()) {
                const auto& plist = sit->second;
                double df = static_cast<double>(plist.size());
                double idf = std::log((N - df + 0.5) / (df + 0.5) + 1.0);
                for (const auto& p : plist) {
                    double tf = static_cast<double>(p.tf);
                    double dl = static_cast<double>(doc_len_[p.verse_id]);
                    double sc = idf * (tf * (k1 + 1.0)) /
                                (tf + k1 * (1.0 - b + b * dl / avg_doc_len_));
                    scores[p.verse_id] = sc;
                }
            }
            // Exact form boost
            auto eit = exact_index_.find(qt.lower);
            if (eit != exact_index_.end()) {
                for (uint32_t vid : eit->second) {
                    scores[vid] += 0.6;
                }
            }
            // If stem gave nothing (e.g., user typed a partial root like "благодат"), try prefix match
            if (scores.empty() && qt.lower.size() >= 4) {
                add_prefix_matches(qt.lower, 0.85);
            }
        }
    }

    // Strict AND intersection across all query terms
    std::vector<std::pair<uint32_t, double>> candidates;
    {
        // Pick smallest posting map to iterate over
        size_t min_idx = 0;
        for (size_t i = 1; i < per_term_scores.size(); ++i) {
            if (per_term_scores[i].size() < per_term_scores[min_idx].size()) {
                min_idx = i;
            }
        }
        for (const auto& [vid, base_sc] : per_term_scores[min_idx]) {
            double total_sc = base_sc;
            bool ok = true;
            for (size_t i = 0; i < per_term_scores.size(); ++i) {
                if (i == min_idx) continue;
                auto it = per_term_scores[i].find(vid);
                if (it == per_term_scores[i].end()) {
                    ok = false;
                    break;
                }
                total_sc += it->second;
            }
            if (ok) {
                candidates.push_back({vid, total_sc});
            }
        }
    }

    // Fallback to OR (ranked by matched terms count + BM25) if strict AND yielded 0 hits on multi-word query
    if (candidates.empty() && terms.size() > 1) {
        resp.partial_fallback = true;
        std::unordered_map<uint32_t, std::pair<uint16_t, double>> union_map;
        for (const auto& m : per_term_scores) {
            for (const auto& [vid, sc] : m) {
                auto& entry = union_map[vid];
                entry.first += 1;
                entry.second += sc;
            }
        }
        candidates.reserve(union_map.size());
        for (const auto& [vid, pair_val] : union_map) {
            double weighted = static_cast<double>(pair_val.first) * 100.0 + pair_val.second;
            candidates.push_back({vid, weighted});
        }
    }

    // Phrase proximity bonus for multi-word queries
    std::string full_query_lower;
    if (terms.size() > 1 && !resp.partial_fallback) {
        full_query_lower = utf8::to_lower_string(resp.query, true);
        for (auto& [vid, sc] : candidates) {
            if (!find_phrase_spans(ds_.verse_text(vid), full_query_lower).empty()) {
                sc += 5.0;
            }
        }
    }

    // Fallback substring scan if inverted index found nothing (e.g., short partial substring)
    if (candidates.empty() && resp.query.size() >= 3) {
        std::string needle = utf8::to_lower_string(resp.query, true);
        for (uint32_t vid = 0; vid < ds_.verse_count; ++vid) {
            auto spans = find_phrase_spans(ds_.verse_text(vid), needle);
            if (!spans.empty()) {
                ++resp.total_matches;
                if (resp.hits.size() < max_results) {
                    const auto& v = ds_.verses[vid];
                    resp.hits.push_back({
                        vid,
                        static_cast<uint16_t>(v.book_index + 1),
                        v.chapter_num,
                        v.verse_num,
                        static_cast<double>(spans.size()),
                        std::move(spans)
                    });
                }
            }
        }
        const auto t1 = std::chrono::steady_clock::now();
        resp.elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        return resp;
    }

    resp.total_matches = candidates.size();

    // Sort by descending score, then canonical verse order
    std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
        if (std::abs(a.second - b.second) > 1e-6) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    const size_t limit = std::min(candidates.size(), max_results);
    resp.hits.reserve(limit);
    for (size_t i = 0; i < limit; ++i) {
        const uint32_t vid = candidates[i].first;
        const auto& v = ds_.verses[vid];
        resp.hits.push_back({
            vid,
            static_cast<uint16_t>(v.book_index + 1),
            v.chapter_num,
            v.verse_num,
            candidates[i].second,
            compute_highlights(ds_.verse_text(vid), terms, "")
        });
    }

    const auto t1 = std::chrono::steady_clock::now();
    resp.elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    return resp;
}

} // namespace bible::search
