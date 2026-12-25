#pragma once

#include <cstddef>
#include <string_view>
#include <sys/types.h>

namespace bible::tui {

struct TermSize {
    size_t cols = 80;
    size_t rows = 24;
};

class Terminal {
public:
    Terminal();
    ~Terminal();

    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;

    // Enter raw mode + alternate screen. Returns false if stdin/stdout is not a TTY.
    bool enter();
    void leave() noexcept;

    bool is_active() const noexcept { return active_; }
    TermSize size() const noexcept;

    // Returns true once if SIGWINCH arrived since last check.
    bool consume_resize() noexcept;

    // Returns true if termination signal (SIGTERM/SIGHUP) arrived.
    bool termination_requested() const noexcept;

    // Write entire frame buffer atomically to stdout.
    void write_all(std::string_view data) const noexcept;

    // Wait up to timeout_ms for input bytes on stdin; returns >0 if readable, 0 on timeout, -1 on EINTR/error.
    int poll_input(int timeout_ms) const noexcept;

    // Read available bytes from stdin without blocking indefinitely.
    ssize_t read_bytes(char* buf, size_t max_len) const noexcept;

private:
    bool active_ = false;
    struct TermiosHolder;
    TermiosHolder* orig_termios_ = nullptr;
};

} // namespace bible::tui
