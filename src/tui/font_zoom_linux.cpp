// DEDICATED UBUNTU / LINUX FONT ZOOM IMPLEMENTATION.
// Compiled exclusively on Linux (NOT APPLE) via CMakeLists.txt and Makefile.
// Modifying this file NEVER affects the macOS build (which compiles src/tui/font_zoom_macos.cpp).

#include "tui/font_zoom.hpp"

#include <algorithm>
#include <arpa/inet.h>
#include <cerrno>
#include <cmath>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fcntl.h>
#include <fstream>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <string>
#include <string_view>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>

namespace bible::tui {

namespace {

int64_t monotonic_ms() noexcept {
    struct timespec ts {};
    ::clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<int64_t>(ts.tv_sec) * 1000 + ts.tv_nsec / 1000000;
}

bool env_non_empty(const char* name) noexcept {
    const char* v = std::getenv(name);
    return v != nullptr && v[0] != '\0';
}

std::string env_string(const char* name) {
    const char* v = std::getenv(name);
    return (v != nullptr) ? std::string(v) : std::string();
}

bool env_contains(const char* name, const char* substr) noexcept {
    const char* v = std::getenv(name);
    return v != nullptr && std::strstr(v, substr) != nullptr;
}

bool env_equals(const char* name, const char* expected) noexcept {
    const char* v = std::getenv(name);
    return v != nullptr && std::strcmp(v, expected) == 0;
}

std::string trim_whitespace_and_quotes(std::string_view sv) {
    size_t b = 0;
    size_t e = sv.size();
    while (b < e && (sv[b] == ' ' || sv[b] == '\t' || sv[b] == '\r' || sv[b] == '\n')) {
        ++b;
    }
    while (e > b && (sv[e - 1] == ' ' || sv[e - 1] == '\t' || sv[e - 1] == '\r' || sv[e - 1] == '\n')) {
        --e;
    }
    if (e - b >= 2 && ((sv[b] == '\'' && sv[e - 1] == '\'') || (sv[b] == '"' && sv[e - 1] == '"'))) {
        ++b;
        --e;
    }
    while (b < e && (sv[b] == ' ' || sv[b] == '\t')) {
        ++b;
    }
    while (e > b && (sv[e - 1] == ' ' || sv[e - 1] == '\t')) {
        --e;
    }
    return std::string(sv.substr(b, e - b));
}

bool is_valid_gnome_uuid(std::string_view uuid) noexcept {
    if (uuid.size() < 8 || uuid.size() > 64) {
        return false;
    }
    for (char c : uuid) {
        bool ok = (c >= '0' && c <= '9') ||
                  (c >= 'a' && c <= 'f') ||
                  (c >= 'A' && c <= 'F') ||
                  c == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool parse_pango_font_desc(std::string_view raw, std::string& family_out, int& pt_out) {
    std::string cleaned = trim_whitespace_and_quotes(raw);
    if (cleaned.empty()) {
        return false;
    }
    size_t sp = cleaned.rfind(' ');
    if (sp == std::string::npos || sp + 1 >= cleaned.size()) {
        return false;
    }
    const char* num_start = cleaned.c_str() + sp + 1;
    char* end_ptr = nullptr;
    double parsed = std::strtod(num_start, &end_ptr);
    if (end_ptr == num_start || (end_ptr != nullptr && *end_ptr != '\0')) {
        return false;
    }
    int pt = static_cast<int>(std::lround(parsed));
    if (pt < FontZoom::kMinFontPt || pt > FontZoom::kMaxFontPt) {
        return false;
    }
    std::string fam = cleaned.substr(0, sp);
    while (!fam.empty() && (fam.back() == ' ' || fam.back() == '\t')) {
        fam.pop_back();
    }
    family_out = fam.empty() ? "Monospace" : std::move(fam);
    pt_out = pt;
    return true;
}

std::string find_in_path(const char* prog) {
    if (!prog || prog[0] == '\0') {
        return {};
    }
    if (std::strchr(prog, '/') != nullptr) {
        struct stat st {};
        if (::stat(prog, &st) == 0 && S_ISREG(st.st_mode) && ::access(prog, X_OK) == 0) {
            return std::string(prog);
        }
        return {};
    }
    const char* path_env = std::getenv("PATH");
    if (!path_env || path_env[0] == '\0') {
        return {};
    }
    std::string_view path_sv(path_env);
    size_t pos = 0;
    while (pos <= path_sv.size()) {
        size_t colon = path_sv.find(':', pos);
        std::string_view dir = (colon == std::string_view::npos)
                                   ? path_sv.substr(pos)
                                   : path_sv.substr(pos, colon - pos);
        if (!dir.empty()) {
            std::string candidate;
            candidate.reserve(dir.size() + 1 + std::strlen(prog));
            candidate.append(dir);
            if (candidate.back() != '/') {
                candidate.push_back('/');
            }
            candidate.append(prog);
            struct stat st {};
            if (::stat(candidate.c_str(), &st) == 0 && S_ISREG(st.st_mode) &&
                ::access(candidate.c_str(), X_OK) == 0) {
                return candidate;
            }
        }
        if (colon == std::string_view::npos) {
            break;
        }
        pos = colon + 1;
    }
    return {};
}

// Safe subprocess execution (fork + execvp, no shell) with hard timeout and EINTR resilience.
bool run_exec_capture(const std::vector<const char*>& argv,
                      int timeout_ms,
                      std::string* captured_stdout,
                      std::string* captured_stderr = nullptr) {
    if (argv.empty() || argv[0] == nullptr) {
        return false;
    }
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

    int out_fd = -1;
    int err_fd = -1;
    if (captured_stdout) {
        ::close(out_pipe[1]);
        out_fd = out_pipe[0];
        captured_stdout->clear();
        int fl = ::fcntl(out_fd, F_GETFL, 0);
        if (fl >= 0) ::fcntl(out_fd, F_SETFL, fl | O_NONBLOCK);
    }
    if (captured_stderr) {
        ::close(err_pipe[1]);
        err_fd = err_pipe[0];
        captured_stderr->clear();
        int fl = ::fcntl(err_fd, F_GETFL, 0);
        if (fl >= 0) ::fcntl(err_fd, F_SETFL, fl | O_NONBLOCK);
    }

    const int64_t deadline = monotonic_ms() + timeout_ms;
    bool timed_out = false;

    while (out_fd >= 0 || err_fd >= 0) {
        int64_t rem = deadline - monotonic_ms();
        if (rem <= 0) {
            timed_out = true;
            break;
        }
        struct pollfd pfds[2];
        nfds_t nfds = 0;
        if (out_fd >= 0) {
            pfds[nfds++] = {out_fd, POLLIN, 0};
        }
        if (err_fd >= 0) {
            pfds[nfds++] = {err_fd, POLLIN, 0};
        }
        int pr = ::poll(pfds, nfds, static_cast<int>(std::min<int64_t>(rem, 100)));
        if (pr < 0) {
            if (errno == EINTR) continue;
            break;
        }
        if (pr == 0) {
            continue;
        }
        for (nfds_t i = 0; i < nfds; ++i) {
            if (pfds[i].revents == 0) continue;
            char buf[512];
            ssize_t n = ::read(pfds[i].fd, buf, sizeof(buf));
            if (n > 0) {
                if (captured_stdout && pfds[i].fd == out_fd && captured_stdout->size() < 16384) {
                    captured_stdout->append(buf, static_cast<size_t>(n));
                } else if (captured_stderr && pfds[i].fd == err_fd && captured_stderr->size() < 4096) {
                    captured_stderr->append(buf, static_cast<size_t>(n));
                }
            } else if (n == 0 || (n < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR)) {
                if (pfds[i].fd == out_fd) {
                    ::close(out_fd);
                    out_fd = -1;
                } else if (pfds[i].fd == err_fd) {
                    ::close(err_fd);
                    err_fd = -1;
                }
            }
        }
    }

    if (out_fd >= 0) ::close(out_fd);
    if (err_fd >= 0) ::close(err_fd);

    int status = 0;
    while (true) {
        pid_t r = ::waitpid(pid, &status, WNOHANG);
        if (r == pid) {
            break;
        }
        if (r < 0) {
            if (errno == EINTR) continue;
            return false;
        }
        if (monotonic_ms() >= deadline) {
            timed_out = true;
            ::kill(pid, SIGKILL);
            while (::waitpid(pid, &status, 0) < 0 && errno == EINTR) {
            }
            break;
        }
        struct pollfd dummy {};
        ::poll(&dummy, 0, 10);
    }

    if (timed_out) {
        return false;
    }
    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

int read_alacritty_config_font_size() {
    std::string home = env_string("HOME");
    if (home.empty()) {
        return 0;
    }
    std::string cfg = home + "/.config/alacritty/alacritty.toml";
    std::ifstream in(cfg);
    if (!in.is_open()) {
        return 0;
    }
    bool in_font_section = false;
    std::string line;
    while (std::getline(in, line)) {
        std::string trimmed = trim_whitespace_and_quotes(line);
        if (trimmed.empty() || trimmed[0] == '#') continue;
        if (trimmed.front() == '[') {
            in_font_section = (trimmed == "[font]");
            continue;
        }
        if (in_font_section && trimmed.rfind("size", 0) == 0) {
            size_t eq = trimmed.find('=');
            if (eq != std::string::npos) {
                std::string rhs = trim_whitespace_and_quotes(std::string_view(trimmed).substr(eq + 1));
                char* end_ptr = nullptr;
                double v = std::strtod(rhs.c_str(), &end_ptr);
                if (end_ptr != rhs.c_str()) {
                    int pt = static_cast<int>(std::lround(v));
                    if (pt >= FontZoom::kMinFontPt && pt <= FontZoom::kMaxFontPt) {
                        return pt;
                    }
                }
            }
        }
    }
    return 0;
}

// Localhost TCP request to forwarded font bridge (127.0.0.1:47831).
// Resilient to SIGWINCH (EINTR), TCP fragmentation, and WAN SSH latency.
bool bridge_request(int port, std::string_view cmd, int connect_timeout_ms,
                    int read_timeout_ms, std::string* reply) {
    int fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        return false;
    }

    int nodelay = 1;
    ::setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &nodelay, sizeof(nodelay));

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
        const int64_t conn_deadline = monotonic_ms() + connect_timeout_ms;
        while (true) {
            int64_t rem = conn_deadline - monotonic_ms();
            if (rem <= 0) {
                ::close(fd);
                return false;
            }
            struct pollfd pfd {};
            pfd.fd = fd;
            pfd.events = POLLOUT;
            int pr = ::poll(&pfd, 1, static_cast<int>(rem));
            if (pr < 0) {
                if (errno == EINTR) continue;
                ::close(fd);
                return false;
            }
            if (pr == 0) {
                ::close(fd);
                return false;
            }
            break;
        }
        int so_err = 0;
        socklen_t slen = sizeof(so_err);
        if (::getsockopt(fd, SOL_SOCKET, SO_ERROR, &so_err, &slen) < 0 || so_err != 0) {
            ::close(fd);
            return false;
        }
    }

    const int64_t send_deadline = monotonic_ms() + read_timeout_ms;
    const char* ptr = cmd.data();
    size_t rem_bytes = cmd.size();
    while (rem_bytes > 0) {
        ssize_t n = ::send(fd, ptr, rem_bytes, MSG_NOSIGNAL);
        if (n > 0) {
            ptr += n;
            rem_bytes -= static_cast<size_t>(n);
        } else if (n < 0 && errno == EINTR) {
            continue;
        } else if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            int64_t rem = send_deadline - monotonic_ms();
            if (rem <= 0) {
                ::close(fd);
                return false;
            }
            struct pollfd wpfd {};
            wpfd.fd = fd;
            wpfd.events = POLLOUT;
            int pr = ::poll(&wpfd, 1, static_cast<int>(rem));
            if (pr < 0 && errno == EINTR) continue;
            if (pr <= 0) {
                ::close(fd);
                return false;
            }
        } else {
            ::close(fd);
            return false;
        }
    }

