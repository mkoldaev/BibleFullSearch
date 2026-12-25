#pragma once

#include "tui/terminal.hpp"

#include <cstddef>
#include <string>
#include <string_view>

namespace bible::tui {

enum class Key {
    None,
    Resize,
    Char,
    Up,
    Down,
    Left,
    Right,
    ShiftLeft,
    ShiftRight,
    PageUp,
    PageDown,
    Home,
    End,
    Enter,
    Escape,
    Backspace,
    Tab,
    CtrlShiftC,
    CtrlShiftB,
    CtrlShiftF,
    CtrlQ,
    ZoomIn,
    ZoomOut,
    ZoomReset,
    MouseWheelUp,
    MouseWheelDown
};

struct KeyEvent {
    Key key = Key::None;
    std::string utf8; // populated when key == Key::Char
};

// Pure parser for raw terminal byte sequences (exposed for unit testing).
// Sets `consumed` to the number of bytes consumed from `buf`.
// Returns Key::None with consumed == 0 if `buf` holds an incomplete escape/UTF-8 sequence.
KeyEvent parse_input_sequence(std::string_view buf, size_t& consumed, bool eof_timeout = true);

class InputReader {
public:
    explicit InputReader(Terminal& term) : term_(term) {}

    KeyEvent next_event(int timeout_ms = 50);

private:
    Terminal& term_;
    std::string pending_;
};

} // namespace bible::tui
