#include "tui/font_zoom.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace bible::tui {

namespace {

bool env_non_empty(const char* name) noexcept {
    const char* v = std::getenv(name);
    return v != nullptr && v[0] != '\0';
}

#ifdef __APPLE__
bool env_equals(const char* name, const char* expected) noexcept {
    const char* v = std::getenv(name);
    return v != nullptr && std::string(v) == expected;
}
#endif

// Run external command without a shell, optionally capturing stdout/stderr.
bool run_exec_capture(const std::vector<const char*>& argv,
                      std::string* captured_stdout,
                      std::string* captured_stderr = nullptr) {
    int out_pipe[2] = {-1, -1};
    int err_pipe[2] = {-1, -1};
    if (captured_stdout && ::pipe(out_pipe) != 0) {
        return false;
    }
    if (captured_stderr && ::pipe(err_pipe) != 0) {
        if (captured_stdout) {
            ::close(out_pipe[0]);
            ::close(out_pipe[1]);
        }
        return false;
    }

    pid_t pid = ::fork();
    if (pid < 0) {
        if (captured_stdout) {
            ::close(out_pipe[0]);
            ::close(out_pipe[1]);
        }
        if (captured_stderr) {
            ::close(err_pipe[0]);
            ::close(err_pipe[1]);
        }
        return false;
    }

    if (pid == 0) {
        int devnull = ::open("/dev/null", O_RDWR);
        if (devnull >= 0) {
            ::dup2(devnull, STDIN_FILENO);
            if (!captured_stdout) ::dup2(devnull, STDOUT_FILENO);
            if (!captured_stderr) ::dup2(devnull, STDERR_FILENO);
            ::close(devnull);
        }
        if (captured_stdout) {
            ::close(out_pipe[0]);
            ::dup2(out_pipe[1], STDOUT_FILENO);
            ::close(out_pipe[1]);
        }
        if (captured_stderr) {
            ::close(err_pipe[0]);
            ::dup2(err_pipe[1], STDERR_FILENO);
            ::close(err_pipe[1]);
        }
        std::vector<char*> args;
        args.reserve(argv.size() + 1);
        for (const char* a : argv) {
            args.push_back(const_cast<char*>(a));
        }
        args.push_back(nullptr);
        ::execvp(args[0], args.data());
        ::_exit(127);
    }

    auto drain_fd = [](int fd, std::string& dst) {
        dst.clear();
        char buf[256];
        ssize_t n = 0;
        while ((n = ::read(fd, buf, sizeof(buf))) > 0) {
            dst.append(buf, static_cast<size_t>(n));
        }
        ::close(fd);
    };

    if (captured_stdout) {
        ::close(out_pipe[1]);
        drain_fd(out_pipe[0], *captured_stdout);
    }
    if (captured_stderr) {
        ::close(err_pipe[1]);
        drain_fd(err_pipe[0], *captured_stderr);
    }

    int status = 0;
    if (::waitpid(pid, &status, 0) < 0) {
        return false;
    }
    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

} // namespace

FontZoom::FontZoom(const Terminal& term) : term_(term) {
    if (const char* tn = ::ttyname(STDIN_FILENO); tn != nullptr && tn[0] != '\0') {
        tty_path_ = tn;
    }
    backend_ = detect_backend();
    if (backend_ == FontBackend::MacTerminal) {
        int cur = query_native_font_size();
        if (cur >= kMinFontPt && cur <= kMaxFontPt) {
            initial_font_size_ = cur;
        }
    }
}

FontBackend FontZoom::detect_backend() const noexcept {
    if (env_non_empty("BIBLE_SEARCH_NO_NATIVE_FONT")) {
        return FontBackend::None;
    }
    if (env_non_empty("SSH_CONNECTION") || env_non_empty("SSH_TTY")) {
        return FontBackend::None;
    }
#ifdef __APPLE__
    if (env_equals("TERM_PROGRAM", "Apple_Terminal")) {
        return FontBackend::MacTerminal;
    }
#endif
    if (env_non_empty("KITTY_WINDOW_ID")) {
        return FontBackend::Kitty;
    }
    if (env_non_empty("XTERM_VERSION")) {
        return FontBackend::XtermOsc50;
    }
    return FontBackend::None;
}

int FontZoom::query_native_font_size() const {
#ifdef __APPLE__
    if (backend_ == FontBackend::MacTerminal) {
        std::string script;
        if (!tty_path_.empty()) {
            script =
                "tell application \"Terminal\"\n"
                "  repeat with w in windows\n"
                "    repeat with t in tabs of w\n"
                "      if tty of t is \"" + tty_path_ + "\" then\n"
                "        return font size of current settings of t\n"
                "      end if\n"
                "    end repeat\n"
                "  end repeat\n"
                "  if (count of windows) > 0 then return font size of current settings of selected tab of front window\n"
                "end tell";
        } else {
            script =
                "tell application \"Terminal\" to if (count of windows) > 0 then "
                "return font size of current settings of selected tab of front window";
        }
        std::string out;
        if (run_exec_capture({"osascript", "-e", script.c_str()}, &out)) {
            try {
                return std::stoi(out);
            } catch (...) {
            }
        }
    }
#endif
    return 0;
}

bool FontZoom::apply_native_font_size(int pt) {
    pt = std::clamp(pt, kMinFontPt, kMaxFontPt);
    last_error_.clear();
#ifdef __APPLE__
    if (backend_ == FontBackend::MacTerminal) {
        std::string target_block;
        if (!tty_path_.empty()) {
            target_block =
                "  set targetWin to missing value\n"
                "  set targetTab to missing value\n"
                "  repeat with w in windows\n"
                "    repeat with t in tabs of w\n"
                "      if tty of t is \"" + tty_path_ + "\" then\n"
                "        set targetWin to w\n"
                "        set targetTab to t\n"
                "        exit repeat\n"
                "      end if\n"
                "    end repeat\n"
                "    if targetTab is not missing value then exit repeat\n"
                "  end repeat\n"
                "  if targetTab is missing value and (count of windows) > 0 then\n"
                "    set targetWin to front window\n"
                "    set targetTab to selected tab of targetWin\n"
                "  end if\n";
        } else {
            target_block =
                "  set targetWin to missing value\n"
                "  set targetTab to missing value\n"
                "  if (count of windows) > 0 then\n"
                "    set targetWin to front window\n"
                "    set targetTab to selected tab of targetWin\n"
                "  end if\n";
        }

        std::string pt_s = std::to_string(pt);
        std::string script =
            "tell application \"Terminal\"\n" +
            target_block +
            "  if targetTab is not missing value then\n"
            "    set b0 to bounds of targetWin\n"
            "    set c0 to number of columns of targetTab\n"
            "    set r0 to number of rows of targetTab\n"
            "    set f0 to font size of current settings of targetTab\n"
            "    set font size of current settings of targetTab to " + pt_s + "\n"
            "    delay 0.06\n"
            "    set bounds of targetWin to b0\n"
            "    delay 0.04\n"
            "    -- If tab had a Cmd++/Cmd+- temporary zoom override, Apple Terminal ignores\n"
            "    -- font size changes until Cmd+0 (Default Font Size) resets the override.\n"
            "    if ((number of columns of targetTab) is c0) and ((number of rows of targetTab) is r0) then\n"
            "      try\n"
            "        if (id of targetWin) is (id of front window) then\n"
            "          tell application \"System Events\" to tell process \"Terminal\" to keystroke \"0\" using command down\n"
            "          delay 0.08\n"
            "          set font size of current settings of targetTab to " + pt_s + "\n"
            "          delay 0.06\n"
            "          set bounds of targetWin to b0\n"
            "        end if\n"
            "      end try\n"
            "    end if\n"
            "  end if\n"
            "end tell";

        std::string err;
        bool ok = run_exec_capture({"osascript", "-e", script.c_str()}, nullptr, &err);
        if (!ok && !err.empty()) {
            while (!err.empty() && (err.back() == '\n' || err.back() == '\r')) err.pop_back();
            last_error_ = err;
        }
        return ok;
    }
#endif
    if (backend_ == FontBackend::Kitty) {
        std::string arg = std::to_string(pt);
        return run_exec_capture({"kitten", "@", "set-font-size", arg.c_str()}, nullptr);
    }
    return false;
}

void FontZoom::apply_xterm_delta(int delta_steps) const {
    if (backend_ != FontBackend::XtermOsc50 || delta_steps == 0) {
        return;
    }
    char seq[32];
    if (delta_steps > 0) {
        std::snprintf(seq, sizeof(seq), "\x1b]50;#%s%d\x07", "+", delta_steps);
    } else {
        std::snprintf(seq, sizeof(seq), "\x1b]50;#%d\x07", delta_steps);
    }
    term_.write_all(seq);
}

void FontZoom::restore(int saved_font_size, int saved_zoom_level) {
    if (backend_ == FontBackend::None) {
        zoom_level_ = std::clamp(saved_zoom_level, 0, 2);
        font_size_ = (saved_font_size >= kMinFontPt && saved_font_size <= kMaxFontPt)
                         ? saved_font_size
                         : 0;
        return;
    }
    zoom_level_ = std::clamp(saved_zoom_level, kMinZoomLevel, kMaxZoomLevel);
    if (saved_font_size >= kMinFontPt && saved_font_size <= kMaxFontPt) {
        font_size_ = saved_font_size;
        if (backend_ == FontBackend::MacTerminal || backend_ == FontBackend::Kitty) {
            apply_native_font_size(font_size_);
        }
    } else {
        font_size_ = 0;
    }
    if (backend_ == FontBackend::XtermOsc50 && zoom_level_ != 0) {
        apply_xterm_delta(zoom_level_);
    }
}

void FontZoom::sync_from_terminal() {
    if (backend_ == FontBackend::MacTerminal) {
        int cur = query_native_font_size();
        if (cur >= kMinFontPt && cur <= kMaxFontPt) {
            font_size_ = cur;
        }
    }
}

std::string FontZoom::step(int direction) {
    if (direction == 0) {
        return {};
    }
    const int dir = (direction > 0) ? 1 : -1;

    if (backend_ == FontBackend::MacTerminal || backend_ == FontBackend::Kitty) {
        int live = (backend_ == FontBackend::MacTerminal) ? query_native_font_size() : 0;
        int base = (live >= kMinFontPt && live <= kMaxFontPt)
                       ? live
                       : ((font_size_ > 0) ? font_size_ : initial_font_size_);
        int target = std::clamp(base + dir * kFontStepPt, kMinFontPt, kMaxFontPt);
        font_size_ = target;
        zoom_level_ = std::clamp(zoom_level_ + dir, kMinZoomLevel, kMaxZoomLevel);
        apply_native_font_size(font_size_);
        return "Шрифт: " + std::to_string(font_size_) + " pt";
    }

    if (backend_ == FontBackend::XtermOsc50) {
        int next = std::clamp(zoom_level_ + dir, kMinZoomLevel, kMaxZoomLevel);
        if (next != zoom_level_) {
            apply_xterm_delta(next - zoom_level_);
            zoom_level_ = next;
        }
        font_size_ = std::clamp(kDefaultFontPt + zoom_level_ * kFontStepPt, kMinFontPt, kMaxFontPt);
        return "Шрифт xterm: " + std::string(zoom_level_ >= 0 ? "+" : "") + std::to_string(zoom_level_);
    }

    // Headless Linux / SSH / tmux: use VT100 DECDHL 2x double-size font levels:
    // 0 = 1x normal, 1 = 2x double-height/double-width, 2 = 2x bold
    zoom_level_ = std::clamp(zoom_level_ + dir, 0, 2);
    font_size_ = (zoom_level_ == 0) ? 0 : (zoom_level_ == 1 ? 24 : 28);
    if (zoom_level_ == 0) return "Шрифт: 1x";
    if (zoom_level_ == 1) return "Шрифт: 2x";
    return "Шрифт: 2x bold";
}

std::string FontZoom::reset() {
    if (backend_ == FontBackend::MacTerminal) {
        font_size_ = kDefaultFontPt;
        zoom_level_ = 0;
        apply_native_font_size(font_size_);
        return "Шрифт сброшен: " + std::to_string(font_size_) + " pt";
    }
    if (backend_ == FontBackend::Kitty) {
        font_size_ = 0;
        zoom_level_ = 0;
        run_exec_capture({"kitten", "@", "set-font-size", "0"}, nullptr);
        return "Шрифт сброшен";
    }
    if (backend_ == FontBackend::XtermOsc50 && zoom_level_ != 0) {
        apply_xterm_delta(-zoom_level_);
    }
    font_size_ = 0;
    zoom_level_ = 0;
    return "Масштаб сброшен";
}

std::string FontZoom::status_label() const {
    if (!last_error_.empty()) {
        return "err: " + last_error_;
    }
    if (backend_ == FontBackend::None) {
        if (zoom_level_ == 1) return "2x";
        if (zoom_level_ >= 2) return "2x bold";
        return {};
    }
    if (font_size_ > 0) {
        return std::to_string(font_size_) + "pt";
    }
    if (zoom_level_ != 0) {
        return "zoom " + std::string(zoom_level_ > 0 ? "+" : "") + std::to_string(zoom_level_);
    }
    return {};
}

} // namespace bible::tui