    if (reply) {
        reply->clear();
        const int64_t read_deadline = monotonic_ms() + read_timeout_ms;
        while (reply->size() < 128) {
            int64_t rem = read_deadline - monotonic_ms();
            if (rem <= 0) {
                ::close(fd);
                return false;
            }
            struct pollfd rpfd {};
            rpfd.fd = fd;
            rpfd.events = POLLIN;
            int pr = ::poll(&rpfd, 1, static_cast<int>(rem));
            if (pr < 0) {
                if (errno == EINTR) continue;
                ::close(fd);
                return false;
            }
            if (pr == 0) {
                ::close(fd);
                return false;
            }
            char buf[128];
            ssize_t n = ::recv(fd, buf, sizeof(buf), 0);
            if (n > 0) {
                reply->append(buf, static_cast<size_t>(n));
                if (reply->find('\n') != std::string::npos) {
                    break;
                }
            } else if (n == 0) {
                break;
            } else if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) {
                continue;
            } else {
                ::close(fd);
                return false;
            }
        }
        if (reply->empty()) {
            ::close(fd);
            return false;
        }
    }

    ::close(fd);
    return true;
}

bool bridge_request_with_retry(int port, std::string_view cmd, int connect_timeout_ms,
                               int read_timeout_ms, std::string* reply, int attempts = 2) {
    for (int i = 0; i < attempts; ++i) {
        if (bridge_request(port, cmd, connect_timeout_ms, read_timeout_ms, reply)) {
            return true;
        }
        if (i + 1 < attempts) {
            struct pollfd dummy {};
            ::poll(&dummy, 0, 40);
        }
    }
    return false;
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
            bridge_port_explicit_ = true;
        }
    }
    // Ghostty does not render VT100 DECDHL (\x1b#3/\x1b#4) and prints both halves as duplicate lines.
    if (env_contains("TERM", "ghostty") || env_non_empty("GHOSTTY_RESOURCES_DIR")) {
        decdhl_supported_ = false;
    }
    backend_ = detect_backend();
}

