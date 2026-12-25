#include "tui/app.hpp"
#include "i18n/ui_strings.hpp"
#include "text/utf8.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iostream>

namespace bible::tui {

namespace {

// ANSI styling helpers (standard 16-color + bold/reverse for universal headless Linux/macOS support)
constexpr const char* kReset = "\x1b[0m";
constexpr const char* kDim = "\x1b[2m";
constexpr const char* kCyanBold = "\x1b[1;36m";
constexpr const char* kYellowBold = "\x1b[1;33m";
constexpr const char* kGreenBold = "\x1b[1;32m";
constexpr const char* kHighlight = "\x1b[1;30;43m";       // black bold on yellow background
constexpr const char* kSelectedRow = "\x1b[7m";           // reverse video
constexpr const char* kStatusBar = "\x1b[1;37;44m";       // white bold on blue
constexpr const char* kPromptBar = "\x1b[1;37;40m";       // white bold on black/dark
constexpr const char* kErrorStyle = "\x1b[1;37;41m";      // white bold on red

void move_to(std::string& out, size_t row_1based, size_t col_1based) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "\x1b[%zu;%zuH", row_1based, col_1based);
    out += buf;
}

void append_padded_line(std::string& out, std::string_view text, size_t cols) {
    std::string truncated = utf8::truncate(text, cols, false);
    out += truncated;
    size_t w = utf8::display_width(truncated);
    if (w < cols) {
        out.append(cols - w, ' ');
    }
}

void append_highlighted_slice(
    std::string& out,
    std::string_view slice_text,
    size_t slice_base_offset,
    const std::vector<search::HighlightSpan>& spans,
    const char* normal_style
) {
    if (spans.empty()) {
        out += slice_text;
        return;
    }
    const size_t slice_end = slice_base_offset + slice_text.size();
    size_t cur = slice_base_offset;
    for (const auto& sp : spans) {
        size_t s = std::max(sp.byte_start, slice_base_offset);
        size_t e = std::min(sp.byte_start + sp.byte_len, slice_end);
        if (e <= s) continue;
        if (s > cur) {
            out.append(slice_text.substr(cur - slice_base_offset, s - cur));
        }
        out += kHighlight;
        out.append(slice_text.substr(s - slice_base_offset, e - s));
        out += kReset;
        if (normal_style && normal_style[0] != '\0') {
            out += normal_style;
        }
        cur = e;
    }
    if (cur < slice_end) {
        out.append(slice_text.substr(cur - slice_base_offset, slice_end - cur));
    }
}

bool is_ascii_digits(std::string_view s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (c < '0' || c > '9') return false;
    }
    return true;
}

} // namespace

App::App(const BibleDataset& ds, const search::SearchEngine& engine, std::string state_path)
    : ds_(ds), engine_(engine), state_path_(std::move(state_path)), font_zoom_(term_) {}

void App::load_initial_state() {
    ReadingState st = load_state(ds_, state_path_);
    cur_book_ = st.book;
    cur_chapter_ = st.chapter;
    top_verse_ = st.top_verse;
    verse_line_offset_ = st.verse_line_offset;
    scroll_line_ = st.scroll_line;
    font_zoom_.restore(st.font_size, st.zoom_level);
    term_size_ = term_.size();
    relayout(true);
}

void App::persist_state() const {
    ReadingState st;
    st.book = cur_book_;
    st.chapter = cur_chapter_;
    st.top_verse = top_verse_;
    st.verse_line_offset = verse_line_offset_;
    st.scroll_line = static_cast<uint32_t>(scroll_line_);
    st.font_size = font_zoom_.font_size();
    st.zoom_level = font_zoom_.zoom_level();
    save_state(st, state_path_);
}

void App::relayout(bool keep_verse_position) {
    const auto scale = font_zoom_.text_scale();
    const size_t wrap_cols = (scale.cell_w > 1)
                                 ? std::max<size_t>(16, term_size_.cols / static_cast<size_t>(scale.cell_w))
                                 : term_size_.cols;
    lines_ = layout_chapter(ds_, cur_book_, cur_chapter_, wrap_cols);
    if (keep_verse_position) {
        scroll_line_ = find_line_for_verse(lines_, top_verse_, verse_line_offset_);
    }
    clamp_scroll();
    sync_top_verse_from_scroll();
}

void App::clamp_scroll() {
    size_t content_rows = (term_size_.rows > 1) ? (term_size_.rows - 1) : 1;
    const auto scale = font_zoom_.text_scale();
    const size_t step_h = static_cast<size_t>(std::max(1, scale.cell_h));
    size_t visible_lines = std::max<size_t>(1, content_rows / step_h);
    if (lines_.size() <= visible_lines) {
        scroll_line_ = 0;
    } else {
        size_t max_scroll = lines_.size() - visible_lines;
        if (scroll_line_ > max_scroll) {
            scroll_line_ = max_scroll;
        }
    }
}

