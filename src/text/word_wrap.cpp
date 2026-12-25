#include "text/word_wrap.hpp"
#include "i18n/ui_strings.hpp"
#include "text/utf8.hpp"

#include <algorithm>
#include <cstdio>

namespace bible {

namespace {

struct WordToken {
    size_t start;
    size_t len;
    size_t cols;
};

// Split a single overly long word into chunks that each fit into max_cols without breaking UTF-8.
void split_long_word(std::string_view text, size_t start, size_t len, size_t max_cols,
                     std::vector<LineSlice>& out) {
    size_t pos = start;
    const size_t end = start + len;
    while (pos < end) {
        size_t chunk_start = pos;
        size_t cols = 0;
        while (pos < end) {
            size_t prev = pos;
            char32_t cp = utf8::decode_next(text, pos);
            size_t w = static_cast<size_t>(utf8::codepoint_width(cp));
            if (cols > 0 && cols + w > max_cols) {
                pos = prev;
                break;
            }
            cols += w;
            if (cols >= max_cols) {
                break;
            }
        }
        if (pos == chunk_start) {
            utf8::decode_next(text, pos);
        }
        out.push_back({chunk_start, pos - chunk_start});
    }
}

bool is_cjk_closing_punct(char32_t cp) noexcept {
    return cp == 0x3001 || cp == 0x3002 || cp == 0xFF0C || cp == 0xFF0E ||
           cp == 0xFF1A || cp == 0xFF1B || cp == 0xFF1F || cp == 0xFF01 ||
           cp == 0x300D || cp == 0x300F || cp == 0xFF09 || cp == 0x201D || cp == 0x2019;
}

} // namespace

std::vector<LineSlice> wrap_utf8_text(std::string_view text, size_t max_cols) {
    std::vector<LineSlice> slices;
    if (max_cols < 4) {
        max_cols = 4;
    }

    // Tokenize into non-whitespace words (and individual CJK characters), preserving byte offsets.
    std::vector<WordToken> tokens;
    size_t pos = 0;
    while (pos < text.size()) {
        while (pos < text.size()) {
            size_t prev = pos;
            char32_t cp = utf8::decode_next(text, pos);
            if (!utf8::is_space(cp)) {
                pos = prev;
                break;
            }
        }
        if (pos >= text.size()) {
            break;
        }
        size_t wstart = pos;
        size_t wcols = 0;
        while (pos < text.size()) {
            size_t prev = pos;
            char32_t cp = utf8::decode_next(text, pos);
            if (utf8::is_space(cp)) {
                pos = prev;
                break;
            }
            if (utf8::is_cjk_ideograph(cp)) {
                if (wcols > 0) {
                    // Finish previous Latin/numeric token before CJK character
                    pos = prev;
                    break;
                }
                wcols += static_cast<size_t>(utf8::codepoint_width(cp));
                // Keep trailing CJK punctuation attached to this character so lines don't start with '。'
                while (pos < text.size()) {
                    size_t p2 = pos;
                    char32_t next_cp = utf8::decode_next(text, p2);
                    if (is_cjk_closing_punct(next_cp)) {
                        pos = p2;
                        wcols += static_cast<size_t>(utf8::codepoint_width(next_cp));
                    } else {
                        break;
                    }
                }
                break;
            }
            wcols += static_cast<size_t>(utf8::codepoint_width(cp));
            // Allow clean line break right after hyphen in compound words
            if (cp == '-' && pos < text.size()) {
                size_t peek = pos;
                char32_t next_cp = utf8::decode_next(text, peek);
                if (!utf8::is_space(next_cp) && wcols > 1) {
                    break;
                }
            }
        }
        tokens.push_back({wstart, pos - wstart, wcols});
    }

    if (tokens.empty()) {
        slices.push_back({0, 0});
        return slices;
    }

    size_t i = 0;
    while (i < tokens.size()) {
        const auto& first = tokens[i];
        if (first.cols > max_cols) {
            split_long_word(text, first.start, first.len, max_cols, slices);
            ++i;
            continue;
        }

        size_t line_start = first.start;
        size_t line_end = first.start + first.len;
        size_t line_cols = first.cols;
        ++i;

        while (i < tokens.size()) {
            const auto& tok = tokens[i];
            size_t gap_cols = (tok.start > line_end) ? 1 : 0;
            if (line_cols + gap_cols + tok.cols <= max_cols) {
                line_end = tok.start + tok.len;
                line_cols += gap_cols + tok.cols;
                ++i;
            } else {
                break;
            }
        }
        slices.push_back({line_start, line_end - line_start});
    }

    return slices;
}

std::vector<WrappedLine> layout_chapter(
    const BibleDataset& ds,
    uint16_t book_num,
    uint16_t chapter_num,
    size_t terminal_width
) {
    std::vector<WrappedLine> lines;
    const auto& book = ds.book(book_num);
    const auto& ch = ds.chapter(book_num, chapter_num);
    const auto& ui = get_ui_strings();

    const size_t safe_width = std::max<size_t>(terminal_width, 20);
    const size_t right_margin = (safe_width > 30) ? 1 : 0;
    const size_t usable_width = safe_width - right_margin;

    // Chapter header line
    {
        WrappedLine hdr;
        hdr.is_header = true;
        hdr.prefix = " ";
        std::string ch_s = std::to_string(ch.chapter_num);
        std::string total_s = std::to_string(book.chapter_count);
        hdr.text = format_ui(ui.chapter_hdr_tpl, {book.name, ch_s, total_s});
        lines.push_back(std::move(hdr));

        WrappedLine spacer;
        spacer.is_header = false;
        lines.push_back(std::move(spacer));
    }

    // Determine max verse number width for neat hanging indent
    uint16_t max_vnum = 1;
    for (uint16_t i = 0; i < ch.verse_count; ++i) {
        max_vnum = std::max(max_vnum, ds.verses[ch.first_verse + i].verse_num);
    }
    const size_t num_digits = (max_vnum >= 100) ? 3 : 2;
    const size_t prefix_cols = 1 + num_digits + 2; // " " + number + "  "
    const size_t text_cols = (usable_width > prefix_cols + 8) ? (usable_width - prefix_cols) : 8;
    const std::string cont_prefix(prefix_cols, ' ');

    for (uint16_t i = 0; i < ch.verse_count; ++i) {
        const uint32_t vid = ch.first_verse + i;
        const auto& v = ds.verses[vid];
        const std::string_view vtext = ds.verse_text(vid);

        auto slices = wrap_utf8_text(vtext, text_cols);
        char num_buf[16];
        std::snprintf(num_buf, sizeof(num_buf), " %*u  ", static_cast<int>(num_digits), v.verse_num);

        for (size_t li = 0; li < slices.size(); ++li) {
            WrappedLine wl;
            wl.verse_id = vid;
            wl.verse_num = v.verse_num;
            wl.line_in_verse = static_cast<uint16_t>(li);
            wl.prefix = (li == 0) ? std::string(num_buf) : cont_prefix;
            wl.verse_byte_start = slices[li].byte_start;
            wl.verse_byte_len = slices[li].byte_len;
            wl.text = std::string(vtext.substr(slices[li].byte_start, slices[li].byte_len));
            lines.push_back(std::move(wl));
        }
    }

    return lines;
}

size_t find_line_for_verse(
    const std::vector<WrappedLine>& lines,
    uint16_t verse_num,
    uint16_t line_in_verse
) noexcept {
    if (lines.empty()) {
        return 0;
    }
    if (verse_num <= 1 && line_in_verse == 0) {
        return 0;
    }
    size_t best_verse_start = 0;
    bool found_verse = false;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].verse_num == verse_num) {
            if (!found_verse) {
                best_verse_start = i;
                found_verse = true;
            }
            if (lines[i].line_in_verse == line_in_verse) {
                return i;
            }
        }
    }
    return found_verse ? best_verse_start : 0;
}

} // namespace bible