bool FontZoom::is_pt_backend() const noexcept {
    return (backend_ == FontBackend::XtermOsc50 && xterm_absolute_) ||
           backend_ == FontBackend::RemoteBridge ||
           backend_ == FontBackend::GnomeTerminal ||
           backend_ == FontBackend::Alacritty ||
           backend_ == FontBackend::KittyRemote ||
           backend_ == FontBackend::Konsole;
}

bool FontZoom::detect_gnome_terminal() {
    const bool has_gnome_env =
        env_non_empty("GNOME_TERMINAL_SCREEN") ||
        env_non_empty("GNOME_TERMINAL_SERVICE") ||
        (env_non_empty("VTE_VERSION") &&
         (env_non_empty("DISPLAY") || env_non_empty("WAYLAND_DISPLAY")) &&
         (env_contains("XDG_CURRENT_DESKTOP", "GNOME") ||
          env_contains("XDG_CURRENT_DESKTOP", "ubuntu") ||
          env_contains("XDG_CURRENT_DESKTOP", "Ubuntu")));
    if (!has_gnome_env) {
        return false;
    }
    if (find_in_path("gsettings").empty()) {
        return false;
    }

    std::string out;
    std::string uuid;
    if (run_exec_capture({"gsettings", "get", "org.gnome.Terminal.ProfilesList", "default"}, 600, &out)) {
        uuid = trim_whitespace_and_quotes(out);
    }
    if (!is_valid_gnome_uuid(uuid)) {
        out.clear();
        if (run_exec_capture({"gsettings", "get", "org.gnome.Terminal.ProfilesList", "list"}, 600, &out)) {
            size_t q1 = out.find('\'');
            if (q1 != std::string::npos) {
                size_t q2 = out.find('\'', q1 + 1);
                if (q2 != std::string::npos && q2 > q1 + 1) {
                    uuid = out.substr(q1 + 1, q2 - q1 - 1);
                }
            }
        }
    }
    if (!is_valid_gnome_uuid(uuid)) {
        return false;
    }

    gnome_profile_path_ = "org.gnome.Terminal.Legacy.Profile:/org/gnome/terminal/legacy/profiles:/:" + uuid + "/";
    int cur = query_gnome_terminal_font_size();
    if (cur >= kMinFontPt && cur <= kMaxFontPt) {
        initial_font_size_ = cur;
    }
    return true;
}

