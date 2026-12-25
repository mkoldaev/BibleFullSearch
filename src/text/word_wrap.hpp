#pragma once

#include "data/bible_data.hpp"

#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>
#include <vector>

namespace bible {

constexpr uint32_t kNoVerseId = std::numeric_limits<uint32_t>::max();

struct WrappedLine {
    uint32_t verse_id = kNoVerseId;
    uint16_t verse_num = 0;         // 0 for header / blank lines
    uint16_t line_in_verse = 0;     // 0 for first line of a verse
    std::string prefix;             // e.g. "  1  " or "     "
    std::string text;               // slice of verse text (or header text)
    size_t verse_byte_start = 0;    // byte start inside verse_text
    size_t verse_byte_len = 0;      // byte length inside verse_text
    bool is_header = false;
};

// Wrap a single verse text into visual lines fitting in max_cols terminal columns.
// Returns pairs of (byte_start, byte_len) slices in `text`.
struct LineSlice {
    size_t byte_start;
    size_t byte_len;
};

std::vector<LineSlice> wrap_utf8_text(std::string_view text, size_t max_cols);

// Format an entire chapter with proper word wrapping for the given terminal width.
std::vector<WrappedLine> layout_chapter(
    const BibleDataset& ds,
    uint16_t book_num,
    uint16_t chapter_num,
    size_t terminal_width
);

// Locate the visual line index corresponding to (verse_num, line_in_verse).
size_t find_line_for_verse(
    const std::vector<WrappedLine>& lines,
    uint16_t verse_num,
    uint16_t line_in_verse = 0
) noexcept;

} // namespace bible
