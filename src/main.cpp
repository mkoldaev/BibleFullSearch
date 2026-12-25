#include "data/bible_data.hpp"
#include "search/search_engine.hpp"
#include "state/app_state.hpp"
#include "tui/app.hpp"

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>

namespace {

void print_help() {
    std::cout
        << "BibleFullSearch — консольная Библия с полнотекстовым поиском (русский Синодальный перевод)\n\n"
        << "Использование:\n"
        << "  bible_search                     Запустить интерактивный режим\n"
        << "  bible_search --search \"запрос\"   Выполнить полнотекстовый поиск в stdout\n"
        << "  bible_search --state <файл>      Указать свой файл сохранения позиции\n"
        << "  bible_search --debug-keys        Показать сырые коды нажатых клавиш (выход: q)\n"
        << "  bible_search --help              Показать эту справку\n\n"
        << "Горячие клавиши в интерактивном режиме:\n"
        << "  → / ←                  Глава вперёд / назад\n"
        << "  Left Shift + → / ←     Книга вперёд / назад (также ] / [)\n"
        << "  ↑ / ↓, PgUp / PgDn     Прокрутка текста главы\n"
        << "  Ctrl+Shift+C (или c)   Ввести номер главы текущей книги\n"
        << "  Ctrl+Shift+B (или b)   Ввести номер или название книги (1..66)\n"
        << "  Ctrl+Shift+F (или f,/) Полнотекстовый поиск по всей Библии\n"
        << "  Ctrl++ / Ctrl+- / ^0   Увеличить / уменьшить / сбросить шрифт (также + / - / 0)\n"
        << "  n / N                  Следующий / предыдущий результат поиска\n"
        << "  q / Ctrl+Q             Выход с сохранением позиции и шрифта\n";
}

} // namespace

int main(int argc, char** argv) {
    std::string state_path = bible::default_state_file_path();
    std::string cli_search;
    size_t cli_limit = 30;
    bool debug_keys = false;

    for (int i = 1; i < argc; ++i) {
        std::string_view arg(argv[i]);
        if (arg == "--help" || arg == "-h") {
            print_help();
            return 0;
        }
        if (arg == "--debug-keys") {
            debug_keys = true;
            continue;
        }
        if ((arg == "--state" || arg == "-s") && i + 1 < argc) {
            state_path = argv[++i];
        } else if ((arg == "--search" || arg == "-f") && i + 1 < argc) {
            cli_search = argv[++i];
        } else if (arg == "--limit" && i + 1 < argc) {
            cli_limit = static_cast<size_t>(std::max(1, std::atoi(argv[++i])));
        } else {
            std::cerr << "Неизвестный аргумент: " << arg << "\nИспользуйте --help.\n";
            return 2;
        }
    }

    if (debug_keys) {
        bible::tui::Terminal term;
        if (!term.enter()) {
            std::cerr << "Требуется TTY.\n";
            return 1;
        }
        term.write_all("Нажимайте клавиши (выход: q). Коды:\r\n");
        while (!term.termination_requested()) {
            if (term.poll_input(50) > 0) {
                char buf[64];
                ssize_t n = term.read_bytes(buf, sizeof(buf));
                if (n > 0) {
                    std::string line = "bytes(" + std::to_string(n) + "): ";
                    for (ssize_t k = 0; k < n; ++k) {
                        char hex[8];
                        std::snprintf(hex, sizeof(hex), "%02X ", static_cast<unsigned char>(buf[k]));
                        line += hex;
                    }
                    line += "\r\n";
                    term.write_all(line);
                    if (n == 1 && buf[0] == 'q') break;
                }
            }
        }
        term.leave();
        return 0;
    }

    const auto& ds = bible::get_ru_bible();
    bible::search::SearchEngine engine(ds);

    if (!cli_search.empty()) {
        auto resp = engine.search(cli_search, cli_limit);
        std::cout << "Запрос: \"" << resp.query << "\" — найдено: " << resp.total_matches
                  << (resp.partial_fallback ? " (частичное совпадение)" : "")
                  << " (" << resp.elapsed_ms << " мс)\n";
        for (const auto& hit : resp.hits) {
            const auto& bm = ds.book(hit.book_num);
            std::cout << "[" << bm.name << " " << hit.chapter_num << ":" << hit.verse_num << "] "
                      << ds.verse_text(hit.verse_id) << "\n";
        }
        return 0;
    }

    bible::tui::App app(ds, engine, std::move(state_path));
    return app.run();
}