void App::sync_top_verse_from_scroll() {
    if (lines_.empty()) {
        top_verse_ = 1;
        verse_line_offset_ = 0;
        return;
    }
    size_t idx = std::min(scroll_line_, lines_.size() - 1);
    // Find first verse line at or after scroll_line_
    for (size_t i = idx; i < lines_.size(); ++i) {
        if (lines_[i].verse_num > 0) {
            top_verse_ = lines_[i].verse_num;
            verse_line_offset_ = lines_[i].line_in_verse;
            return;
        }
    }
    top_verse_ = 1;
    verse_line_offset_ = 0;
}

void App::go_to(uint16_t book_num, uint16_t chapter_num, uint16_t target_verse,
                uint16_t line_offset, bool keep_search_highlight) {
    if (book_num < 1) book_num = 1;
    if (book_num > ds_.book_count) book_num = static_cast<uint16_t>(ds_.book_count);
    const auto& b = ds_.book(book_num);
    if (chapter_num < 1) chapter_num = 1;
    if (chapter_num > b.chapter_count) chapter_num = b.chapter_count;

    cur_book_ = book_num;
    cur_chapter_ = chapter_num;
    top_verse_ = target_verse;
    verse_line_offset_ = line_offset;
    if (!keep_search_highlight) {
        highlighted_verse_id_ = kNoVerseId;
        active_highlights_.clear();
    }
    relayout(true);
    persist_state();
}

void App::next_chapter() {
    const auto& b = ds_.book(cur_book_);
    if (cur_chapter_ < b.chapter_count) {
        go_to(cur_book_, static_cast<uint16_t>(cur_chapter_ + 1), 1, 0, false);
    } else if (cur_book_ < ds_.book_count) {
        go_to(static_cast<uint16_t>(cur_book_ + 1), 1, 1, 0, false);
    }
}

void App::prev_chapter() {
    if (cur_chapter_ > 1) {
        go_to(cur_book_, static_cast<uint16_t>(cur_chapter_ - 1), 1, 0, false);
    } else if (cur_book_ > 1) {
        uint16_t prev_b = static_cast<uint16_t>(cur_book_ - 1);
        go_to(prev_b, ds_.book(prev_b).chapter_count, 1, 0, false);
    }
}

void App::next_book() {
    if (cur_book_ < ds_.book_count) {
        go_to(static_cast<uint16_t>(cur_book_ + 1), 1, 1, 0, false);
    }
}

void App::prev_book() {
    if (cur_book_ > 1) {
        go_to(static_cast<uint16_t>(cur_book_ - 1), 1, 1, 0, false);
    }
}

void App::scroll_by(int delta) {
    if (delta < 0) {
        size_t step = static_cast<size_t>(-delta);
        scroll_line_ = (scroll_line_ > step) ? (scroll_line_ - step) : 0;
    } else if (delta > 0) {
        scroll_line_ += static_cast<size_t>(delta);
    }
    clamp_scroll();
    sync_top_verse_from_scroll();
}

void App::open_chapter_prompt() {
    mode_ = Mode::InputChapter;
    input_buf_.clear();
    error_msg_.clear();
}

void App::open_book_prompt() {
    mode_ = Mode::InputBook;
    input_buf_.clear();
    error_msg_.clear();
    update_book_candidates();
    // Highlight current book by default
    for (size_t i = 0; i < book_candidates_.size(); ++i) {
        if (book_candidates_[i] == cur_book_) {
            book_selected_ = i;
            break;
        }
    }
}

void App::open_search_prompt() {
    mode_ = Mode::InputSearch;
    input_buf_ = last_query_;
    error_msg_.clear();
}

void App::apply_zoom(int delta) {
    font_zoom_.step(delta);
    term_size_ = term_.size();
    relayout(true);
    persist_state();
}

void App::reset_zoom() {
    font_zoom_.reset();
    term_size_ = term_.size();
    relayout(true);
    persist_state();
}

void App::update_book_candidates() {
    book_candidates_.clear();
    std::string q = utf8::to_lower_string(input_buf_, true);
    if (q.empty()) {
        for (uint16_t b = 1; b <= ds_.book_count; ++b) {
            book_candidates_.push_back(b);
        }
    } else if (is_ascii_digits(q)) {
        try {
            unsigned long num = std::stoul(q);
            if (num >= 1 && num <= ds_.book_count) {
                book_candidates_.push_back(static_cast<uint16_t>(num));
            }
        } catch (...) {
        }
        // Also match books whose number starts with digits (e.g., "1" -> 1, 10..19)
        for (uint16_t b = 1; b <= ds_.book_count; ++b) {
            std::string s = std::to_string(b);
            if (s != q && s.rfind(q, 0) == 0) {
                book_candidates_.push_back(b);
            }
        }
    } else {
        for (uint16_t b = 1; b <= ds_.book_count; ++b) {
            const auto& bm = ds_.book(b);
            std::string n1 = utf8::to_lower_string(bm.name, true);
            std::string n2 = utf8::to_lower_string(bm.short_name, true);
            if (n1.find(q) != std::string::npos || n2.find(q) != std::string::npos) {
                book_candidates_.push_back(b);
            }
        }
    }
    book_selected_ = 0;
}

