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

// Run external command without a shell, optionally capturing stdout, suppressing stderr.
bool run_exec_capture(const std::vector<const char*>& argv, std::string* captured_stdout) {
    int pipefd[2] = {-1, -1};
    if (captured_stdout) {
        if (::pipe(pipefd) != 0) {
            return false;
        }
    }

    pid_t pid = ::fork();
    if (pid < 0) {
        if (captured_stdout) {
            ::close(pipefd[0]);
            ::close(pipefd[1]);
        }
        return false;
    }

    if (pid == 0) {
        int devnull = ::open("/dev/null", O_RDWR);
        if (devnull >= 0) {
            ::dup2(devnull, STDIN_FILENO);
            ::dup2(devnull, STDERR_FILENO);
            if (!captured_stdout) {
                ::dup2(devnull, STDOUT_FILENO);
            }
            ::close(devnull);
        }
        if (captured_stdout) {
            ::close(pipefd[0]);
            ::dup2(pipefd[1], STDOUT_FILENO);
            ::close(pipefd[1]);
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

    if (captured_stdout) {
        ::close(pipefd[1]);
        captured_stdout->clear();
        char buf[128];
        ssize_t n = 0;
        while ((n = ::read(pipefd[0], buf, sizeof(buf))) > 0) {
            captured_stdout->append(buf, static_cast<size_t>(n));
        }
        ::close(pipefd[0]);
    }

    int status = 0;
    if (::waitpid(pid, &status, 0) < 0) {
        return false;
    }
    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

} // namespace

FontZoom::FontZoom(const Terminal& term) : term_(term) {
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
        std::string out;
        const char* script =
            "tell application \"Terminal\" to if (count of windows) > 0 then "
            "get font size of current settings of selected tab of front window";
        if (run_exec_capture({"osascript", "-e", script}, &out)) {
            try {
                return std::stoi(out);
            } catch (...) {
            }
        }
    }
#endif
    return 0;
}

bool FontZoom::apply_native_font_size(int pt) const {
    pt = std::clamp(pt, kMinFontPt, kMaxFontPt);
#ifdef __APPLE__
    if (backend_ == FontBackend::MacTerminal) {
        std::string script =
            "tell application \"Terminal\" to if (count of windows) > 0 then "
            "set font size of current settings of selected tab of front window to " +
            std::to_string(pt);
        return run_exec_capture({"osascript", "-e", script.c_str()}, nullptr);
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

std::string FontZoom::step(int direction) {
    if (direction == 0) {
        return {};
    }
    const int dir = (direction > 0) ? 1 : -1;

    if (backend_ == FontBackend::MacTerminal || backend_ == FontBackend::Kitty) {
        int base = (font_size_ > 0) ? font_size_ : initial_font_size_;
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

    // Headless TTY / SSH / tmux: adjust text layout zoom & save both font_size and zoom_level
    zoom_level_ = std::clamp(zoom_level_ + dir, kMinZoomLevel, kMaxZoomLevel);
    font_size_ = std::clamp(kDefaultFontPt + zoom_level_ * kFontStepPt, kMinFontPt, kMaxFontPt);
    return "Масштаб: " + std::to_string(font_size_) + "pt (" +
           (zoom_level_ >= 0 ? "+" : "") + std::to_string(zoom_level_) + ")";
}

std::string FontZoom::reset() {
    if (backend_ == FontBackend::MacTerminal) {
        font_size_ = initial_font_size_;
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
    if (font_size_ > 0) {
        return std::to_string(font_size_) + "pt";
    }
    if (zoom_level_ != 0) {
        return "zoom " + std::string(zoom_level_ > 0 ? "+" : "") + std::to_string(zoom_level_);
    }
    return {};
}

} // namespace bible::tui
