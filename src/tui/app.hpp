#pragma once

#include "data/bible_data.hpp"
#include "search/search_engine.hpp"
#include "state/app_state.hpp"
#include "text/word_wrap.hpp"
#include "tui/font_zoom.hpp"
#include "tui/input.hpp"
#include "tui/terminal.hpp"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace bible::tui {

class App {
public:
    App(const BibleDataset& ds, const search::SearchEngine& engine, std::string state_path);

    int run();

private:
    enum class Mode {
        Reading,
        InputChapter,
        InputBook,
        InputSearch,
        SearchResults
    };

    void load_initial_state();
    void persist_state() const;
    void relayout(bool keep_verse_position);
    void go_to(uint16_t book_num, uint16_t chapter_num, uint16_t target_verse = 1,
               uint16_t line_offset = 0, bool keep_search_highlight = false);
    void next_chapter();
    void prev_chapter();
    void next_book();
    void prev_book();
    void scroll_by(int delta);
    void sync_top_verse_from_scroll();
    void clamp_scroll();

    void handle_event(const KeyEvent& ev);
    void handle_reading_key(const KeyEvent& ev);
    void handle_chapter_input_key(const KeyEvent& ev);
    void handle_book_input_key(const KeyEvent& ev);
    void handle_search_input_key(const KeyEvent& ev);
    void handle_search_results_key(const KeyEvent& ev);

    void open_chapter_prompt();
    void open_book_prompt();
    void open_search_prompt();
    void apply_zoom(int delta);
    void reset_zoom();
    void update_book_candidates();
    void execute_search();
    void jump_to_search_hit(size_t idx);

    void render();
    void render_reading_area(std::string& out, size_t content_rows, size_t cols) const;
    void render_search_results(std::string& out, size_t content_rows, size_t cols) const;
    void render_book_picker_overlay(std::string& out, size_t content_rows, size_t cols) const;
    void render_prompt_bar(std::string& out, size_t row_1based, size_t cols,
                           size_t& cursor_row, size_t& cursor_col) const;
    void render_status_bar(std::string& out, size_t row_1based, size_t cols) const;

    const BibleDataset& ds_;
    const search::SearchEngine& engine_;
    std::string state_path_;

    Terminal term_;
    FontZoom font_zoom_;
    TermSize term_size_;
    bool running_ = true;
    Mode mode_ = Mode::Reading;

    // Reading position
    uint16_t cur_book_ = 1;
    uint16_t cur_chapter_ = 1;
    uint16_t top_verse_ = 1;
    uint16_t verse_line_offset_ = 0;
    size_t scroll_line_ = 0;
    std::vector<WrappedLine> lines_;

    // Prompt input state
    std::string input_buf_;
    std::string error_msg_;
    std::vector<uint16_t> book_candidates_;
    size_t book_selected_ = 0;

    // Search state
    std::string last_query_;
    search::SearchResponse search_resp_;
    size_t search_selected_ = 0;
    size_t search_scroll_ = 0;
    uint32_t highlighted_verse_id_ = kNoVerseId;
    std::vector<search::HighlightSpan> active_highlights_;
};

} // namespace bible::tui
