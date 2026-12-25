// FROZEN MACOS IMPLEMENTATION — DO NOT MODIFY WHEN WORKING ON UBUNTU/LINUX.
// Compiled exclusively on Darwin (macOS) via CMakeLists.txt (if(APPLE)) and Makefile (UNAME_S == Darwin).

#include "tui/font_zoom.hpp"

#include <algorithm>
#include <arpa/inet.h>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <string>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace bible::tui {

namespace {

bool env_non_empty(const char* name) noexcept {
    const char* v = std::getenv(name);
    return v != nullptr && v[0] != '\0';
}

bool env_contains(const char* name, const char* substr) noexcept {
    const char* v = std::getenv(name);
    return v != nullptr && std::strstr(v, substr) != nullptr;
}

bool env_equals(const char* name, const char* expected) noexcept {
    const char* v = std::getenv(name);
    return v != nullptr && std::string(v) == expected;
}

bool is_accessibility_trusted() noexcept {
    void* lib = ::dlopen(
        "/System/Library/Frameworks/ApplicationServices.framework/ApplicationServices",
        RTLD_LAZY);
    if (!lib) {
        return false;
    }
    void* sym = ::dlsym(lib, "AXIsProcessTrusted");
    if (!sym) {
        return false;
    }
    using Fn = unsigned char (*)();
    Fn fn = nullptr;
    std::memcpy(&fn, &sym, sizeof(fn));
    return fn && (fn() != 0);
}

bool bridge_request(int port, std::string_view cmd, int connect_timeout_ms,
                    int read_timeout_ms, std::string* reply) {
    int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        return false;
    }

    int flags = ::fcntl(fd, F_GETFL, 0);
    if (flags >= 0) {
        ::fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    }

    struct sockaddr_in addr {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<uint16_t>(port));
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int rc = ::connect(fd, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr));
    if (rc < 0) {
        if (errno != EINPROGRESS) {
            ::close(fd);
            return false;
        }
        struct pollfd pfd {};
        pfd.fd = fd;
        pfd.events = POLLOUT;
        if (::poll(&pfd, 1, connect_timeout_ms) <= 0) {
            ::close(fd);
            return false;
        }
        int so_err = 0;
        socklen_t slen = sizeof(so_err);
        if (::getsockopt(fd, SOL_SOCKET, SO_ERROR, &so_err, &slen) < 0 || so_err != 0) {
            ::close(fd);
            return false;
        }
    }

    if (flags >= 0) {
        ::fcntl(fd, F_SETFL, flags);
    }

    const char* ptr = cmd.data();
    size_t rem = cmd.size();
    while (rem > 0) {
        ssize_t n = ::send(fd, ptr, rem, 0);
        if (n > 0) {
            ptr += n;
            rem -= static_cast<size_t>(n);
        } else if (n < 0 && errno == EINTR) {
            continue;
        } else {
            ::close(fd);
            return false;
        }
    }

    if (reply) {
        reply->clear();
        struct pollfd rpfd {};
        rpfd.fd = fd;
        rpfd.events = POLLIN;
        if (::poll(&rpfd, 1, read_timeout_ms) <= 0) {
            ::close(fd);
            return false;
        }
        char buf[128];
        ssize_t n = ::recv(fd, buf, sizeof(buf), 0);
        if (n <= 0) {
            ::close(fd);
            return false;
        }
        reply->assign(buf, static_cast<size_t>(n));
    }

    ::close(fd);
    return true;
}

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

std::string TextScale::osc66_meta() const {
    if (!use_osc66 || s <= 1) {
        return {};
    }
    std::string m = "s=" + std::to_string(s);
    if (n > 0 && d > n) {
        m += ":n=" + std::to_string(n) + ":d=" + std::to_string(d) + ":v=2";
    }
    return m;
}

FontZoom::FontZoom(const Terminal& term) : term_(term) {
    if (const char* tn = ::ttyname(STDIN_FILENO); tn != nullptr && tn[0] != '\0') {
        tty_path_ = tn;
    }
    if (const char* p = std::getenv("BIBLE_SEARCH_BRIDGE_PORT"); p && p[0] != '\0') {
        int val = std::atoi(p);
        if (val > 0 && val < 65536) {
            bridge_port_ = val;
        }
    }
    backend_ = detect_backend();
    if (backend_ == FontBackend::MacTerminal) {
        int cur = query_native_font_size();
        if (cur >= kMinFontPt && cur <= kMaxFontPt) {
            initial_font_size_ = cur;
        }
    }
}