void App::execute_search() {
    last_query_ = input_buf_;
    search_resp_ = engine_.search(last_query_, 500);
    search_selected_ = 0;
    search_scroll_ = 0;
    mode_ = Mode::SearchResults;
}

void App::jump_to_search_hit(size_t idx) {
    if (idx >= search_resp_.hits.size()) {
        return;
    }
    const auto& hit = search_resp_.hits[idx];
    search_selected_ = idx;
    highlighted_verse_id_ = hit.verse_id;
    active_highlights_ = hit.highlights;
    go_to(hit.book_num, hit.chapter_num, hit.verse_num, 0, true);
    // Keep 2 lines of context above the matched verse when possible
    if (scroll_line_ >= 2) {
        scroll_line_ -= 2;
        sync_top_verse_from_scroll();
    }
    persist_state();
    mode_ = Mode::Reading;
}

int App::run() {
    if (!term_.enter()) {
        std::cerr << get_ui_strings().err_tty_required;
        return 1;
    }

    term_size_ = term_.size();
    font_zoom_.probe_terminal();
    load_initial_state();
    render();

    InputReader reader(term_);
    while (running_ && !term_.termination_requested()) {
        KeyEvent ev = reader.next_event(50);
        if (ev.key == Key::None) {
            continue;
        }
        handle_event(ev);
        if (running_) {
            render();
        }
    }

    font_zoom_.sync_from_terminal();
    persist_state();
    term_.leave();
    return 0;
}

void App::handle_event(const KeyEvent& ev) {
    if (ev.key == Key::Resize) {
        font_zoom_.sync_from_terminal();
        term_size_ = term_.size();
        relayout(true);
        persist_state();
        return;
    }
    if (ev.key == Key::CtrlQ) {
        running_ = false;
        return;
    }

    // Global hotkeys work from any mode
    if (ev.key == Key::CtrlShiftC) {
        open_chapter_prompt();
        return;
    }
    if (ev.key == Key::CtrlShiftB) {
        open_book_prompt();
        return;
    }
    if (ev.key == Key::CtrlShiftF) {
        open_search_prompt();
        return;
    }
    if (ev.key == Key::ZoomIn) {
        apply_zoom(+1);
        return;
    }
    if (ev.key == Key::ZoomOut) {
        apply_zoom(-1);
        return;
    }
    if (ev.key == Key::ZoomReset) {
        reset_zoom();
        return;
    }

    switch (mode_) {
        case Mode::Reading:
            handle_reading_key(ev);
            break;
        case Mode::InputChapter:
            handle_chapter_input_key(ev);
            break;
        case Mode::InputBook:
            handle_book_input_key(ev);
            break;
        case Mode::InputSearch:
            handle_search_input_key(ev);
            break;
        case Mode::SearchResults:
            handle_search_results_key(ev);
            break;
    }
}

void App::handle_reading_key(const KeyEvent& ev) {
    const int raw_rows = std::max(1, static_cast<int>(term_size_.rows) - 3);
    const int step_h = std::max(1, font_zoom_.text_scale().cell_h);
    const int page_step = std::max(1, raw_rows / step_h);
    switch (ev.key) {
        case Key::Right:
            next_chapter();
            break;
        case Key::Left:
            prev_chapter();
            break;
        case Key::ShiftRight:
            next_book();
            break;
        case Key::ShiftLeft:
            prev_book();
            break;
        case Key::Up:
        case Key::MouseWheelUp:
            scroll_by(-1);
            break;
        case Key::Down:
        case Key::MouseWheelDown:
            scroll_by(1);
            break;
        case Key::PageUp:
            scroll_by(-page_step);
            break;
        case Key::PageDown:
            scroll_by(page_step);
            break;
        case Key::Home:
            scroll_line_ = 0;
            sync_top_verse_from_scroll();
            break;
        case Key::End:
            scroll_line_ = lines_.size();
            clamp_scroll();
            sync_top_verse_from_scroll();
            break;
        case Key::Escape:
            if (highlighted_verse_id_ != kNoVerseId) {
                highlighted_verse_id_ = kNoVerseId;
                active_highlights_.clear();
            }
            break;
        case Key::Char: {
            const std::string& ch = ev.utf8;
            if (ch == "q" || ch == "Q" || ch == "й" || ch == "Й") {
                running_ = false;
            } else if (ch == "c" || ch == "C" || ch == "с" || ch == "С") {
                open_chapter_prompt();
            } else if (ch == "b" || ch == "B" || ch == "и" || ch == "И") {
                open_book_prompt();
            } else if (ch == "f" || ch == "F" || ch == "/" || ch == "а" || ch == "А") {
                open_search_prompt();
            } else if (ch == "]" || ch == ">") {
                next_book();
            } else if (ch == "[" || ch == "<") {
                prev_book();
            } else if (ch == "+" || ch == "=") {
                apply_zoom(+1);
#ifdef BIBLE_PLATFORM_LINUX
            } else if (ch == "-" || ch == "_") {
#else
            } else if (ch == "-") {
#endif
                apply_zoom(-1);
            } else if (ch == "0") {
                reset_zoom();
            } else if (ch == "j") {
                scroll_by(1);
            } else if (ch == "k") {
                scroll_by(-1);
            } else if (ch == " ") {
                scroll_by(page_step);
            } else if (ch == "n" && !search_resp_.hits.empty()) {
                jump_to_search_hit((search_selected_ + 1) % search_resp_.hits.size());
            } else if (ch == "N" && !search_resp_.hits.empty()) {
                size_t prev = (search_selected_ == 0) ? (search_resp_.hits.size() - 1)
                                                      : (search_selected_ - 1);
                jump_to_search_hit(prev);
            } else if (ch == "r" && !search_resp_.hits.empty()) {
                mode_ = Mode::SearchResults;
            }
            break;
        }
        default:
            break;
    }
}