int FontZoom::query_gnome_terminal_font_size() const {
    if (gnome_profile_path_.empty()) {
        return 0;
    }
    std::string use_sys;
    bool using_system_font = false;
    if (run_exec_capture({"gsettings", "get", gnome_profile_path_.c_str(), "use-system-font"}, 500, &use_sys)) {
        using_system_font = (use_sys.find("true") != std::string::npos);
    }

    std::string font_raw;
    if (using_system_font) {
        if (run_exec_capture({"gsettings", "get", "org.gnome.desktop.interface", "monospace-font-name"},
                             500, &font_raw)) {
            std::string fam;
            int pt = 0;
            if (parse_pango_font_desc(font_raw, fam, pt)) {
                const_cast<FontZoom*>(this)->gnome_font_family_ = fam;
                return pt;
            }
        }
    }

    font_raw.clear();
    if (run_exec_capture({"gsettings", "get", gnome_profile_path_.c_str(), "font"}, 500, &font_raw)) {
        std::string fam;
        int pt = 0;
        if (parse_pango_font_desc(font_raw, fam, pt)) {
            const_cast<FontZoom*>(this)->gnome_font_family_ = fam;
            return pt;
        }
    }
    return 0;
}

bool FontZoom::apply_gnome_terminal_font_size(int pt) {
    if (gnome_profile_path_.empty()) {
        return false;
    }
    pt = std::clamp(pt, kMinFontPt, kMaxFontPt);
    run_exec_capture({"gsettings", "set", gnome_profile_path_.c_str(), "use-system-font", "false"},
                     600, nullptr);
    std::string desc = gnome_font_family_ + " " + std::to_string(pt);
    return run_exec_capture({"gsettings", "set", gnome_profile_path_.c_str(), "font", desc.c_str()},
                            600, nullptr);
}