FontBackend FontZoom::detect_backend() noexcept {
    if (env_non_empty("BIBLE_SEARCH_NO_NATIVE_FONT")) {
        return FontBackend::None;
    }
    if (env_non_empty("BIBLE_SEARCH_FORCE_OSC66")) {
        return FontBackend::KittyOsc66;
    }
    const bool over_ssh = env_non_empty("SSH_CONNECTION") || env_non_empty("SSH_TTY");
    if (!over_ssh && env_equals("TERM_PROGRAM", "Apple_Terminal")) {
        return FontBackend::MacTerminal;
    }
    if (over_ssh) {
        std::string rep;
        if (bridge_request(bridge_port_, "GET\n", 80, 800, &rep)) {
            try {
                int pt = std::stoi(rep);
                if (pt >= kMinFontPt && pt <= kMaxFontPt) {
                    initial_font_size_ = pt;
                    return FontBackend::RemoteBridge;
                }
            } catch (...) {
            }
        }
    }
    if (env_non_empty("KITTY_WINDOW_ID") || env_contains("TERM", "kitty")) {
        return FontBackend::KittyOsc66;
    }
    if (env_non_empty("XTERM_VERSION")) {
        return FontBackend::XtermOsc50;
    }
    return FontBackend::None;
}

bool FontZoom::probe_osc66_support() const {
    if (!term_.is_active()) {
        return false;
    }
    term_.write_all("\x1b[1;1H\x1b[2K\x1b]66;s=2; \x1b\\\x1b[6n");

    std::string resp;
    for (int iter = 0; iter < 6; ++iter) {
        if (term_.poll_input(25) <= 0) {
            if (!resp.empty()) break;
            continue;
        }
        char buf[64];
        ssize_t n = term_.read_bytes(buf, sizeof(buf));
        if (n <= 0) break;
        resp.append(buf, static_cast<size_t>(n));
        if (resp.find('R') != std::string::npos) {
            break;
        }
    }

    term_.write_all("\x1b[1;1H\x1b[2K");

    auto esc = resp.find("\x1b[");
    if (esc == std::string::npos) {
        return false;
    }
    auto semi = resp.find(';', esc + 2);
    auto rpos = resp.find('R', esc + 2);
    if (semi == std::string::npos || rpos == std::string::npos || semi >= rpos) {
        return false;
    }
    try {
        int col = std::stoi(resp.substr(semi + 1, rpos - semi - 1));
        return col >= 3;
    } catch (...) {
        return false;
    }
}

void FontZoom::probe_terminal() {
    if (env_non_empty("BIBLE_SEARCH_NO_NATIVE_FONT")) {
        return;
    }
    if (backend_ == FontBackend::None) {
        if (probe_osc66_support()) {
            backend_ = FontBackend::KittyOsc66;
        }
    }
}

TextScale FontZoom::text_scale() const noexcept {
    if (backend_ == FontBackend::KittyOsc66) {
        switch (zoom_level_) {
            case 1: return {true, false, false, 2, 5, 8, 2, 2};
            case 2: return {true, false, false, 2, 3, 4, 2, 2};
            case 3: return {true, false, false, 2, 7, 8, 2, 2};
            case 4: return {true, false, false, 2, 0, 0, 2, 2};
            case 5: return {true, false, false, 3, 5, 6, 3, 3};
            case 6: return {true, false, false, 3, 0, 0, 3, 3};
            default: return {};
        }
    }
    if (backend_ == FontBackend::None) {
        if (zoom_level_ == 1) return {false, true, false, 2, 0, 0, 2, 2};
        if (zoom_level_ >= 2) return {false, true, true, 2, 0, 0, 2, 2};
    }
    return {};
}

int FontZoom::query_native_font_size() const {
    if (backend_ == FontBackend::RemoteBridge) {
        std::string rep;
        if (bridge_request(bridge_port_, "GET\n", 40, 1500, &rep)) {
            try {
                return std::stoi(rep);
            } catch (...) {
            }
        }
        return 0;
    }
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
    return 0;
}