void App::handle_chapter_input_key(const KeyEvent& ev) {
    switch (ev.key) {
        case Key::Escape:
            mode_ = Mode::Reading;
            error_msg_.clear();
            break;
        case Key::Backspace:
            utf8::pop_back_char(input_buf_);
            error_msg_.clear();
            break;
        case Key::Enter: {
            if (input_buf_.empty()) {
                mode_ = Mode::Reading;
                return;
            }
            const auto& b = ds_.book(cur_book_);
            if (!is_ascii_digits(input_buf_)) {
                std::string max_s = std::to_string(b.chapter_count);
                error_msg_ = format_ui(get_ui_strings().err_enter_num_tpl, {max_s});
                return;
            }
            unsigned long num = 0;
            try {
                num = std::stoul(input_buf_);
            } catch (...) {
                num = 0;
            }
            if (num < 1 || num > b.chapter_count) {
                std::string max_s = std::to_string(b.chapter_count);
                error_msg_ = format_ui(get_ui_strings().err_chapter_range_tpl, {max_s});
                return;
            }
            go_to(cur_book_, static_cast<uint16_t>(num), 1, 0, false);
            mode_ = Mode::Reading;
            error_msg_.clear();
            break;
        }
        case Key::Char:
            if (ev.utf8.size() == 1 && ev.utf8[0] >= '0' && ev.utf8[0] <= '9' && input_buf_.size() < 4) {
                input_buf_ += ev.utf8;
                error_msg_.clear();
            }
            break;
        default:
            break;
    }
}

void App::handle_book_input_key(const KeyEvent& ev) {
    switch (ev.key) {
        case Key::Escape:
            mode_ = Mode::Reading;
            error_msg_.clear();
            break;
        case Key::Backspace:
            utf8::pop_back_char(input_buf_);
            error_msg_.clear();
            update_book_candidates();
            break;
        case Key::Up:
        case Key::MouseWheelUp:
            if (!book_candidates_.empty() && book_selected_ > 0) {
                --book_selected_;
            }
            break;
        case Key::Down:
        case Key::MouseWheelDown:
            if (!book_candidates_.empty() && book_selected_ + 1 < book_candidates_.size()) {
                ++book_selected_;
            }
            break;
        case Key::PageUp:
            book_selected_ = (book_selected_ > 8) ? (book_selected_ - 8) : 0;
            break;
        case Key::PageDown:
            if (!book_candidates_.empty()) {
                book_selected_ = std::min(book_selected_ + 8, book_candidates_.size() - 1);
            }
            break;
        case Key::Enter: {
            if (is_ascii_digits(input_buf_)) {
                unsigned long num = 0;
                try {
                    num = std::stoul(input_buf_);
                } catch (...) {
                    num = 0;
                }
                if (num < 1 || num > ds_.book_count) {
                    std::string max_s = std::to_string(ds_.book_count);
                    error_msg_ = format_ui(get_ui_strings().err_book_range_tpl, {max_s});
                    return;
                }
                go_to(static_cast<uint16_t>(num), 1, 1, 0, false);
                mode_ = Mode::Reading;
                error_msg_.clear();
                return;
            }
            if (!book_candidates_.empty()) {
                uint16_t chosen = book_candidates_[std::min(book_selected_, book_candidates_.size() - 1)];
                go_to(chosen, 1, 1, 0, false);
                mode_ = Mode::Reading;
                error_msg_.clear();
            } else {
                error_msg_ = get_ui_strings().err_book_not_found;
            }
            break;
        }
        case Key::Char:
            if (input_buf_.size() < 64) {
                input_buf_ += ev.utf8;
                error_msg_.clear();
                update_book_candidates();
            }
            break;
        default:
            break;
    }
}

