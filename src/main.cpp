#include "data/bible_data.hpp"
#include "i18n/ui_strings.hpp"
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
    std::cout << bible::get_ui_strings().help_text;
}

void print_lang_info() {
    const auto& ds = bible::get_bible();
    const auto& ui = bible::get_ui_strings();
    std::cout << "lang_code=" << ds.lang_code << "\n"
              << "lang_name=" << ds.lang_name << "\n"
              << "book_count=" << ds.book_count << "\n"
              << "chapter_count=" << ds.chapter_count << "\n"
              << "verse_count=" << ds.verse_count << "\n"
              << "book1_name=" << ds.book(1).name << "\n"
              << "book1_chapters=" << ds.book(1).chapter_count << "\n"
              << "book2_name=" << ds.book(2).name << "\n"
              << "book2_chapters=" << ds.book(2).chapter_count << "\n"
              << "book43_name=" << ds.book(43).name << "\n"
              << "book43_chapters=" << ds.book(43).chapter_count << "\n"
              << "prompt_chapter=" << bible::format_ui(ui.prompt_chapter_tpl, {ds.book(2).name, std::to_string(ds.book(2).chapter_count)}) << "\n"
              << "prompt_book=" << bible::format_ui(ui.prompt_book_tpl, {std::to_string(ds.book_count)}) << "\n"
              << "prompt_search=" << ui.prompt_search << "\n"
              << "sample_query=" << ui.sample_search_query << "\n"
              << "sample_book=" << ui.sample_book << "\n"
              << "sample_chapter=" << ui.sample_chapter << "\n"
              << "sample_verse=" << ui.sample_verse << "\n"
              << "sample_phrase=" << ui.sample_phrase_query << "\n"
              << "sample_phrase_verse=" << ui.sample_phrase_verse << "\n";
}

} // namespace

int main(int argc, char** argv) {
    std::string state_path = bible::default_state_file_path();
    std::string cli_search;
    size_t cli_limit = 30;
    bool debug_keys = false;

    const auto& ui = bible::get_ui_strings();

    for (int i = 1; i < argc; ++i) {
        std::string_view arg(argv[i]);
        if (arg == "--help" || arg == "-h") {
            print_help();
            return 0;
        }
        if (arg == "--lang-info") {
            print_lang_info();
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
            std::cerr << ui.err_unknown_arg << arg << ui.err_use_help;
            return 2;
        }
    }

    if (debug_keys) {
        bible::tui::Terminal term;
        if (!term.enter()) {
            std::cerr << ui.err_tty_required;
            return 1;
        }
        term.write_all("Press keys (q to quit):\r\n");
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

    const auto& ds = bible::get_bible();
    bible::search::SearchEngine engine(ds);

    if (!cli_search.empty()) {
        auto resp = engine.search(cli_search, cli_limit);
        char ms_buf[32];
        std::snprintf(ms_buf, sizeof(ms_buf), "%.2f", resp.elapsed_ms);
        std::cout << bible::format_ui(
            ui.cli_query_tpl,
            {
                resp.query,
                std::to_string(resp.total_matches),
                resp.partial_fallback ? ui.cli_partial_tag : "",
                ms_buf
            }
        );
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
