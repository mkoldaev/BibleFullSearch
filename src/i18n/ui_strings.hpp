#pragma once

#include <cstdint>
#include <initializer_list>
#include <string>
#include <string_view>
#include <vector>

namespace bible {

struct UiStrings {
    const char* lang_code;            // e.g. "ru", "en", "de", "ara", "zh"
    const char* lang_native_name;     // e.g. "Русский", "English", "Deutsch", "العربية", "中文"
    const char* chapter_hdr_tpl;      // "{0} — Глава {1} из {2}" (0=book, 1=chapter, 2=total_chapters)
    const char* status_left_tpl;      // " [{0}/{1}] {2} — Глава {3}/{4} ({5} {6})" (5=verse_word, 6=top_verse)
    const char* verse_word;           // "стих" / "v." / "V." / "آية" / "节"
    const char* status_hints;         // Short right-side hotkey hints in status bar
    const char* book_picker_hdr_tpl;  // " Книги Библии (...) — совпадений: {0}"
    const char* book_row_tpl;         // " {0}. {1} ({2} гл.)" (0=padded num, 1=name, 2=chapter_count)
    const char* search_hdr_tpl;       // " Поиск: \"{0}\" — найдено: {1}{2} ({3} ms) [...]"
    const char* search_partial_tag;   // " (частичное)"
    const char* search_no_results;    // Empty search result hint
    const char* prompt_chapter_tpl;   // " Номер главы ({0}, 1..{1}): "
    const char* prompt_book_tpl;      // " Номер книги (1..{0} или название): "
    const char* prompt_search;        // " Полнотекстовый поиск (Enter — найти, Esc — отмена): "
    const char* err_enter_num_tpl;    // "Введите число от 1 до {0}"
    const char* err_chapter_range_tpl;// "Допустимы главы от 1 до {0}"
    const char* err_book_range_tpl;   // "Допустимы книги от 1 до {0}"
    const char* err_book_not_found;   // "Книга не найдена..."
    const char* err_tty_required;     // Non-TTY startup error
    const char* err_unknown_arg;      // Unknown CLI arg prefix
    const char* err_use_help;         // Use --help suffix
    const char* cli_query_tpl;        // "Запрос: \"{0}\" — найдено: {1}{2} ({3} ms)\n"
    const char* cli_partial_tag;      // " (частичное совпадение)"
    const char* help_text;            // Localized --help output
    const char* sample_search_query;  // Native language query matching John 3:16 (book 43, ch 3, v 16)
    uint16_t sample_book;             // Expected book for sample_search_query (43)
    uint16_t sample_chapter;          // Expected chapter (3)
    uint16_t sample_verse;            // Expected verse (16)
    const char* sample_phrase_query;  // Exact quoted phrase in Genesis 1 (book 1, ch 1)
    uint16_t sample_phrase_verse;     // Expected verse in Genesis 1
};

const UiStrings& get_ui_strings() noexcept;

inline std::string format_ui(std::string_view tpl, std::initializer_list<std::string_view> args) {
    std::vector<std::string_view> v(args);
    std::string out;
    out.reserve(tpl.size() + 32);
    for (size_t i = 0; i < tpl.size(); ++i) {
        if (tpl[i] == '{' && i + 2 < tpl.size() && tpl[i + 2] == '}' &&
            tpl[i + 1] >= '0' && tpl[i + 1] <= '9') {
            size_t idx = static_cast<size_t>(tpl[i + 1] - '0');
            if (idx < v.size()) {
                out.append(v[idx]);
                i += 2;
                continue;
            }
        }
        out.push_back(tpl[i]);
    }
    return out;
}

} // namespace bible