void App::handle_search_input_key(const KeyEvent& ev) {
    switch (ev.key) {
        case Key::Escape:
            mode_ = Mode::Reading;
            error_msg_.clear();
            break;
        case Key::Tab:
        case Key::Down:
            if (!search_resp_.hits.empty()) {
                mode_ = Mode::SearchResults;
            }
            break;
        case Key::Backspace:
            utf8::pop_back_char(input_buf_);
            error_msg_.clear();
            break;
        case Key::Enter:
            if (input_buf_.empty()) {
                mode_ = Mode::Reading;
                return;
            }
            execute_search();
            break;
        case Key::Char:
            if (input_buf_.size() < 200) {
                input_buf_ += ev.utf8;
                error_msg_.clear();
            }
            break;
        default:
            break;
    }
}

void App::handle_search_results_key(const KeyEvent& ev) {
    const size_t list_rows = (term_size_.rows > 4) ? ((term_size_.rows - 3) / 2) : 1;
    switch (ev.key) {
        case Key::Escape:
            mode_ = Mode::Reading;
            break;
        case Key::Up:
        case Key::MouseWheelUp:
            if (search_selected_ > 0) {
                --search_selected_;
                if (search_selected_ < search_scroll_) {
                    search_scroll_ = search_selected_;
                }
            }
            break;
        case Key::Down:
        case Key::MouseWheelDown:
            if (search_selected_ + 1 < search_resp_.hits.size()) {
                ++search_selected_;
                if (search_selected_ >= search_scroll_ + list_rows) {
                    search_scroll_ = search_selected_ - list_rows + 1;
                }
            }
            break;
        case Key::PageUp:
            search_selected_ = (search_selected_ > list_rows) ? (search_selected_ - list_rows) : 0;
            if (search_selected_ < search_scroll_) {
                search_scroll_ = search_selected_;
            }
            break;
        case Key::PageDown:
            if (!search_resp_.hits.empty()) {
                search_selected_ = std::min(search_selected_ + list_rows, search_resp_.hits.size() - 1);
                if (search_selected_ >= search_scroll_ + list_rows) {
                    search_scroll_ = search_selected_ - list_rows + 1;
                }
            }
            break;
        case Key::Enter:
            if (!search_resp_.hits.empty()) {
                jump_to_search_hit(search_selected_);
            } else {
                open_search_prompt();
            }
            break;
        case Key::Char:
            if (ev.utf8 == "q" || ev.utf8 == "Q") {
                running_ = false;
            } else if (ev.utf8 == "f" || ev.utf8 == "/") {
                open_search_prompt();
            } else if (ev.utf8 == "j" && search_selected_ + 1 < search_resp_.hits.size()) {
                ++search_selected_;
                if (search_selected_ >= search_scroll_ + list_rows) {
                    search_scroll_ = search_selected_ - list_rows + 1;
                }
            } else if (ev.utf8 == "k" && search_selected_ > 0) {
                --search_selected_;
                if (search_selected_ < search_scroll_) {
                    search_scroll_ = search_selected_;
                }
            }
            break;
        default:
            break;
    }
}

