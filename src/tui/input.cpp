#include "tui/input.hpp"

#include <cctype>
#include <cstdlib>
#include <vector>

namespace bible::tui {

namespace {

size_t utf8_expected_len(unsigned char lead) noexcept {
    if (lead < 0x80) return 1;
    if ((lead & 0xE0) == 0xC0) return 2;
    if ((lead & 0xF0) == 0xE0) return 3;
    if ((lead & 0xF8) == 0xF0) return 4;
    return 1;
}

Key map_ctrl_letter(int codepoint) noexcept {
    // Support Latin and Russian keyboard layouts (C/С, B/И, F/А, Q/Й) + font zoom (+/- /0)
    switch (codepoint) {
        case 'c': case 'C': case 0x0441: case 0x0421: // c / с
            return Key::CtrlShiftC;
        case 'b': case 'B': case 0x0438: case 0x0418: // b / и
            return Key::CtrlShiftB;
        case 'f': case 'F': case 0x0430: case 0x0410: // f / а
            return Key::CtrlShiftF;
        case 'q': case 'Q': case 0x0439: case 0x0419: // q / й
            return Key::CtrlQ;
        case '+': case '=': case 57413: // Ctrl++ / Ctrl+= / Ctrl+KP_Add
            return Key::ZoomIn;
        case '-': case '_': case 57412: // Ctrl+- / Ctrl+_ / Ctrl+KP_Subtract
            return Key::ZoomOut;
        case '0': case 57399:           // Ctrl+0 / Ctrl+KP_0
            return Key::ZoomReset;
        default:
            return Key::None;
    }
}

std::vector<int> parse_csi_params(std::string_view body) {
    std::vector<int> params;
    int cur = 0;
    bool has_digit = false;
    bool in_subparam = false;
    for (char ch : body) {
        if (ch >= '0' && ch <= '9') {
            if (!in_subparam) {
                cur = cur * 10 + (ch - '0');
                has_digit = true;
            }
        } else if (ch == ':') {
            in_subparam = true;
        } else if (ch == ';') {
            params.push_back(has_digit ? cur : 0);
            cur = 0;
            has_digit = false;
            in_subparam = false;
        }
    }
    if (has_digit || !params.empty()) {
        params.push_back(has_digit ? cur : 0);
    }
    return params;
}

} // namespace

KeyEvent parse_input_sequence(std::string_view buf, size_t& consumed, bool eof_timeout) {
    consumed = 0;
    if (buf.empty()) {
        return {};
    }

    const unsigned char c0 = static_cast<unsigned char>(buf[0]);

    // Escape sequences
    if (c0 == 0x1B) {
        if (buf.size() == 1) {
            if (!eof_timeout) {
                return {};
            }
            consumed = 1;
            return {Key::Escape, {}};
        }

        const char c1 = buf[1];

        // SS3 sequences: ESC O ...
        if (c1 == 'O') {
            if (buf.size() < 3) {
                if (!eof_timeout) return {};
                consumed = buf.size();
                return {Key::Escape, {}};
            }
            // Handle ESC O 2 C / ESC O 2 D (some terminals send modifier in SS3)
            if (buf[2] == '2' && buf.size() >= 4) {
                if (buf[3] == 'C') { consumed = 4; return {Key::ShiftRight, {}}; }
                if (buf[3] == 'D') { consumed = 4; return {Key::ShiftLeft, {}}; }
            }
            consumed = 3;
            switch (buf[2]) {
                case 'A': return {Key::Up, {}};
                case 'B': return {Key::Down, {}};
                case 'C': return {Key::Right, {}};
                case 'D': return {Key::Left, {}};
                case 'H': return {Key::Home, {}};
                case 'F': return {Key::End, {}};
                default:  return {Key::None, {}};
            }
        }

        // CSI sequences: ESC [ ...
        if (c1 == '[') {
            // Find final byte in range 0x40..0x7E
            size_t end = 2;
            while (end < buf.size()) {
                unsigned char ch = static_cast<unsigned char>(buf[end]);
                if (ch >= 0x40 && ch <= 0x7E) {
                    break;
                }
                ++end;
            }
            if (end >= buf.size()) {
                if (!eof_timeout && buf.size() < 32) {
                    return {};
                }
                consumed = buf.size();
                return {Key::Escape, {}};
            }

            consumed = end + 1;
            const char final_ch = buf[end];
            const std::string_view body = buf.substr(2, end - 2);

            // SGR Mouse events: ESC [ < btn ; x ; y M/m
            if (!body.empty() && body[0] == '<' && (final_ch == 'M' || final_ch == 'm')) {
                auto p = parse_csi_params(body.substr(1));
                if (final_ch == 'M' && !p.empty()) {
                    if (p[0] == 64) return {Key::MouseWheelUp, {}};
                    if (p[0] == 65) return {Key::MouseWheelDown, {}};
                }
                return {Key::None, {}};
            }

            // Kitty keyboard protocol (CSI u): ESC [ codepoint ; modifiers u
            if (final_ch == 'u') {
                auto p = parse_csi_params(body);
                if (!p.empty()) {
                    int cp = p[0];
                    int mod = (p.size() >= 2 && p[1] > 0) ? (p[1] - 1) : 0;
                    bool has_ctrl = (mod & 4) != 0;
                    if (has_ctrl) {
                        Key mapped = map_ctrl_letter(cp);
                        if (mapped != Key::None) {
                            return {mapped, {}};
                        }
                    }
                    if (cp == 27) return {Key::Escape, {}};
                    if (cp == 13) return {Key::Enter, {}};
                    if (cp == 9) return {Key::Tab, {}};
                    if (cp == 127 || cp == 8) return {Key::Backspace, {}};
                    // Printable single character via CSI-u (if Shift only or no ctrl/alt)
                    if (!has_ctrl && (mod & 2) == 0 && cp >= 32) {
                        std::string s;
                        if (cp < 0x80) {
                            s.push_back(static_cast<char>(cp));
                        } else if (cp < 0x800) {
                            s.push_back(static_cast<char>(0xC0 | (cp >> 6)));
                            s.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
                        } else if (cp < 0x10000) {
                            s.push_back(static_cast<char>(0xE0 | (cp >> 12)));
                            s.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
                            s.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
                        }
                        return {Key::Char, std::move(s)};
                    }
                }
                return {Key::None, {}};
            }

            auto params = parse_csi_params(body);
            int mod_mask = 0;
            if (params.size() >= 2 && params[1] > 0) {
                mod_mask = params[1] - 1;
            } else if (params.size() == 1 && (final_ch == 'C' || final_ch == 'D') && params[0] > 1) {
                mod_mask = params[0] - 1;
            }
            const bool has_shift = (mod_mask & 1) != 0;

            switch (final_ch) {
                case 'A': return {Key::Up, {}};
                case 'B': return {Key::Down, {}};
                case 'C': return {has_shift ? Key::ShiftRight : Key::Right, {}};
                case 'D': return {has_shift ? Key::ShiftLeft : Key::Left, {}};
                case 'c': return {Key::ShiftRight, {}}; // rxvt Shift+Right
                case 'd': return {Key::ShiftLeft, {}};  // rxvt Shift+Left
                case 'H': return {Key::Home, {}};
                case 'F': return {Key::End, {}};
                case '~': {
                    if (params.empty()) return {Key::None, {}};
                    // xterm modifyOtherKeys: ESC [ 27 ; mod ; keycode ~
                    if (params[0] == 27 && params.size() >= 3) {
                        int mod = params[1] > 0 ? (params[1] - 1) : 0;
                        int cp = params[2];
                        if ((mod & 4) != 0) {
                            Key mapped = map_ctrl_letter(cp);
                            if (mapped != Key::None) {
                                return {mapped, {}};
                            }
                        }
                        if (cp == 13) return {Key::Enter, {}};
                        if (cp == 27) return {Key::Escape, {}};
                        return {Key::None, {}};
                    }
                    switch (params[0]) {
                        case 1: case 7: return {Key::Home, {}};
                        case 4: case 8: return {Key::End, {}};
                        case 5: return {Key::PageUp, {}};
                        case 6: return {Key::PageDown, {}};
                        default: return {Key::None, {}};
                    }
                }
                default:
                    return {Key::None, {}};
            }
        }

        // Unknown ESC + char -> treat as Escape + leave second byte for next parse
        consumed = 1;
        return {Key::Escape, {}};
    }

    // Standard single-byte control characters (essential for headless Linux TTY / SSH / Terminal.app)
    consumed = 1;
    switch (c0) {
        case '\r':
        case '\n':
            return {Key::Enter, {}};
        case '\t':
            return {Key::Tab, {}};
        case 0x7F:
        case 0x08:
            return {Key::Backspace, {}};
        case 0x03: // Ctrl+C / Ctrl+Shift+C in classic terminal (ISIG disabled)
            return {Key::CtrlShiftC, {}};
        case 0x02: // Ctrl+B / Ctrl+Shift+B in classic terminal
            return {Key::CtrlShiftB, {}};
        case 0x06: // Ctrl+F / Ctrl+Shift+F in classic terminal
            return {Key::CtrlShiftF, {}};
        case 0x11: // Ctrl+Q
            return {Key::CtrlQ, {}};
        case 0x1F: // Ctrl+- / Ctrl+_ in classic terminals
            return {Key::ZoomOut, {}};
        default:
            break;
    }

    // Printable ASCII or UTF-8 character
    if (c0 >= 0x20) {
        size_t need = utf8_expected_len(c0);
        if (buf.size() < need) {
            if (!eof_timeout) {
                consumed = 0;
                return {};
            }
            need = buf.size();
        }
        consumed = need;
        return {Key::Char, std::string(buf.substr(0, need))};
    }

    return {Key::None, {}};
}

KeyEvent InputReader::next_event(int timeout_ms) {
    if (term_.consume_resize()) {
        return {Key::Resize, {}};
    }

    // Try parsing already buffered bytes first
    if (!pending_.empty()) {
        size_t consumed = 0;
        KeyEvent ev = parse_input_sequence(pending_, consumed, false);
        if (consumed > 0) {
            pending_.erase(0, consumed);
            return ev;
        }
    }

    int pr = term_.poll_input(timeout_ms);
    if (term_.consume_resize()) {
        return {Key::Resize, {}};
    }
    if (pr > 0) {
        char buf[64];
        ssize_t n = term_.read_bytes(buf, sizeof(buf));
        if (n > 0) {
            pending_.append(buf, static_cast<size_t>(n));
        }
    }

    if (pending_.empty()) {
        return {Key::None, {}};
    }

    size_t consumed = 0;
    KeyEvent ev = parse_input_sequence(pending_, consumed, false);
    if (consumed == 0) {
        // Short wait (20ms) for remaining bytes of an escape/UTF-8 sequence
        if (term_.poll_input(20) > 0) {
            char buf[64];
            ssize_t n = term_.read_bytes(buf, sizeof(buf));
            if (n > 0) {
                pending_.append(buf, static_cast<size_t>(n));
            }
        }
        ev = parse_input_sequence(pending_, consumed, true);
    }
    if (consumed > 0) {
        pending_.erase(0, consumed);
    }
    return ev;
}

} // namespace bible::tui
