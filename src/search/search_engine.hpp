#pragma once

#include "data/bible_data.hpp"

#include <atomic>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <unordered_map>
#include <vector>

namespace bible::search {

struct HighlightSpan {
    size_t byte_start;
    size_t byte_len;
};

struct SearchHit {
    uint32_t verse_id;
    uint16_t book_num;    // 1..66
    uint16_t chapter_num; // 1..N
    uint16_t verse_num;   // 1..M
    double score;
    std::vector<HighlightSpan> highlights;
};

struct SearchResponse {
    std::string query;
    std::vector<SearchHit> hits;
    size_t total_matches = 0;
    double elapsed_ms = 0.0;
    bool partial_fallback = false;
};

class SearchEngine {
public:
    explicit SearchEngine(const BibleDataset& dataset, bool async_build = true);
    ~SearchEngine();

    SearchEngine(const SearchEngine&) = delete;
    SearchEngine& operator=(const SearchEngine&) = delete;

    // Wait until background index build finishes (no-op once ready).
    void ensure_indexed() const;

    // Execute full-text search:
    // - Quoted phrase: "да будет свет" -> exact case/yo-insensitive phrase match
    // - Multi-word query: бог есть любовь -> stemmed inverted index + BM25 + proximity/exact boosts
    // - Prefix term with '*': возлюб* -> prefix matching
    SearchResponse search(std::string_view query, size_t max_results = 500) const;

    // Recompute highlight spans for a specific verse against a query (used in reader view).
    std::vector<HighlightSpan> highlight_verse(uint32_t verse_id, std::string_view query) const;

    size_t indexed_terms() const;

private:
    struct Posting {
        uint32_t verse_id;
        uint16_t tf;
    };

    struct QueryTerm {
        std::string lower;
        std::string stem;
        bool is_prefix = false;
    };

    void build_index();
    std::vector<QueryTerm> parse_terms(std::string_view q) const;
    std::vector<HighlightSpan> compute_highlights(
        std::string_view verse_text,
        const std::vector<QueryTerm>& terms,
        const std::string& exact_phrase_lower
    ) const;

    const BibleDataset& ds_;
    std::unordered_map<std::string, std::vector<Posting>> stem_index_;
    std::unordered_map<std::string, std::vector<uint32_t>> exact_index_;
    std::vector<std::string> sorted_vocab_;
    std::vector<uint16_t> doc_len_;
    double avg_doc_len_ = 1.0;

    std::atomic<bool> stop_requested_{false};
    std::atomic<bool> index_ready_{false};
    mutable std::mutex ready_mu_;
    mutable std::condition_variable ready_cv_;
    std::thread bg_thread_;
};

} // namespace bible::search