void App::render_reading_area(std::string& out, size_t content_rows, size_t cols) const {
    const auto scale = font_zoom_.text_scale();
    const size_t effective_cols = (scale.cell_w > 1)
                                      ? std::max<size_t>(16, cols / static_cast<size_t>(scale.cell_w))
                                      : cols;

    // Kitty Text Sizing Protocol (OSC 66): native fractional & integer scaling over SSH
    if (scale.use_osc66) {
        const std::string meta = scale.osc66_meta();
        const size_t step_h = static_cast<size_t>(std::max(1, scale.cell_h));

        auto emit_osc66 = [&](std::string_view text) {
            if (text.empty()) return;
            out += "\x1b]66;";
            out += meta;
            out += ";";
            out += text;
            out += "\x1b\\";
        };

        auto emit_osc66_highlighted = [&](std::string_view slice_text,
                                          size_t slice_base_offset,
                                          const std::vector<search::HighlightSpan>& spans) {
            if (spans.empty()) {
                emit_osc66(slice_text);
                return;
            }
            const size_t slice_end = slice_base_offset + slice_text.size();
            size_t cur = slice_base_offset;
            for (const auto& sp : spans) {
                size_t s = std::max(sp.byte_start, slice_base_offset);
                size_t e = std::min(sp.byte_start + sp.byte_len, slice_end);
                if (e <= s) continue;
                if (s > cur) {
                    emit_osc66(slice_text.substr(cur - slice_base_offset, s - cur));
                }
                out += kHighlight;
                emit_osc66(slice_text.substr(s - slice_base_offset, e - s));
                out += kReset;
                cur = e;
            }
            if (cur < slice_end) {
                emit_osc66(slice_text.substr(cur - slice_base_offset, slice_end - cur));
            }
        };

        size_t screen_row = 1;
        size_t li = scroll_line_;
        while (screen_row + step_h - 1 <= content_rows) {
            for (size_t k = 0; k < step_h; ++k) {
                move_to(out, screen_row + k, 1);
                out += "\x1b[2K";
            }
            if (li < lines_.size()) {
                const auto& wl = lines_[li];
                move_to(out, screen_row, 1);
                if (wl.is_header) {
                    out += kCyanBold;
                    emit_osc66(utf8::truncate(wl.prefix + wl.text, effective_cols, true));
                    out += kReset;
                } else if (wl.verse_num > 0) {
                    const bool is_matched_verse = (wl.verse_id == highlighted_verse_id_);
                    if (wl.line_in_verse == 0) {
                        if (is_matched_verse) {
                            out += kGreenBold;
                            std::string p = wl.prefix;
                            if (!p.empty()) p[0] = '>';
                            emit_osc66(p);
                            out += kReset;
                        } else {
                            out += kYellowBold;
                            emit_osc66(wl.prefix);
                            out += kReset;
                        }
                    } else {
                        emit_osc66(wl.prefix);
                    }
                    if (is_matched_verse && !active_highlights_.empty()) {
                        emit_osc66_highlighted(wl.text, wl.verse_byte_start, active_highlights_);
                    } else {
                        emit_osc66(wl.text);
                    }
                }
            }
            screen_row += step_h;
            ++li;
        }
        while (screen_row <= content_rows) {
            move_to(out, screen_row, 1);
            out += "\x1b[2K";
            ++screen_row;
        }
        return;
    }

    const bool double_size = scale.use_decdhl;
    const bool bold_text = scale.bold;
    const char* clear_1x = (font_zoom_.backend() == FontBackend::None) ? "\x1b#5\x1b[2K" : "\x1b[2K";

    auto format_line = [&](const WrappedLine& wl, std::string& dst) {
        if (wl.is_header) {
            dst += kCyanBold;
            dst += utf8::truncate(wl.prefix + wl.text, effective_cols, true);
            dst += kReset;
            return;
        }
        if (wl.verse_num == 0) {
            return;
        }

        const bool is_matched_verse = (wl.verse_id == highlighted_verse_id_);
        if (wl.line_in_verse == 0) {
            if (is_matched_verse) {
                dst += kGreenBold;
                std::string p = wl.prefix;
                if (!p.empty()) p[0] = '>';
                dst += p;
                dst += kReset;
            } else {
                dst += kYellowBold;
                dst += wl.prefix;
                dst += kReset;
            }
        } else {
            dst += wl.prefix;
        }

        const char* text_style = bold_text ? "\x1b[1m" : "";
        if (bold_text) {
            dst += text_style;
        }
        if (is_matched_verse && !active_highlights_.empty()) {
            append_highlighted_slice(dst, wl.text, wl.verse_byte_start, active_highlights_, text_style);
        } else {
            dst += wl.text;
        }
        if (bold_text) {
            dst += kReset;
        }
    };

    if (!double_size) {
        for (size_t r = 0; r < content_rows; ++r) {
            move_to(out, r + 1, 1);
            out += clear_1x; // reset to normal 1x line & clear
            const size_t li = scroll_line_ + r;
            if (li >= lines_.size()) {
                continue;
            }
            format_line(lines_[li], out);
        }
        return;
    }

    // VT100 DECDHL 2x double-height / double-width rendering (works over SSH in Terminal.app, xterm, etc.)
    size_t screen_row = 1;
    size_t li = scroll_line_;
    std::string line_buf;
    line_buf.reserve(cols * 2);

    while (screen_row + 1 <= content_rows) {
        line_buf.clear();
        if (li < lines_.size()) {
            format_line(lines_[li], line_buf);
        }
        move_to(out, screen_row, 1);
        out += "\x1b#3\x1b[2K"; // top half of 2x line
        out += line_buf;
        out += kReset;

        move_to(out, screen_row + 1, 1);
        out += "\x1b#4\x1b[2K"; // bottom half of 2x line
        out += line_buf;
        out += kReset;

        screen_row += 2;
        ++li;
    }
    while (screen_row <= content_rows) {
        move_to(out, screen_row, 1);
        out += "\x1b#5\x1b[2K";
        ++screen_row;
    }
}

