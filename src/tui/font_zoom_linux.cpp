// DEDICATED UBUNTU / LINUX FONT ZOOM IMPLEMENTATION.
// Compiled exclusively on Linux (NOT APPLE) via CMakeLists.txt and Makefile.
// Modifying this file NEVER affects the macOS build (which compiles src/tui/font_zoom_macos.cpp).

#include "tui/font_zoom.hpp"

#include <algorithm>
#include <arpa/inet.h>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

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

// Localhost TCP request to forwarded font bridge (127.0.0.1:47831).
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
}

FontBackend FontZoom::detect_backend() noexcept {
    if (env_non_empty("BIBLE_SEARCH_NO_NATIVE_FONT")) {
        return FontBackend::None;
    }
    if (env_non_empty("BIBLE_SEARCH_FORCE_OSC66")) {
        return FontBackend::KittyOsc66;
    }
    const bool over_ssh = env_non_empty("SSH_CONNECTION") || env_non_empty("SSH_TTY");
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
        if (bridge_request(bridge_port_, "GET\n", 80, 1500, &rep)) {
            try {
                return std::stoi(rep);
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
    if (backend_ == FontBackend::RemoteBridge) {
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

void FontZoom::sync_from_terminal() {}

std::string FontZoom::step(int direction) {
    if (direction == 0) {
        return {};
    }
    const int dir = (direction > 0) ? 1 : -1;

    if (backend_ == FontBackend::RemoteBridge) {
        int base = (font_size_ > 0) ? font_size_ : initial_font_size_;
        int target = std::clamp(base + dir * kFontStepPt, kMinFontPt, kMaxFontPt);
        font_size_ = target;
        zoom_level_ = (target - kDefaultFontPt) / kFontStepPt;
        apply_native_font_size(font_size_);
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
    if (backend_ == FontBackend::RemoteBridge) {
        font_size_ = kDefaultFontPt;
        zoom_level_ = 0;
        apply_native_font_size(font_size_);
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
    if (backend_ == FontBackend::RemoteBridge) {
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