bool FontZoom::apply_native_font_size(int pt) {
    pt = std::clamp(pt, kMinFontPt, kMaxFontPt);
    last_error_.clear();

    if (backend_ == FontBackend::RemoteBridge) {
        std::string cmd = "SET " + std::to_string(pt) + "\n";
        std::string rep;
        bool ok = bridge_request(bridge_port_, cmd, 100, 800, &rep);
        return ok && rep.rfind("OK", 0) == 0;
    }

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
        const bool can_clear_override = is_accessibility_trusted();
        std::string clear_block;
        if (can_clear_override) {
            clear_block =
                "      if (id of targetWin) is (id of front window) then\n"
                "        try\n"
                "          tell application \"System Events\" to tell process \"Terminal\" to keystroke \"0\" using command down\n"
                "          delay 0.08\n"
                "          set font size of current settings of targetTab to " + pt_s + "\n"
                "          delay 0.06\n"
                "          set bounds of targetWin to b0\n"
                "          delay 0.04\n"
                "        end try\n"
                "      end if\n";
        }

        std::string script =
            "tell application \"Terminal\"\n" +
            target_block +
            "  if targetTab is not missing value then\n"
            "    set b0 to bounds of targetWin\n"
            "    set c0 to number of columns of targetTab\n"
            "    set r0 to number of rows of targetTab\n"
            "    set f0 to font size of current settings of targetTab\n"
            "    set font size of current settings of targetTab to " + pt_s + "\n"
            "    delay 0.05\n"
            "    set bounds of targetWin to b0\n"
            "    delay 0.04\n"
            "    if (f0 is not " + pt_s + ") and ((number of columns of targetTab) is c0) and ((number of rows of targetTab) is r0) then\n" +
            clear_block +
            "      if ((number of columns of targetTab) is c0) and ((number of rows of targetTab) is r0) then\n"
            "        set font size of current settings of targetTab to f0\n"
            "        return \"LOCKED\"\n"
            "      end if\n"
            "    end if\n"
            "    return \"OK\"\n"
            "  end if\n"
            "end tell";

        std::string out;
        std::string err;
        bool ok = run_exec_capture({"osascript", "-e", script.c_str()}, &out, &err);
        if (!ok && !err.empty()) {
            while (!err.empty() && (err.back() == '\n' || err.back() == '\r')) err.pop_back();
            last_error_ = err;
            return false;
        }
        if (out.find("LOCKED") != std::string::npos) {
            last_error_ = "нажмите ⌘0 в Terminal";
            return false;
        }
        return ok;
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
    if (backend_ == FontBackend::MacTerminal || backend_ == FontBackend::RemoteBridge) {
        zoom_level_ = std::clamp(saved_zoom_level, kMinZoomLevel, kMaxZoomLevel);
        if (saved_font_size >= kMinFontPt && saved_font_size <= kMaxFontPt) {
            font_size_ = saved_font_size;
            apply_native_font_size(font_size_);
        } else {
            font_size_ = 0;
        }
        return;
    }
    if (backend_ == FontBackend::KittyOsc66) {
        zoom_level_ = std::clamp(saved_zoom_level, 0, kMaxOsc66Level);
        font_size_ = (saved_font_size >= kMinFontPt && saved_font_size <= kMaxFontPt)
                         ? saved_font_size
                         : 0;
        return;
    }
    if (backend_ == FontBackend::None) {
        zoom_level_ = std::clamp(saved_zoom_level, 0, 2);
        font_size_ = (saved_font_size >= kMinFontPt && saved_font_size <= kMaxFontPt)
                         ? saved_font_size
                         : 0;
        return;
    }
    zoom_level_ = std::clamp(saved_zoom_level, kMinZoomLevel, kMaxZoomLevel);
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

    if (backend_ == FontBackend::MacTerminal || backend_ == FontBackend::RemoteBridge) {
        int base = (font_size_ > 0) ? font_size_ : initial_font_size_;
        if (backend_ == FontBackend::MacTerminal) {
            int live = query_native_font_size();
            if (live >= kMinFontPt && live <= kMaxFontPt) {
                base = live;
            }
        }
        int target = std::clamp(base + dir * kFontStepPt, kMinFontPt, kMaxFontPt);
        if (!apply_native_font_size(target) && !last_error_.empty()) {
            return "Terminal: " + last_error_ + " (сброс ⌘+/⌘-)";
        }
        font_size_ = target;
        zoom_level_ = (target - kDefaultFontPt) / kFontStepPt;
        return "Шрифт: " + std::to_string(font_size_) + " pt";
    }

    if (backend_ == FontBackend::KittyOsc66) {
        zoom_level_ = std::clamp(zoom_level_ + dir, 0, kMaxOsc66Level);
        static constexpr int kApproxPt[] = {12, 15, 18, 21, 24, 30, 36};
        font_size_ = (zoom_level_ == 0) ? 0 : kApproxPt[zoom_level_];
        return "Шрифт: " + status_label();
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

    zoom_level_ = std::clamp(zoom_level_ + dir, 0, 2);
    font_size_ = (zoom_level_ == 0) ? 0 : (zoom_level_ == 1 ? 24 : 28);
    if (zoom_level_ == 0) return "Шрифт: 1x";
    if (zoom_level_ == 1) return "Шрифт: 2x";
    return "Шрифт: 2x bold";
}

std::string FontZoom::reset() {
    if (backend_ == FontBackend::MacTerminal || backend_ == FontBackend::RemoteBridge) {
        if (!apply_native_font_size(kDefaultFontPt) && !last_error_.empty()) {
            return "Terminal: " + last_error_ + " (сброс ⌘+/⌘-)";
        }
        font_size_ = kDefaultFontPt;
        zoom_level_ = 0;
        return "Шрифт сброшен: " + std::to_string(font_size_) + " pt";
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
    if (backend_ == FontBackend::MacTerminal || backend_ == FontBackend::RemoteBridge) {
        int shown = (font_size_ > 0) ? font_size_ : initial_font_size_;
        return std::to_string(shown) + "pt";
    }
    if (backend_ == FontBackend::KittyOsc66) {
        switch (zoom_level_) {
            case 1: return "1.25x";
            case 2: return "1.5x";
            case 3: return "1.75x";
            case 4: return "2x";
            case 5: return "2.5x";
            case 6: return "3x";
            default: return {};
        }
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