void App::render_book_picker_overlay(std::string& out, size_t content_rows, size_t cols) const {
    if (content_rows < 3) return;
    const size_t list_rows = std::min<size_t>(content_rows - 1, 14);
    const size_t start_row = content_rows - list_rows;

    size_t scroll = 0;
    if (book_selected_ >= list_rows) {
        scroll = book_selected_ - list_rows + 1;
    }

    const char* clear_1x = (font_zoom_.backend() == FontBackend::None) ? "\x1b#5\x1b[2K" : "\x1b[2K";

    // Header separator line
    move_to(out, start_row, 1);
    out += clear_1x;
    out += kCyanBold;
    std::string cnt_s = std::to_string(book_candidates_.size());
    std::string hdr = format_ui(get_ui_strings().book_picker_hdr_tpl, {cnt_s});
    append_padded_line(out, hdr, cols);
    out += kReset;

    for (size_t i = 0; i < list_rows; ++i) {
        move_to(out, start_row + 1 + i, 1);
        out += clear_1x;
        size_t idx = scroll + i;
        if (idx >= book_candidates_.size()) {
            continue;
        }
        uint16_t bnum = book_candidates_[idx];
        const auto& bm = ds_.book(bnum);
        char num_pad[8];
        std::snprintf(num_pad, sizeof(num_pad), "%2u", bnum);
        std::string ch_s = std::to_string(bm.chapter_count);
        std::string line_buf = format_ui(get_ui_strings().book_row_tpl, {num_pad, bm.name, ch_s});
        if (idx == book_selected_) {
            out += kSelectedRow;
            append_padded_line(out, line_buf, cols);
            out += kReset;
        } else {
            out += utf8::truncate(line_buf, cols, true);
        }
    }
}

void App::render_search_results(std::string& out, size_t content_rows, size_t cols) const {
    if (content_rows == 0) return;

    const char* clear_1x = (font_zoom_.backend() == FontBackend::None) ? "\x1b#5\x1b[2K" : "\x1b[2K";

    // Header line
    move_to(out, 1, 1);
    out += clear_1x;
    out += kCyanBold;
    const auto& ui = get_ui_strings();
    char ms_buf[32];
    std::snprintf(ms_buf, sizeof(ms_buf), "%.2f", search_resp_.elapsed_ms);
    std::string total_s = std::to_string(search_resp_.total_matches);
    std::string hdr_str = format_ui(
        ui.search_hdr_tpl,
        {
            search_resp_.query,
            total_s,
            search_resp_.partial_fallback ? ui.search_partial_tag : "",
            ms_buf
        }
    );
    out += utf8::truncate(hdr_str, cols, true);
    out += kReset;

    // Divider
    if (content_rows >= 2) {
        move_to(out, 2, 1);
        out += clear_1x;
        out += kDim;
        for (size_t i = 0; i < cols; ++i) out += "─";
        out += kReset;
    }

    if (search_resp_.hits.empty()) {
        if (content_rows >= 4) {
            move_to(out, 4, 1);
            out += clear_1x;
            out += ui.search_no_results;
        }
        for (size_t r = 5; r <= content_rows; ++r) {
            move_to(out, r, 1);
            out += clear_1x;
        }
        return;
    }

    // Render 2 lines per result: line 1 = address, line 2 = snippet with highlights
    size_t row = 3;
    size_t idx = search_scroll_;
    while (row + 1 <= content_rows) {
        if (idx >= search_resp_.hits.size()) {
            move_to(out, row, 1);
            out += clear_1x;
            ++row;
            continue;
        }
        const auto& hit = search_resp_.hits[idx];
        const auto& bm = ds_.book(hit.book_num);
        const bool selected = (idx == search_selected_);

        // Address row
        move_to(out, row, 1);
        out += clear_1x;
        char ref_buf[160];
        std::snprintf(ref_buf, sizeof(ref_buf), " %s %u:%u  (%zu/%zu)",
                      bm.name, hit.chapter_num, hit.verse_num,
                      idx + 1, search_resp_.hits.size());
        if (selected) {
            out += kSelectedRow;
            append_padded_line(out, ref_buf, cols);
            out += kReset;
        } else {
            out += kYellowBold;
            out += utf8::truncate(ref_buf, cols, true);
            out += kReset;
        }
        ++row;

        if (row > content_rows) break;

        // Snippet row with word highlights
        move_to(out, row, 1);
        out += clear_1x;
        std::string_view vtext = ds_.verse_text(hit.verse_id);
        const size_t avail = (cols > 4) ? (cols - 4) : cols;

        // Center snippet around first highlight if verse is longer than screen width
        size_t start_byte = 0;
        if (utf8::display_width(vtext) > avail && !hit.highlights.empty()) {
            size_t hpos = hit.highlights.front().byte_start;
            if (hpos > 40) {
                start_byte = hpos - 40;
                // Align to valid UTF-8 leading byte
                while (start_byte < vtext.size() &&
                       (static_cast<unsigned char>(vtext[start_byte]) & 0xC0) == 0x80) {
                    ++start_byte;
                }
                // Advance to next space for cleaner snippet start
                size_t sp = vtext.find(' ', start_byte);
                if (sp != std::string_view::npos && sp < hpos) {
                    start_byte = sp + 1;
                }
            }
        }

        std::string_view tail = vtext.substr(start_byte);
        std::string shown = utf8::truncate(tail, avail > 3 ? (avail - 3) : avail, false);
        bool prefix_dots = (start_byte > 0);
        bool suffix_dots = (shown.size() < tail.size());

        out += "   ";
        if (prefix_dots) out += "...";
        append_highlighted_slice(out, shown, start_byte, hit.highlights, "");
        if (suffix_dots) out += "...";

        ++row;
        ++idx;
    }
    while (row <= content_rows) {
        move_to(out, row, 1);
        out += clear_1x;
        ++row;
    }
}

