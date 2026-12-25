#include "data/bible_data.hpp"
#include "search/ru_stemmer.hpp"
#include "search/search_engine.hpp"
#include "state/app_state.hpp"
#include "text/utf8.hpp"
#include "text/word_wrap.hpp"
#include "tui/input.hpp"

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

#define REQUIRE(cond)                                                                         \
    do {                                                                                      \
        if (!(cond)) {                                                                        \
            std::cerr << "FAIL at " << __FILE__ << ":" << __LINE__ << ": " #cond << "\n";     \
            std::exit(1);                                                                     \
        }                                                                                     \
    } while (0)

namespace {

void test_dataset() {
    const auto& ds = bible::get_ru_bible();
    REQUIRE(ds.book_count == 66);
    REQUIRE(ds.chapter_count == 1191);
    REQUIRE(ds.verse_count == 31274);

    // Verify Synodal book ordering
    REQUIRE(std::string(ds.book(1).name) == "Бытие");
    REQUIRE(std::string(ds.book(19).name) == "Псалтирь");
    REQUIRE(std::string(ds.book(40).name) == "От Матфея");
    REQUIRE(std::string(ds.book(45).name) == "Иакова");
    REQUIRE(std::string(ds.book(52).name) == "Римлянам");
    REQUIRE(std::string(ds.book(58).name) == "Колоссянам");
    REQUIRE(std::string(ds.book(66).name) == "Откровение");

    const auto& ch1 = ds.chapter(1, 1);
    REQUIRE(ch1.verse_count == 31);
    std::string_view v1 = ds.verse_text(ch1.first_verse);
    REQUIRE(v1.find("В начале сотворил Бог небо и землю") != std::string_view::npos);
}

void test_utf8_and_word_wrap() {
    REQUIRE(bible::utf8::display_width("Бытие") == 5);
    REQUIRE(bible::utf8::display_width("В начале") == 8);
    REQUIRE(bible::utf8::to_lower_string("Четвёртый Ёж", true) == "четвертый еж");

    std::string s = "Бог";
    bible::utf8::pop_back_char(s);
    REQUIRE(s == "Бо");

    const auto& ds = bible::get_ru_bible();
    auto lines = bible::layout_chapter(ds, 1, 1, 40);
    REQUIRE(lines.size() > 35);
    for (const auto& wl : lines) {
        if (wl.verse_num > 0) {
            size_t total_w = bible::utf8::display_width(wl.prefix) + bible::utf8::display_width(wl.text);
            REQUIRE(total_w <= 40);
            std::string_view orig = ds.verse_text(wl.verse_id);
            REQUIRE(orig.substr(wl.verse_byte_start, wl.verse_byte_len) == wl.text);
        }
    }

    // Words must not be broken mid-word when they fit on next line
    auto slices = bible::wrap_utf8_text("В начале сотворил Бог небо и землю.", 15);
    REQUIRE(slices.size() >= 3);
    std::string_view sample = "В начале сотворил Бог небо и землю.";
    REQUIRE(sample.substr(slices[0].byte_start, slices[0].byte_len) == "В начале");
}

void test_state_persistence() {
    const auto& ds = bible::get_ru_bible();
    auto tmp = std::filesystem::temp_directory_path() / "biblefullsearch_test_state.conf";
    std::filesystem::remove(tmp);

    // First run (no file) -> Book 1, Chapter 1
    auto st0 = bible::load_state(ds, tmp.string());
    REQUIRE(st0.book == 1);
    REQUIRE(st0.chapter == 1);
    REQUIRE(st0.top_verse == 1);

    // Save & reload (including font_size and zoom_level)
    bible::ReadingState saved{43, 3, 16, 1, 42, 18, 2};
    REQUIRE(bible::save_state(saved, tmp.string()));
    auto st1 = bible::load_state(ds, tmp.string());
    REQUIRE(st1.book == 43);
    REQUIRE(st1.chapter == 3);
    REQUIRE(st1.top_verse == 16);
    REQUIRE(st1.verse_line_offset == 1);
    REQUIRE(st1.scroll_line == 42);
    REQUIRE(st1.font_size == 18);
    REQUIRE(st1.zoom_level == 2);

    std::filesystem::remove(tmp);
}

void test_search_engine() {
    const auto& ds = bible::get_ru_bible();
    bible::search::SearchEngine engine(ds);
    REQUIRE(engine.indexed_terms() > 10000);

    // Stemming check
    REQUIRE(bible::search::stem_russian("сотворил") == bible::search::stem_russian("сотворить"));

    // Multi-word search
    auto r1 = engine.search("возлюбил бог мир");
    REQUIRE(!r1.hits.empty());
    bool found_john_3_16 = false;
    for (const auto& h : r1.hits) {
        if (h.book_num == 43 && h.chapter_num == 3 && h.verse_num == 16) {
            found_john_3_16 = true;
            REQUIRE(!h.highlights.empty());
        }
    }
    REQUIRE(found_john_3_16);

    // Quoted exact phrase search
    auto r2 = engine.search("\"да будет свет\"");
    REQUIRE(r2.total_matches == 1);
    REQUIRE(r2.hits[0].book_num == 1 && r2.hits[0].chapter_num == 1 && r2.hits[0].verse_num == 3);

    // 'ё' / 'е' folding check ("четвертый" finds "день четвёртый" in Gen 1:19)
    auto r3 = engine.search("день четвертый");
    bool found_gen_1_19 = false;
    for (const auto& h : r3.hits) {
        if (h.book_num == 1 && h.chapter_num == 1 && h.verse_num == 19) {
            found_gen_1_19 = true;
        }
    }
    REQUIRE(found_gen_1_19);
}

void test_input_parser() {
    using bible::tui::Key;
    using bible::tui::parse_input_sequence;

    size_t consumed = 0;

    // Arrows
    REQUIRE(parse_input_sequence("\x1b[C", consumed).key == Key::Right && consumed == 3);
    REQUIRE(parse_input_sequence("\x1b[D", consumed).key == Key::Left && consumed == 3);

    // Shift + arrows (xterm, rxvt, SS3 variants)
    REQUIRE(parse_input_sequence("\x1b[1;2C", consumed).key == Key::ShiftRight && consumed == 6);
    REQUIRE(parse_input_sequence("\x1b[1;2D", consumed).key == Key::ShiftLeft && consumed == 6);
    REQUIRE(parse_input_sequence("\x1b[2C", consumed).key == Key::ShiftRight && consumed == 4);
    REQUIRE(parse_input_sequence("\x1bO2D", consumed).key == Key::ShiftLeft && consumed == 4);
    REQUIRE(parse_input_sequence("\x1b[c", consumed).key == Key::ShiftRight && consumed == 3);

    // Kitty CSI-u: Ctrl+Shift+C / B / F (Latin + Russian layout)
    REQUIRE(parse_input_sequence("\x1b[67;6u", consumed).key == Key::CtrlShiftC);
    REQUIRE(parse_input_sequence("\x1b[66;6u", consumed).key == Key::CtrlShiftB);
    REQUIRE(parse_input_sequence("\x1b[70;6u", consumed).key == Key::CtrlShiftF);
    REQUIRE(parse_input_sequence("\x1b[1057;6u", consumed).key == Key::CtrlShiftC); // Russian 'С'

    // xterm modifyOtherKeys
    REQUIRE(parse_input_sequence("\x1b[27;6;70~", consumed).key == Key::CtrlShiftF);
    REQUIRE(parse_input_sequence("\x1b[27;6;67~", consumed).key == Key::CtrlShiftC);

    // Classic headless TTY / SSH control codes
    REQUIRE(parse_input_sequence("\x03", consumed).key == Key::CtrlShiftC);
    REQUIRE(parse_input_sequence("\x02", consumed).key == Key::CtrlShiftB);
    REQUIRE(parse_input_sequence("\x06", consumed).key == Key::CtrlShiftF);
    REQUIRE(parse_input_sequence("\x1f", consumed).key == Key::ZoomOut);

    // Font zoom via Kitty CSI-u and xterm modifyOtherKeys
    REQUIRE(parse_input_sequence("\x1b[43;5u", consumed).key == Key::ZoomIn);
    REQUIRE(parse_input_sequence("\x1b[61;5u", consumed).key == Key::ZoomIn);
    REQUIRE(parse_input_sequence("\x1b[45;5u", consumed).key == Key::ZoomOut);
    REQUIRE(parse_input_sequence("\x1b[48;5u", consumed).key == Key::ZoomReset);
    REQUIRE(parse_input_sequence("\x1b[27;5;43~", consumed).key == Key::ZoomIn);
    REQUIRE(parse_input_sequence("\x1b[27;5;45~", consumed).key == Key::ZoomOut);

    // Cyrillic UTF-8 character input
    auto ev = parse_input_sequence("Б", consumed);
    REQUIRE(ev.key == Key::Char && ev.utf8 == "Б" && consumed == 2);
}

} // namespace

int main() {
    test_dataset();
    test_utf8_and_word_wrap();
    test_state_persistence();
    test_search_engine();
    test_input_parser();
    std::cout << "All core unit tests passed!\n";
    return 0;
}
