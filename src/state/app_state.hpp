#pragma once

#include "data/bible_data.hpp"

#include <cstdint>
#include <string>

namespace bible {

struct ReadingState {
    uint16_t book = 1;               // 1..66
    uint16_t chapter = 1;            // 1..chapter_count
    uint16_t top_verse = 1;          // 1..verse_count
    uint16_t verse_line_offset = 0;  // visual line offset inside top_verse
    uint32_t scroll_line = 0;        // raw scroll line fallback
    int font_size = 0;               // 0 = terminal default; otherwise saved pt size (8..48)
    int zoom_level = 0;              // relative zoom steps (-4..+8) for headless/xterm fallback
};

// Resolve path to state file (respects BIBLE_SEARCH_STATE_FILE, XDG_STATE_HOME, HOME).
std::string default_state_file_path();

// Load state from disk. Returns (book=1, chapter=1, top_verse=1, offset=0) if not found.
ReadingState load_state(const BibleDataset& ds, const std::string& path = default_state_file_path());

// Atomically save state to disk. Returns true on success.
bool save_state(const ReadingState& state, const std::string& path = default_state_file_path());

} // namespace bible
