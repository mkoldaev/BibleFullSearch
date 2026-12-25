#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

namespace bible::utf8 {

// Decode one UTF-8 code point at pos and advance pos. Returns U+FFFD on invalid bytes.
char32_t decode_next(std::string_view s, size_t& pos) noexcept;

// Append one Unicode code point as UTF-8.
void append_codepoint(std::string& out, char32_t cp);

// Locale-independent terminal display width (works reliably on headless Linux with LC_ALL=C).
int codepoint_width(char32_t cp) noexcept;

// Total terminal columns for a UTF-8 string.
size_t display_width(std::string_view s) noexcept;

// Truncate string to fit in max_cols terminal columns (optionally adding "...").
std::string truncate(std::string_view s, size_t max_cols, bool ellipsis = false);

// Remove the last complete UTF-8 character from s (for Backspace in text inputs).
void pop_back_char(std::string& s) noexcept;

// Lowercase Unicode letters (Latin, Latin-Extended, Cyrillic, Greek, Armenian; optionally folding 'ё' -> 'е').
char32_t to_lower(char32_t cp, bool fold_yo = true) noexcept;

// Lowercase entire UTF-8 string (optionally folding 'ё' -> 'е').
std::string to_lower_string(std::string_view s, bool fold_yo = true);

// True if cp is a Unicode word character (letter, digit, or combining mark inside a word).
bool is_word_char(char32_t cp) noexcept;

// True if cp is a CJK ideograph / Kana character (allows line break without spaces).
bool is_cjk_ideograph(char32_t cp) noexcept;

// True if cp is whitespace.
bool is_space(char32_t cp) noexcept;

} // namespace bible::utf8
