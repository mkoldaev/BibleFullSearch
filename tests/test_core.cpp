#include "data/bible_data.hpp"
#include "i18n/ui_strings.hpp"
#include "search/ru_stemmer.hpp"
#include "search/search_engine.hpp"
#include "state/app_state.hpp"
#include "text/utf8.hpp"
#include "text/word_wrap.hpp"
#include "tui/input.hpp"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#ifdef BIBLE_PLATFORM_LINUX
#include <cerrno>
#include <chrono>
#include <csignal>
#include <fcntl.h>
#include <poll.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <termios.h>
#include <unistd.h>
#endif

#define REQUIRE(cond)                                                                         \
    do {                                                                                      \
        if (!(cond)) {                                                                        \
            std::cerr << "FAIL at " << __FILE__ << ":" << __LINE__ << ": " #cond << "\n";     \
            std::exit(1);                                                                     \
        }                                                                                     \
    } while (0)

namespace {

void test_dataset() {
    const auto& ds = bible::get_bible();
    REQUIRE(ds.book_count == 66);
    REQUIRE(ds.chapter_count >= 1180);
    REQUIRE(ds.verse_count >= 25000);
    REQUIRE(ds.lang_code != nullptr && ds.lang_code[0] != '\0');
    REQUIRE(ds.book(1).name != nullptr && ds.book(1).name[0] != '\0');
    REQUIRE(ds.book(43).name != nullptr && ds.book(43).name[0] != '\0');
    REQUIRE(ds.book(66).name != nullptr && ds.book(66).name[0] != '\0');

    const auto& ch1 = ds.chapter(1, 1);
    REQUIRE(ch1.verse_count >= 25);
    std::string_view v1 = ds.verse_text(ch1.first_verse);
    REQUIRE(!v1.empty());

    if (std::string_view(ds.lang_code) == "ru") {
        REQUIRE(ds.chapter_count == 1191);
        REQUIRE(ds.verse_count == 31274);
        REQUIRE(std::string(ds.book(1).name) == "Бытие");
        REQUIRE(std::string(ds.book(19).name) == "Псалтирь");
        REQUIRE(std::string(ds.book(40).name) == "От Матфея");
        REQUIRE(std::string(ds.book(45).name) == "Иакова");
        REQUIRE(std::string(ds.book(52).name) == "Римлянам");
        REQUIRE(std::string(ds.book(58).name) == "Колоссянам");
        REQUIRE(std::string(ds.book(66).name) == "Откровение");
        REQUIRE(ch1.verse_count == 31);
        REQUIRE(v1.find("В начале сотворил Бог небо и землю") != std::string_view::npos);
    }
}

void test_utf8_and_word_wrap() {
    REQUIRE(bible::utf8::display_width("Бытие") == 5);
    REQUIRE(bible::utf8::display_width("В начале") == 8);
    REQUIRE(bible::utf8::display_width("起初神创造天地") == 14);
    REQUIRE(bible::utf8::to_lower_string("Четвёртый Ёж", true) == "четвертый еж");
    REQUIRE(bible::utf8::to_lower_string("Über Österreich", true) == "über österreich");

    std::string s = "Бог";
    bible::utf8::pop_back_char(s);
    REQUIRE(s == "Бо");

    const auto& ds = bible::get_bible();
    auto lines = bible::layout_chapter(ds, 1, 1, 40);
    REQUIRE(lines.size() > 25);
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

    // CJK text without spaces must wrap cleanly within width
    auto cjk_slices = bible::wrap_utf8_text("神爱世人，甚至将他的独生子赐给他们，叫一切信他的，不至灭亡，反得永生。", 16);
    REQUIRE(cjk_slices.size() >= 4);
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
    const auto& ds = bible::get_bible();
    const auto& ui = bible::get_ui_strings();
    bible::search::SearchEngine engine(ds);
    REQUIRE(engine.indexed_terms() > 1000);

    // Native language sample query must find expected verse (e.g. John 3:16)
    auto r1 = engine.search(ui.sample_search_query);
    REQUIRE(!r1.hits.empty());
    bool found_sample = false;
    for (const auto& h : r1.hits) {
        if (h.book_num == ui.sample_book && h.chapter_num == ui.sample_chapter &&
            h.verse_num == ui.sample_verse) {
            found_sample = true;
            REQUIRE(!h.highlights.empty());
        }
    }
    REQUIRE(found_sample);

    // Quoted exact phrase search in Genesis 1
    auto r2 = engine.search(ui.sample_phrase_query);
    REQUIRE(r2.total_matches >= 1);
    bool found_phrase = false;
    for (const auto& h : r2.hits) {
        if (h.book_num == 1 && h.chapter_num == 1 && h.verse_num == ui.sample_phrase_verse) {
            found_phrase = true;
        }
    }
    REQUIRE(found_phrase);

    if (std::string_view(ds.lang_code) == "ru") {
        REQUIRE(bible::search::stem_russian("сотворил") == bible::search::stem_russian("сотворить"));
        auto r3 = engine.search("день четвертый");
        bool found_gen_1_19 = false;
        for (const auto& h : r3.hits) {
            if (h.book_num == 1 && h.chapter_num == 1 && h.verse_num == 19) {
                found_gen_1_19 = true;
            }
        }
        REQUIRE(found_gen_1_19);
    }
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

#ifdef BIBLE_PLATFORM_LINUX
std::string pty_read_until(int master_fd, const std::string& expected, int timeout_ms) {
    using clock = std::chrono::steady_clock;
    auto deadline = clock::now() + std::chrono::milliseconds(timeout_ms);
    std::string out;
    while (clock::now() < deadline) {
        auto rem = std::chrono::duration_cast<std::chrono::milliseconds>(deadline - clock::now()).count();
        if (rem <= 0) break;
        struct pollfd pfd {};
        pfd.fd = master_fd;
        pfd.events = POLLIN;
        int pr = ::poll(&pfd, 1, static_cast<int>(std::min<long long>(rem, 50)));
        if (pr <= 0) continue;
        char buf[4096];
        ssize_t n = ::read(master_fd, buf, sizeof(buf));
        if (n <= 0) break;
        out.append(buf, static_cast<size_t>(n));
        if (!expected.empty() && out.find(expected) != std::string::npos) {
            return out;
        }
    }
    return out;
}

std::string pty_drain(int master_fd, int quiet_ms, int max_ms) {
    using clock = std::chrono::steady_clock;
    auto hard_end = clock::now() + std::chrono::milliseconds(max_ms);
    auto idle_end = hard_end;
    bool got_any = false;
    std::string out;
    while (clock::now() < hard_end) {
        auto target = got_any ? std::min(hard_end, idle_end) : hard_end;
        auto rem = std::chrono::duration_cast<std::chrono::milliseconds>(target - clock::now()).count();
        if (rem <= 0) break;
        struct pollfd pfd {};
        pfd.fd = master_fd;
        pfd.events = POLLIN;
        int pr = ::poll(&pfd, 1, static_cast<int>(std::min<long long>(rem, 40)));
        if (pr <= 0) {
            if (got_any && clock::now() >= idle_end) break;
            continue;
        }
        char buf[4096];
        ssize_t n = ::read(master_fd, buf, sizeof(buf));
        if (n <= 0) break;
        out.append(buf, static_cast<size_t>(n));
        got_any = true;
        idle_end = clock::now() + std::chrono::milliseconds(quiet_ms);
    }
    return out;
}

void pty_write_all(int fd, std::string_view data) {
    const char* p = data.data();
    size_t rem = data.size();
    while (rem > 0) {
        ssize_t n = ::write(fd, p, rem);
        if (n > 0) {
            p += n;
            rem -= static_cast<size_t>(n);
        } else if (n < 0 && errno == EINTR) {
            continue;
        } else {
            break;
        }
    }
}

void test_native_linux_pty_zoom(const std::filesystem::path& bin_path) {
    if (!std::filesystem::exists(bin_path)) {
        return;
    }
    auto tmp_state = std::filesystem::temp_directory_path() / "biblefullsearch_native_pty_state.conf";
    std::filesystem::remove(tmp_state);

    auto run_native = [&](auto&& body) {
        int master = ::posix_openpt(O_RDWR | O_NOCTTY);
        REQUIRE(master >= 0);
        REQUIRE(::grantpt(master) == 0);
        REQUIRE(::unlockpt(master) == 0);
        const char* slave_name = ::ptsname(master);
        REQUIRE(slave_name != nullptr);
        std::string slave_path(slave_name);

        struct winsize ws {};
        ws.ws_row = 24;
        ws.ws_col = 90;
        REQUIRE(::ioctl(master, TIOCSWINSZ, &ws) == 0);

        pid_t pid = ::fork();
        REQUIRE(pid >= 0);
        if (pid == 0) {
            ::close(master);
            ::setsid();
            int slave = ::open(slave_path.c_str(), O_RDWR);
            if (slave < 0) ::_exit(126);
            ::ioctl(slave, TIOCSCTTY, 0);
            ::dup2(slave, STDIN_FILENO);
            ::dup2(slave, STDOUT_FILENO);
            ::dup2(slave, STDERR_FILENO);
            if (slave > STDERR_FILENO) ::close(slave);

            // Clean real SSH terminal environment: NO bridge port, NO xterm, NO python
            ::unsetenv("BIBLE_SEARCH_NO_NATIVE_FONT");
            ::unsetenv("BIBLE_SEARCH_FORCE_OSC66");
            ::unsetenv("BIBLE_SEARCH_BRIDGE_PORT");
            ::unsetenv("XTERM_VERSION");
            ::unsetenv("GNOME_TERMINAL_SCREEN");
            ::unsetenv("KITTY_WINDOW_ID");
            ::unsetenv("ALACRITTY_SOCKET");
            ::unsetenv("KONSOLE_DBUS_SERVICE");
            ::setenv("TERM", "xterm-256color", 1);
            ::setenv("SSH_CONNECTION", "127.0.0.1 10000 127.0.0.1 22", 1);
            ::setenv("SSH_TTY", "/dev/pts/5", 1);

            std::string bin_str = bin_path.string();
            std::string st_str = tmp_state.string();
            char* argv[] = {
                bin_str.data(),
                const_cast<char*>("--state"),
                st_str.data(),
                nullptr
            };
            ::execv(bin_str.c_str(), argv);
            ::_exit(127);
        }

        body(master);

        int status = 0;
        pid_t w = ::waitpid(pid, &status, 0);
        ::close(master);
        REQUIRE(w == pid && WIFEXITED(status) && WEXITSTATUS(status) == 0);
    };

    // Session 1: verify native DECDHL 1x -> 2x -> 2x bold -> SIGWINCH -> 2x -> 1x -> save 2x
    const std::string book1_name = bible::get_bible().book(1).name;
    run_native([&](int master) {
        std::string s0 = pty_read_until(master, book1_name, 3000);
        REQUIRE(s0.find(book1_name) != std::string::npos);
        // Must NOT silently attach to external bridge (no "[12pt]"/"[24pt]"/"[30pt]")
        REQUIRE(s0.find("pt]") == std::string::npos);

        pty_write_all(master, "+");
        std::string s1 = pty_read_until(master, "[2x]", 2000);
        REQUIRE(s1.find("[2x]") != std::string::npos);
        REQUIRE(s1.find("\x1b#3") != std::string::npos);
        REQUIRE(s1.find("\x1b#4") != std::string::npos);

        pty_write_all(master, "+");
        std::string s2 = pty_read_until(master, "[2x bold]", 2000);
        REQUIRE(s2.find("[2x bold]") != std::string::npos);
        REQUIRE(s2.find("\x1b#3") != std::string::npos);
        REQUIRE(s2.find("\x1b[1m") != std::string::npos);

        // Real kernel SIGWINCH resize to 54x18
        struct winsize ws2 {};
        ws2.ws_row = 18;
        ws2.ws_col = 54;
        REQUIRE(::ioctl(master, TIOCSWINSZ, &ws2) == 0);
        std::string s_winch = pty_read_until(master, "[2x bold]", 2000);
        REQUIRE(s_winch.find("\x1b[18;1H") != std::string::npos);
        REQUIRE(s_winch.find("[2x bold]") != std::string::npos);

        pty_write_all(master, "-");
        std::string s3 = pty_read_until(master, "[2x]", 2000);
        REQUIRE(s3.find("[2x]") != std::string::npos);

        // '_' (Shift + '-') also zooms out back to 1x
        pty_write_all(master, "_");
        std::string s4 = pty_drain(master, 80, 1000);
        REQUIRE(s4.find("\x1b#5") != std::string::npos);
        REQUIRE(s4.find("\x1b#3") == std::string::npos);

        // '=' zooms in to 2x, Ctrl+- (0x1f) zooms back out to 1x
        pty_write_all(master, "=");
        std::string s5 = pty_read_until(master, "[2x]", 2000);
        REQUIRE(s5.find("[2x]") != std::string::npos);
        pty_write_all(master, "\x1f");
        std::string s6 = pty_drain(master, 80, 1000);
        REQUIRE(s6.find("\x1b#3") == std::string::npos);

        // Leave at 2x and quit to verify persistence
        pty_write_all(master, "+");
        REQUIRE(pty_read_until(master, "[2x]", 2000).find("[2x]") != std::string::npos);
        pty_write_all(master, "q");
    });

    {
        std::ifstream in(tmp_state);
        std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        REQUIRE(content.find("zoom_level=1\n") != std::string::npos);
    }

    // Session 2: restore [2x] on startup, reset with '0', quit
    run_native([&](int master) {
        std::string s0 = pty_read_until(master, "[2x]", 3000);
        REQUIRE(s0.find("[2x]") != std::string::npos);
        REQUIRE(s0.find("\x1b#3") != std::string::npos);
        pty_write_all(master, "0");
        std::string s1 = pty_drain(master, 80, 1000);
        REQUIRE(s1.find("\x1b#5") != std::string::npos);
        REQUIRE(s1.find("\x1b#3") == std::string::npos);
        pty_write_all(master, "q");
    });

    {
        std::ifstream in(tmp_state);
        std::string content((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        REQUIRE(content.find("zoom_level=0\n") != std::string::npos);
    }

    std::filesystem::remove(tmp_state);
    std::cout << "  [OK] Native C++20 POSIX PTY font zoom (no bridge, no xterm, no python)\n";
}
#endif

} // namespace

int main(int argc, char** argv) {
    (void)argc;
    test_dataset();
    test_utf8_and_word_wrap();
    test_state_persistence();
    test_search_engine();
    test_input_parser();
#ifdef BIBLE_PLATFORM_LINUX
    if (argv != nullptr && argv[0] != nullptr) {
        auto bin_path = std::filesystem::path(argv[0]).parent_path() / "bible_search";
        test_native_linux_pty_zoom(bin_path);
    }
#else
    (void)argv;
#endif
    std::cout << "All core unit tests passed!\n";
    return 0;
}