bool FontZoom::detect_alacritty() {
    const bool has_alacritty_env =
        env_non_empty("ALACRITTY_SOCKET") ||
        env_non_empty("ALACRITTY_WINDOW_ID") ||
        (env_equals("TERM", "alacritty") &&
         (env_non_empty("DISPLAY") || env_non_empty("WAYLAND_DISPLAY")));
    if (!has_alacritty_env) {
        return false;
    }
    if (find_in_path("alacritty").empty()) {
        return false;
    }
    alacritty_window_id_ = env_string("ALACRITTY_WINDOW_ID");
    int cfg_pt = read_alacritty_config_font_size();
    if (cfg_pt >= kMinFontPt && cfg_pt <= kMaxFontPt) {
        initial_font_size_ = cfg_pt;
    }
    return true;
}

bool FontZoom::apply_alacritty_font_size(int pt) {
    pt = std::clamp(pt, kMinFontPt, kMaxFontPt);
    std::string kv = "font.size=" + std::to_string(pt);
    if (!alacritty_window_id_.empty()) {
        if (run_exec_capture({"alacritty", "msg", "config", "-w", alacritty_window_id_.c_str(), kv.c_str()},
                             600, nullptr)) {
            return true;
        }
    }
    return run_exec_capture({"alacritty", "msg", "config", kv.c_str()}, 600, nullptr);
}

bool FontZoom::detect_kitty_remote() {
    const bool has_kitty_env =
        env_non_empty("KITTY_WINDOW_ID") ||
        env_non_empty("KITTY_LISTEN_ON") ||
        env_contains("TERM", "kitty");
    if (!has_kitty_env) {
        return false;
    }
    if (find_in_path("kitty").empty()) {
        return false;
    }
    kitty_listen_on_ = env_string("KITTY_LISTEN_ON");
    std::string out;
    if (!kitty_listen_on_.empty()) {
        return run_exec_capture({"kitty", "@", "--to", kitty_listen_on_.c_str(), "ls"}, 500, &out);
    }
    return run_exec_capture({"kitty", "@", "ls"}, 500, &out);
}

