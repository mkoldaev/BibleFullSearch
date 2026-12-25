#include "text/utf8.hpp"

namespace bible::utf8 {

char32_t decode_next(std::string_view s, size_t& pos) noexcept {
    if (pos >= s.size()) {
        return 0;
    }
    const auto b0 = static_cast<unsigned char>(s[pos]);
    if (b0 < 0x80) {
        ++pos;
        return b0;
    }
    if ((b0 & 0xE0) == 0xC0 && pos + 1 < s.size()) {
        const auto b1 = static_cast<unsigned char>(s[pos + 1]);
        if ((b1 & 0xC0) == 0x80) {
            pos += 2;
            char32_t cp = (static_cast<char32_t>(b0 & 0x1F) << 6) | (b1 & 0x3F);
            return cp >= 0x80 ? cp : 0xFFFD;
        }
    } else if ((b0 & 0xF0) == 0xE0 && pos + 2 < s.size()) {
        const auto b1 = static_cast<unsigned char>(s[pos + 1]);
        const auto b2 = static_cast<unsigned char>(s[pos + 2]);
        if ((b1 & 0xC0) == 0x80 && (b2 & 0xC0) == 0x80) {
            pos += 3;
            char32_t cp = (static_cast<char32_t>(b0 & 0x0F) << 12) |
                          (static_cast<char32_t>(b1 & 0x3F) << 6) |
                          (b2 & 0x3F);
            return cp >= 0x800 ? cp : 0xFFFD;
        }
    } else if ((b0 & 0xF8) == 0xF0 && pos + 3 < s.size()) {
        const auto b1 = static_cast<unsigned char>(s[pos + 1]);
        const auto b2 = static_cast<unsigned char>(s[pos + 2]);
        const auto b3 = static_cast<unsigned char>(s[pos + 3]);
        if ((b1 & 0xC0) == 0x80 && (b2 & 0xC0) == 0x80 && (b3 & 0xC0) == 0x80) {
            pos += 4;
            char32_t cp = (static_cast<char32_t>(b0 & 0x07) << 18) |
                          (static_cast<char32_t>(b1 & 0x3F) << 12) |
                          (static_cast<char32_t>(b2 & 0x3F) << 6) |
                          (b3 & 0x3F);
            return (cp >= 0x10000 && cp <= 0x10FFFF) ? cp : 0xFFFD;
        }
    }
    ++pos;
    return 0xFFFD;
}

void append_codepoint(std::string& out, char32_t cp) {
    if (cp < 0x80) {
        out.push_back(static_cast<char>(cp));
    } else if (cp < 0x800) {
        out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp < 0x10000) {
        out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp <= 0x10FFFF) {
        out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
}

int codepoint_width(char32_t cp) noexcept {
    if (cp == 0 || cp < 0x20 || (cp >= 0x7F && cp < 0xA0)) {
        return 0;
    }
    // Combining diacritical marks and zero-width joiners/formatters
    if ((cp >= 0x0300 && cp <= 0x036F) ||
        (cp >= 0x0483 && cp <= 0x0489) ||
        (cp >= 0x200B && cp <= 0x200F) ||
        cp == 0xFEFF) {
        return 0;
    }
    // Common East Asian Wide / Emoji blocks
    if ((cp >= 0x1100 && cp <= 0x115F) ||
        (cp >= 0x2E80 && cp <= 0xA4CF) ||
        (cp >= 0xAC00 && cp <= 0xD7A3) ||
        (cp >= 0xF900 && cp <= 0xFAFF) ||
        (cp >= 0xFE10 && cp <= 0xFE6F) ||
        (cp >= 0xFF00 && cp <= 0xFF60) ||
        (cp >= 0x1F300 && cp <= 0x1FAFF)) {
        return 2;
    }
    return 1;
}

size_t display_width(std::string_view s) noexcept {
    size_t pos = 0;
    size_t width = 0;
    while (pos < s.size()) {
        char32_t cp = decode_next(s, pos);
        width += static_cast<size_t>(codepoint_width(cp));
    }
    return width;
}

std::string truncate(std::string_view s, size_t max_cols, bool ellipsis) {
    if (max_cols == 0) {
        return {};
    }
    if (display_width(s) <= max_cols) {
        return std::string(s);
    }
    const size_t limit = (ellipsis && max_cols >= 3) ? (max_cols - 3) : max_cols;
    size_t pos = 0;
    size_t width = 0;
    size_t last_ok = 0;
    while (pos < s.size()) {
        size_t before = pos;
        char32_t cp = decode_next(s, pos);
        size_t w = static_cast<size_t>(codepoint_width(cp));
        if (width + w > limit) {
            break;
        }
        width += w;
        last_ok = pos;
        (void)before;
    }
    std::string res(s.substr(0, last_ok));
    if (ellipsis && max_cols >= 3) {
        res += "...";
    }
    return res;
}

void pop_back_char(std::string& s) noexcept {
    while (!s.empty()) {
        unsigned char c = static_cast<unsigned char>(s.back());
        s.pop_back();
        if ((c & 0xC0) != 0x80) {
            break;
        }
    }
}

char32_t to_lower(char32_t cp, bool fold_yo) noexcept {
    if (cp >= 'A' && cp <= 'Z') {
        return cp + ('a' - 'A');
    }
    // Cyrillic А (0x0410) .. Я (0x042F) -> а (0x0430) .. я (0x044F)
    if (cp >= 0x0410 && cp <= 0x042F) {
        return cp + 0x20;
    }
    // Ё (0x0401) / ё (0x0451)
    if (cp == 0x0401 || cp == 0x0451) {
        return fold_yo ? 0x0435 : 0x0451;
    }
    return cp;
}

std::string to_lower_string(std::string_view s, bool fold_yo) {
    std::string out;
    out.reserve(s.size());
    size_t pos = 0;
    while (pos < s.size()) {
        char32_t cp = decode_next(s, pos);
        append_codepoint(out, to_lower(cp, fold_yo));
    }
    return out;
}

bool is_word_char(char32_t cp) noexcept {
    if ((cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z') || (cp >= '0' && cp <= '9')) {
        return true;
    }
    // Russian Cyrillic letters (А-Я, а-я, Ё, ё)
    if ((cp >= 0x0410 && cp <= 0x044F) || cp == 0x0401 || cp == 0x0451) {
        return true;
    }
    return false;
}

bool is_space(char32_t cp) noexcept {
    return cp == ' ' || cp == '\t' || cp == '\r' || cp == '\n' || cp == 0x00A0;
}

} // namespace bible::utf8
