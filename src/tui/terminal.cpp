#include "tui/terminal.hpp"

#include <cerrno>
#include <csignal>
#include <cstring>
#include <poll.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

namespace bible::tui {

namespace {

volatile sig_atomic_t g_resized = 0;
volatile sig_atomic_t g_terminate = 0;

void handle_sigwinch(int) noexcept {
    g_resized = 1;
}

void handle_terminate(int) noexcept {
    g_terminate = 1;
}

void write_fd_all(int fd, std::string_view data) noexcept {
    const char* ptr = data.data();
    size_t rem = data.size();
    while (rem > 0) {
        ssize_t n = ::write(fd, ptr, rem);
        if (n > 0) {
            ptr += n;
            rem -= static_cast<size_t>(n);
        } else if (n < 0 && errno == EINTR) {
            continue;
        } else {
            break;
        }
    }
}

} // namespace

struct Terminal::TermiosHolder {
    struct termios value {};
};

Terminal::Terminal() : orig_termios_(new TermiosHolder()) {}

Terminal::~Terminal() {
    leave();
    delete orig_termios_;
}

bool Terminal::enter() {
    if (active_) {
        return true;
    }
    if (!::isatty(STDIN_FILENO) || !::isatty(STDOUT_FILENO)) {
        return false;
    }
    if (::tcgetattr(STDIN_FILENO, &orig_termios_->value) != 0) {
        return false;
    }

    struct termios raw = orig_termios_->value;
    // Raw input: disable canonical mode, echo, signals (so Ctrl+Shift+C / Ctrl+C acts as hotkey),
    // flow control (Ctrl+S/Ctrl+Q), and CR->NL translation.
    raw.c_iflag &= static_cast<tcflag_t>(~(BRKINT | ICRNL | INPCK | ISTRIP | IXON));
    raw.c_oflag &= static_cast<tcflag_t>(~(OPOST));
    raw.c_cflag |= static_cast<tcflag_t>(CS8);
    raw.c_lflag &= static_cast<tcflag_t>(~(ECHO | ICANON | IEXTEN | ISIG));
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1; // 100ms read timeout

    if (::tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) != 0) {
        return false;
    }

    struct sigaction sa_winch {};
    sa_winch.sa_handler = handle_sigwinch;
    sigemptyset(&sa_winch.sa_mask);
    sa_winch.sa_flags = 0;
    ::sigaction(SIGWINCH, &sa_winch, nullptr);

    struct sigaction sa_term {};
    sa_term.sa_handler = handle_terminate;
    sigemptyset(&sa_term.sa_mask);
    sa_term.sa_flags = 0;
    ::sigaction(SIGTERM, &sa_term, nullptr);
    ::sigaction(SIGHUP, &sa_term, nullptr);

    g_resized = 0;
    g_terminate = 0;
    active_ = true;

    // Enter alternate screen, hide cursor, enable SGR mouse wheel,
    // enable xterm modifyOtherKeys + Kitty keyboard protocol (ignored safely by basic headless TTYs).
    write_all(
        "\x1b[?1049h"
        "\x1b[?25l"
        "\x1b[?1000h\x1b[?1006h"
        "\x1b[>4;2m"
        "\x1b[>1u"
        "\x1b[2J\x1b[H"
    );
    return true;
}

void Terminal::leave() noexcept {
    if (!active_) {
        return;
    }
    active_ = false;
    // Pop Kitty protocol, reset modifyOtherKeys, disable mouse, restore cursor, leave alt screen.
    write_all(
        "\x1b[<u"
        "\x1b[>4m"
        "\x1b[?1006l\x1b[?1000l"
        "\x1b[0m"
        "\x1b[?25h"
        "\x1b[?1049l"
    );
    ::tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios_->value);
}

TermSize Terminal::size() const noexcept {
    struct winsize ws {};
    if (::ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0 && ws.ws_row > 0) {
        return {static_cast<size_t>(ws.ws_col), static_cast<size_t>(ws.ws_row)};
    }
    return {80, 24};
}

bool Terminal::consume_resize() noexcept {
    if (g_resized) {
        g_resized = 0;
        return true;
    }
    return false;
}

bool Terminal::termination_requested() const noexcept {
    return g_terminate != 0;
}

void Terminal::write_all(std::string_view data) const noexcept {
    write_fd_all(STDOUT_FILENO, data);
}

int Terminal::poll_input(int timeout_ms) const noexcept {
    struct pollfd pfd {};
    pfd.fd = STDIN_FILENO;
    pfd.events = POLLIN;
    return ::poll(&pfd, 1, timeout_ms);
}

ssize_t Terminal::read_bytes(char* buf, size_t max_len) const noexcept {
    return ::read(STDIN_FILENO, buf, max_len);
}

} // namespace bible::tui