bool FontZoom::apply_kitty_remote_font_size(int pt) {
    std::string pt_str = (pt <= 0) ? "0" : std::to_string(std::clamp(pt, kMinFontPt, kMaxFontPt));
    if (!kitty_listen_on_.empty()) {
        return run_exec_capture({"kitty", "@", "--to", kitty_listen_on_.c_str(), "set-font-size", pt_str.c_str()},
                                600, nullptr);
    }
    return run_exec_capture({"kitty", "@", "set-font-size", pt_str.c_str()}, 600, nullptr);
}

bool FontZoom::detect_konsole() {
    if (!env_non_empty("KONSOLE_DBUS_SERVICE")) {
        return false;
    }
    konsole_service_ = env_string("KONSOLE_DBUS_SERVICE");
    std::string win = env_string("KONSOLE_DBUS_WINDOW");
    if (win.rfind("/konsole/MainWindow", 0) == 0) {
        konsole_window_path_ = win;
    } else {
        konsole_window_path_ = "/konsole/MainWindow_1";
    }
    for (const char* tool : {"qdbus", "qdbus-qt5", "qdbus6", "gdbus"}) {
        if (!find_in_path(tool).empty()) {
            konsole_dbus_tool_ = tool;
            return true;
        }
    }
    return false;
}

bool FontZoom::apply_konsole_step(int delta_pt, bool reset_default) {
    if (konsole_service_.empty() || konsole_dbus_tool_.empty()) {
        return false;
    }
    auto trigger = [&](const char* action) -> bool {
        if (konsole_dbus_tool_ == "gdbus") {
            return run_exec_capture(
                {"gdbus", "call", "--session",
                 "--dest", konsole_service_.c_str(),
                 "--object-path", konsole_window_path_.c_str(),
                 "--method", "org.kde.KMainWindow.activateAction",
                 action},
                600, nullptr);
        }
        return run_exec_capture(
            {konsole_dbus_tool_.c_str(),
             konsole_service_.c_str(),
             konsole_window_path_.c_str(),
             "org.kde.KMainWindow.activateAction",
             action},
            600, nullptr);
    };

    if (reset_default) {
        return trigger("reset-font");
    }
    const char* act = (delta_pt > 0) ? "enlarge-font" : "shrink-font";
    int steps = std::min(20, std::abs(delta_pt));
    bool ok = true;
    for (int i = 0; i < steps; ++i) {
        if (!trigger(act)) {
            ok = false;
            break;
        }
    }
    return ok;
}