void App::render_prompt_bar(std::string& out, size_t row_1based, size_t cols,
                            size_t& cursor_row, size_t& cursor_col) const {
    move_to(out, row_1based, 1);
    out += (font_zoom_.backend() == FontBackend::None) ? "\x1b#5\x1b[2K" : "\x1b[2K";

    const auto& ui = get_ui_strings();
    std::string label;
    if (mode_ == Mode::InputChapter) {
        const auto& b = ds_.book(cur_book_);
        std::string max_s = std::to_string(b.chapter_count);
        label = format_ui(ui.prompt_chapter_tpl, {b.name, max_s});
    } else if (mode_ == Mode::InputBook) {
        std::string max_s = std::to_string(ds_.book_count);
        label = format_ui(ui.prompt_book_tpl, {max_s});
    } else if (mode_ == Mode::InputSearch) {
        label = ui.prompt_search;
    }

    if (!error_msg_.empty()) {
        out += kErrorStyle;
        append_padded_line(out, " " + error_msg_ + " | " + label + input_buf_, cols);
        out += kReset;
    } else {
        out += kPromptBar;
        std::string full = label + input_buf_;
        append_padded_line(out, full, cols);
        out += kReset;
    }

    cursor_row = row_1based;
    size_t col_pos = 1 + utf8::display_width(label) + utf8::display_width(input_buf_);
    if (!error_msg_.empty()) {
        col_pos = 1 + utf8::display_width(" " + error_msg_ + " | " + label + input_buf_);
    }
    cursor_col = std::min(col_pos, cols);
}

void App::render_status_bar(std::string& out, size_t row_1based, size_t cols) const {
    move_to(out, row_1based, 1);
    out += (font_zoom_.backend() == FontBackend::None) ? "\x1b#5\x1b[2K" : "\x1b[2K";
    out += kStatusBar;

    const auto& ui = get_ui_strings();
    const auto& b = ds_.book(cur_book_);
    std::string bnum_s = std::to_string(b.number);
    std::string bcnt_s = std::to_string(ds_.book_count);
    std::string ch_s = std::to_string(cur_chapter_);
    std::string chcnt_s = std::to_string(b.chapter_count);
    std::string v_s = std::to_string(top_verse_);
    std::string left = format_ui(
        ui.status_left_tpl,
        {bnum_s, bcnt_s, b.name, ch_s, chcnt_s, ui.verse_word, v_s}
    );
    if (std::string z = font_zoom_.status_label(); !z.empty()) {
        left += " [" + z + "]";
    }

    std::string right = ui.status_hints;
    size_t lw = utf8::display_width(left);
    size_t rw = utf8::display_width(right);

    if (lw + rw + 2 <= cols) {
        out += left;
        out.append(cols - lw - rw, ' ');
        out += right;
    } else if (lw < cols) {
        out += left;
        out.append(cols - lw, ' ');
    } else {
        out += utf8::truncate(left, cols, true);
    }
    out += kReset;
}

void App::render() {
    const size_t cols = std::max<size_t>(term_size_.cols, 20);
    const size_t rows = std::max<size_t>(term_size_.rows, 5);
    const bool has_prompt = (mode_ == Mode::InputChapter ||
                             mode_ == Mode::InputBook ||
                             mode_ == Mode::InputSearch);
    const size_t status_row = rows;
    const size_t prompt_row = has_prompt ? (rows - 1) : 0;
    const size_t content_rows = has_prompt ? (rows - 2) : (rows - 1);

    std::string frame;
    frame.reserve(cols * rows * 2);
    frame += "\x1b[?25l"; // hide cursor during redraw

    if (mode_ == Mode::SearchResults) {
        render_search_results(frame, content_rows, cols);
    } else {
        render_reading_area(frame, content_rows, cols);
        if (mode_ == Mode::InputBook) {
            render_book_picker_overlay(frame, content_rows, cols);
        }
    }

    size_t cursor_row = 1;
    size_t cursor_col = 1;
    if (has_prompt) {
        render_prompt_bar(frame, prompt_row, cols, cursor_row, cursor_col);
    }

    // Bottom status bar with current book title and chapter is ALWAYS visible
    render_status_bar(frame, status_row, cols);

    if (has_prompt) {
        move_to(frame, cursor_row, cursor_col);
        frame += "\x1b[?25h"; // show cursor in input prompt
    }

    term_.write_all(frame);
}

} // namespace bible::tui
