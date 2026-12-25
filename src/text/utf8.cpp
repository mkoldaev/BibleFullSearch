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

bool is_cjk_ideograph(char32_t cp) noexcept {
    return (cp >= 0x3040 && cp <= 0x30FF) || // Hiragana & Katakana
           (cp >= 0x3400 && cp <= 0x4DBF) || // CJK Unified Extension A
           (cp >= 0x4E00 && cp <= 0x9FFF) || // CJK Unified Ideographs
           (cp >= 0xF900 && cp <= 0xFAFF);   // CJK Compatibility Ideographs
}

int codepoint_width(char32_t cp) noexcept {
    if (cp == 0 || cp < 0x20 || (cp >= 0x7F && cp < 0xA0)) {
        return 0;
    }
    // Combining marks and zero-width formatters across Latin, Cyrillic, Hebrew, Arabic, Indic, Thai
    if ((cp >= 0x0300 && cp <= 0x036F) || // Combining Diacritical Marks
        (cp >= 0x0483 && cp <= 0x0489) || // Cyrillic combining
        (cp >= 0x0591 && cp <= 0x05BD) || cp == 0x05BF || cp == 0x05C1 || cp == 0x05C2 ||
        cp == 0x05C4 || cp == 0x05C5 || cp == 0x05C7 || // Hebrew niqqud/cantillation
        (cp >= 0x0610 && cp <= 0x061A) || (cp >= 0x064B && cp <= 0x065F) || cp == 0x0670 ||
        (cp >= 0x06D6 && cp <= 0x06ED) || // Arabic/Persian/Urdu harakat
        (cp >= 0x0901 && cp <= 0x0902) || cp == 0x093C || (cp >= 0x0941 && cp <= 0x0948) ||
        cp == 0x094D || (cp >= 0x0951 && cp <= 0x0954) || (cp >= 0x0962 && cp <= 0x0963) || // Devanagari
        cp == 0x0981 || cp == 0x09BC || (cp >= 0x09C1 && cp <= 0x09C4) || cp == 0x09CD ||   // Bengali
        cp == 0x0B82 || cp == 0x0BC0 || cp == 0x0BCD ||                                      // Tamil
        cp == 0x0E31 || (cp >= 0x0E34 && cp <= 0x0E3A) || (cp >= 0x0E47 && cp <= 0x0E4E) || // Thai
        (cp >= 0x200B && cp <= 0x200F) || (cp >= 0x202A && cp <= 0x202E) ||
        (cp >= 0x2066 && cp <= 0x2069) || (cp >= 0xFE00 && cp <= 0xFE0F) ||
        cp == 0xFEFF) {
        return 0;
    }
    // Common East Asian Wide / Fullwidth / Emoji blocks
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
        char32_t cp = decode_next(s, pos);
        size_t w = static_cast<size_t>(codepoint_width(cp));
        if (width + w > limit) {
            break;
        }
        width += w;
        last_ok = pos;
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
    // ASCII A..Z
    if (cp >= 'A' && cp <= 'Z') {
        return cp + 0x20;
    }
    // Latin-1 Supplement (À..Ö, Ø..Þ)
    if ((cp >= 0x00C0 && cp <= 0x00D6) || (cp >= 0x00D8 && cp <= 0x00DE)) {
        return cp + 0x20;
    }
    // Latin Extended-A
    if (cp == 0x0130) return 'i'; // Turkish İ
    if (cp == 0x0178) return 0x00FF; // Ÿ -> ÿ
    if (cp >= 0x0100 && cp <= 0x017E) {
        if ((cp <= 0x0137 && (cp & 1) == 0) ||
            (cp >= 0x0139 && cp <= 0x0148 && (cp & 1) == 1) ||
            (cp >= 0x014A && cp <= 0x0177 && (cp & 1) == 0) ||
            (cp >= 0x0179 && cp <= 0x017E && (cp & 1) == 1)) {
            return cp + 1;
        }
    }
    // Latin Extended-B common (Romanian Ș/Ț, etc.)
    if (cp == 0x0218 || cp == 0x021A) {
        return cp + 1;
    }
    // Greek
    if (cp >= 0x0391 && cp <= 0x03AB && cp != 0x03A2) {
        return cp + 0x20;
    }
    if (cp == 0x0386) return 0x03AC;
    if (cp >= 0x0388 && cp <= 0x038A) return cp + 0x25;
    if (cp == 0x038C) return 0x03CC;
    if (cp >= 0x038E && cp <= 0x038F) return cp + 0x3F;
    if (cp == 0x03C2) return 0x03C3; // Final sigma ς -> σ
    // Cyrillic Ё/ё
    if (cp == 0x0401 || cp == 0x0451) {
        return fold_yo ? 0x0435 : 0x0451;
    }
    // Cyrillic extended uppercase Ѐ..Џ (includes Ukrainian Є/І/Ї, Serbian Ђ/Ј/Љ/Њ/Ћ/Џ, Belarusian Ў)
    if (cp >= 0x0400 && cp <= 0x040F) {
        return cp + 0x50;
    }
    // Cyrillic А..Я
    if (cp >= 0x0410 && cp <= 0x042F) {
        return cp + 0x20;
    }
    // Cyrillic Extended (Kazakh Ә, Ғ, Қ, Ң, Ө, Ұ, Ү, Һ, Ukrainian Ґ, etc.)
    if (cp >= 0x0460 && cp <= 0x052E && (cp & 1) == 0) {
        return cp + 1;
    }
    // Armenian Ա..Ֆ
    if (cp >= 0x0531 && cp <= 0x0556) {
        return cp + 0x30;
    }
    // Latin Extended Additional (Vietnamese)
    if (cp >= 0x1E00 && cp <= 0x1EFE && (cp & 1) == 0) {
        return cp + 1;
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
    if (cp < 0x80) {
        return (cp >= 'a' && cp <= 'z') ||
               (cp >= 'A' && cp <= 'Z') ||
               (cp >= '0' && cp <= '9');
    }
    if (cp == 0xFFFD || is_space(cp)) {
        return false;
    }
    // Exclude common Unicode punctuation & symbol blocks while keeping all world scripts & combining marks
    if ((cp >= 0x0080 && cp <= 0x00BF) || // Latin-1 controls & punctuation
        cp == 0x00D7 || cp == 0x00F7 ||
        (cp >= 0x2000 && cp <= 0x206F) || // General Punctuation (quotes, dashes, ellipsis)
        (cp >= 0x2190 && cp <= 0x27BF) || // Arrows, math, box drawing, dingbats
        (cp >= 0x3000 && cp <= 0x303F) || // CJK Symbols and Punctuation (。、「」)
        (cp >= 0xFE30 && cp <= 0xFE6F) || // CJK Compatibility Forms & Small Form Variants
        (cp >= 0xFF00 && cp <= 0xFF0F) || // Fullwidth punctuation
        (cp >= 0xFF1A && cp <= 0xFF20) ||
        (cp >= 0xFF3B && cp <= 0xFF40) ||
        (cp >= 0xFF5B && cp <= 0xFF65) ||
        cp == 0x060C || cp == 0x061B || cp == 0x061F || // Arabic comma/semicolon/question
        (cp >= 0x055A && cp <= 0x055F) || cp == 0x0589 || cp == 0x058A || // Armenian punctuation
        cp == 0x05BE || cp == 0x05C0 || cp == 0x05C3 || cp == 0x05C6 || cp == 0x05F3 || cp == 0x05F4 || // Hebrew punctuation
        (cp >= 0x1360 && cp <= 0x1368) || // Ethiopic punctuation
        cp == 0x0964 || cp == 0x0965) {   // Devanagari danda
        return false;
    }
    return true;
}

bool is_space(char32_t cp) noexcept {
    return cp == ' ' || cp == '\t' || cp == '\r' || cp == '\n' ||
           cp == 0x00A0 || cp == 0x3000 || (cp >= 0x2000 && cp <= 0x200A);
}

} // namespace bible::utf8