FontBackend FontZoom::detect_backend() noexcept {
    if (env_non_empty("BIBLE_SEARCH_NO_NATIVE_FONT")) {
        return FontBackend::None;
    }
    if (env_non_empty("BIBLE_SEARCH_FORCE_OSC66")) {
        return FontBackend::KittyOsc66;
    }

    const bool over_ssh = env_non_empty("SSH_CONNECTION") || env_non_empty("SSH_TTY");
    // Remote font bridge is strictly opt-in (BIBLE_SEARCH_BRIDGE_PORT) so default SSH runs
    // always use native terminal output without silently depending on an external bridge.
    if (bridge_port_explicit_) {
        std::string rep;
        if (bridge_request_with_retry(bridge_port_, "GET\n", 200, 1000, &rep, 2)) {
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

    // Native Ubuntu / Linux desktop terminal emulators (local session without SSH)
    if (!over_ssh) {
        if (detect_gnome_terminal()) {
            return FontBackend::GnomeTerminal;
        }
        if (detect_alacritty()) {
            return FontBackend::Alacritty;
        }
        if (detect_kitty_remote()) {
            return FontBackend::KittyRemote;
        }
        if (detect_konsole()) {
            return FontBackend::Konsole;
        }
    }

    if (env_non_empty("XTERM_VERSION")) {
        return FontBackend::XtermOsc50;
    }
    // OSC 66 (Kitty Text Sizing Protocol) is never assumed blindly by TERM name:
    // probe_terminal() actively verifies cursor advance (col >= 3) so terminals
    // that swallow OSC 66 without rendering (e.g. Ghostty 1.4) never lose text.
    return FontBackend::None;
}

bool FontZoom::probe_osc66_support() const {
    if (!term_.is_active()) {
        return false;
    }
    term_.write_all("\x1b[1;1H\x1b[2K\x1b]66;s=2; \x1b\\\x1b[6n");

    const int max_iters = (env_non_empty("SSH_CONNECTION") || env_non_empty("SSH_TTY")) ? 20 : 6;
    std::string resp;
    for (int iter = 0; iter < max_iters; ++iter) {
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

// Query xterm font via OSC 50 "?" + cell size via CSI 16 t, terminated by DSR sentinel (CSI 5 n).
// Stock xterm ignores relative "#+1" with TrueType (-fa) fonts, so absolute "face:size=N" is used.
// If xterm does not answer (allowFontOps=false), font ops are impossible -> DECDHL fallback.
bool FontZoom::probe_xterm_font() {
    if (!term_.is_active()) {
        return false;
    }
    term_.write_all("\x1b]50;?\x07\x1b[16t\x1b[5n");
    std::string resp;
    const int64_t deadline = monotonic_ms() + 600;
    while (resp.find("\x1b[0n") == std::string::npos) {
        int64_t rem = deadline - monotonic_ms();
        if (rem <= 0) break;
        if (term_.poll_input(static_cast<int>(rem)) <= 0) continue;
        char buf[256];
        ssize_t n = term_.read_bytes(buf, sizeof(buf));
        if (n <= 0) continue;
        resp.append(buf, static_cast<size_t>(n));
    }

    int cell_h = 0;
    if (auto p = resp.find("\x1b[6;"); p != std::string::npos) {
        cell_h = std::atoi(resp.c_str() + p + 4);
    }

    auto o = resp.find("\x1b]50;");
    if (o == std::string::npos) {
        return false;
    }
    size_t start = o + 5;
    size_t end = resp.find_first_of("\x07\x1b", start);
    std::string face = resp.substr(start, end == std::string::npos ? std::string::npos : end - start);
    if (face.rfind("xft:", 0) == 0) {
        face.erase(0, 4);
    }
    int pt = 0;
    if (auto sp = face.find(":size="); sp != std::string::npos) {
        pt = static_cast<int>(std::lround(std::strtod(face.c_str() + sp + 6, nullptr)));
        face.erase(sp);
    } else if (auto colon = face.find(':'); colon != std::string::npos) {
        face.erase(colon);
    }
    if (face.empty()) {
        return false;
    }
    if (face[0] == '-' || face.find('*') != std::string::npos) {
        // Bitmap XLFD font: relative font-menu stepping (#+1) works for bitmap fonts.
        xterm_absolute_ = false;
        return true;
    }
    if (pt < kMinFontPt || pt > kMaxFontPt) {
        // Estimate from cell height: line height ~= 1.67 * pt px at 96 dpi.
        pt = (cell_h > 0) ? static_cast<int>(std::lround(cell_h * 0.6)) : kDefaultFontPt;
    }
    xterm_face_ = face;
    xterm_absolute_ = true;
    initial_font_size_ = std::clamp(pt, kMinFontPt, kMaxFontPt);
    return true;
}

void FontZoom::probe_terminal() {
    if (env_non_empty("BIBLE_SEARCH_NO_NATIVE_FONT")) {
        return;
    }
    if (backend_ == FontBackend::XtermOsc50 && !probe_xterm_font()) {
        backend_ = FontBackend::None;  // xterm with allowFontOps=false: visible DECDHL 2x fallback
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
        if (!decdhl_supported_) {
            return {};
        }
        if (zoom_level_ == 1) return {false, true, false, 2, 0, 0, 2, 2};
        if (zoom_level_ >= 2) return {false, true, true, 2, 0, 0, 2, 2};
    }
    return {};
}

int FontZoom::query_native_font_size() const {
    if (backend_ == FontBackend::RemoteBridge) {
        std::string rep;
        if (bridge_request_with_retry(bridge_port_, "GET\n", 200, 1500, &rep, 2)) {
            try {
                return std::stoi(rep);
            } catch (...) {
            }
        }
        return 0;
    }
    if (backend_ == FontBackend::GnomeTerminal) {
        return query_gnome_terminal_font_size();
    }
    return 0;
}

bool FontZoom::apply_native_font_size(int pt) {
    pt = std::clamp(pt, kMinFontPt, kMaxFontPt);
    last_error_.clear();

    if (backend_ == FontBackend::RemoteBridge) {
        std::string cmd = "SET " + std::to_string(pt) + "\n";
        std::string rep;
        bool ok = bridge_request_with_retry(bridge_port_, cmd, 200, 1200, &rep, 2);
        return ok && rep.rfind("OK", 0) == 0;
    }
    if (backend_ == FontBackend::XtermOsc50 && xterm_absolute_) {
        std::string seq = "\x1b]50;" + xterm_face_ + ":size=" + std::to_string(pt) + "\x07";
        term_.write_all(seq);
        return true;
    }
    if (backend_ == FontBackend::GnomeTerminal) {
        return apply_gnome_terminal_font_size(pt);
    }
    if (backend_ == FontBackend::Alacritty) {
        return apply_alacritty_font_size(pt);
    }
    if (backend_ == FontBackend::KittyRemote) {
        return apply_kitty_remote_font_size(pt);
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
    if (is_pt_backend()) {
        zoom_level_ = std::clamp(saved_zoom_level, kMinZoomLevel, kMaxZoomLevel);
        if (saved_font_size >= kMinFontPt && saved_font_size <= kMaxFontPt) {
            font_size_ = saved_font_size;
            zoom_level_ = (font_size_ - initial_font_size_) / kFontStepPt;
            if (backend_ == FontBackend::Konsole) {
                int delta = font_size_ - initial_font_size_;
                if (delta != 0) {
                    apply_konsole_step(delta, false);
                }
            } else {
                apply_native_font_size(font_size_);
            }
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
    if (backend_ == FontBackend::GnomeTerminal) {
        int cur = query_gnome_terminal_font_size();
        if (cur >= kMinFontPt && cur <= kMaxFontPt) {
            if (font_size_ > 0 || cur != initial_font_size_) {
                font_size_ = cur;
            }
        }
    }
}

std::string FontZoom::step(int direction) {
    if (direction == 0) {
        return {};
    }
    const int dir = (direction > 0) ? 1 : -1;

    if (is_pt_backend()) {
        int base = (font_size_ > 0) ? font_size_ : initial_font_size_;
        int target = std::clamp(base + dir * kFontStepPt, kMinFontPt, kMaxFontPt);
        int delta = target - base;
        font_size_ = target;
        zoom_level_ = (target - kDefaultFontPt) / kFontStepPt;
        if (backend_ == FontBackend::Konsole) {
            if (delta != 0) {
                apply_konsole_step(delta, false);
            }
        } else {
            apply_native_font_size(font_size_);
        }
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

    if (!decdhl_supported_) {
        zoom_level_ = 0;
        font_size_ = 0;
        return "Используйте Cmd++/Cmd+-";
    }
    zoom_level_ = std::clamp(zoom_level_ + dir, 0, 2);
    font_size_ = (zoom_level_ == 0) ? 0 : (zoom_level_ == 1 ? 24 : 28);
    if (zoom_level_ == 0) return "Шрифт: 1x";
    if (zoom_level_ == 1) return "Шрифт: 2x";
    return "Шрифт: 2x bold";
}

std::string FontZoom::reset() {
    if (is_pt_backend()) {
        int target = std::clamp(initial_font_size_, kMinFontPt, kMaxFontPt);
        font_size_ = target;
        zoom_level_ = 0;
        if (backend_ == FontBackend::KittyRemote) {
            apply_kitty_remote_font_size(0);
        } else if (backend_ == FontBackend::Konsole) {
            apply_konsole_step(0, true);
        } else {
            apply_native_font_size(font_size_);
        }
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
    if (is_pt_backend()) {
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
        if (!decdhl_supported_) {
            return "Cmd+/-";
        }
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
