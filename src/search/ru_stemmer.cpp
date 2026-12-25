#include "search/ru_stemmer.hpp"
#include "text/utf8.hpp"

#include <initializer_list>
#include <string>
#include <string_view>

namespace bible::search {

namespace {

constexpr bool is_ru_vowel(char32_t c) noexcept {
    switch (c) {
        case U'а': case U'е': case U'и': case U'о': case U'у':
        case U'ы': case U'э': case U'ю': case U'я':
            return true;
        default:
            return false;
    }
}

bool ends_with(std::u32string_view s, std::u32string_view suf) noexcept {
    return s.size() >= suf.size() && s.substr(s.size() - suf.size()) == suf;
}

// Try removing the longest matching suffix from region [region_start, s.size()).
bool remove_suffix(std::u32string& s, size_t region_start,
                   std::initializer_list<std::u32string_view> suffixes) {
    size_t best_len = 0;
    std::u32string_view region(s.data() + region_start, s.size() - region_start);
    for (auto suf : suffixes) {
        if (suf.size() > best_len && ends_with(region, suf)) {
            best_len = suf.size();
        }
    }
    if (best_len > 0) {
        s.resize(s.size() - best_len);
        return true;
    }
    return false;
}

// Try removing longest suffix preceded by 'а' or 'я' (group 1) or any char (group 2).
bool remove_suffix_a_ya(std::u32string& s, size_t region_start,
                        std::initializer_list<std::u32string_view> group1,
                        std::initializer_list<std::u32string_view> group2) {
    size_t best_len = 0;
    std::u32string_view region(s.data() + region_start, s.size() - region_start);
    for (auto suf : group1) {
        if (suf.size() > best_len && region.size() > suf.size() && ends_with(region, suf)) {
            char32_t before = region[region.size() - suf.size() - 1];
            if (before == U'а' || before == U'я') {
                best_len = suf.size();
            }
        }
    }
    for (auto suf : group2) {
        if (suf.size() > best_len && ends_with(region, suf)) {
            best_len = suf.size();
        }
    }
    if (best_len > 0) {
        s.resize(s.size() - best_len);
        return true;
    }
    return false;
}

} // namespace

std::string stem_russian(std::string_view lower_utf8_word) {
    std::u32string w;
    w.reserve(lower_utf8_word.size());
    size_t pos = 0;
    bool has_cyrillic = false;
    while (pos < lower_utf8_word.size()) {
        char32_t cp = utf8::decode_next(lower_utf8_word, pos);
        if (cp >= 0x0430 && cp <= 0x044F) {
            has_cyrillic = true;
        }
        w.push_back(cp);
    }

    if (!has_cyrillic || w.size() <= 3) {
        return std::string(lower_utf8_word);
    }

    // Find RV (region after first vowel)
    size_t rv = w.size();
    for (size_t i = 0; i < w.size(); ++i) {
        if (is_ru_vowel(w[i])) {
            rv = i + 1;
            break;
        }
    }
    if (rv >= w.size()) {
        return std::string(lower_utf8_word);
    }

    // Find R1 and R2
    size_t r1 = w.size();
    for (size_t i = rv; i < w.size(); ++i) {
        if (!is_ru_vowel(w[i])) {
            r1 = i + 1;
            break;
        }
    }
    size_t r2 = w.size();
    for (size_t i = r1; i < w.size(); ++i) {
        if (is_ru_vowel(w[i])) {
            for (size_t j = i + 1; j < w.size(); ++j) {
                if (!is_ru_vowel(w[j])) {
                    r2 = j + 1;
                    break;
                }
            }
            break;
        }
    }

    // Step 1
    bool step1_done = remove_suffix_a_ya(
        w, rv,
        {U"вшись", U"вши", U"в"},
        {U"ившись", U"ывшись", U"ивши", U"ывши", U"ив", U"ыв"}
    );

    if (!step1_done) {
        remove_suffix(w, rv, {U"ся", U"сь"});

        bool adj_removed = remove_suffix(
            w, rv,
            {U"ее", U"ие", U"ые", U"ое", U"ими", U"ыми", U"ей", U"ий", U"ый", U"ой",
             U"ем", U"им", U"ым", U"ом", U"его", U"ого", U"ему", U"ому", U"их", U"ых",
             U"ую", U"юю", U"ая", U"яя", U"ою", U"ею"}
        );
        if (adj_removed) {
            remove_suffix_a_ya(
                w, rv,
                {U"ем", U"нн", U"вш", U"ющ", U"щ"},
                {U"ивш", U"ывш", U"ующ"}
            );
        } else {
            bool verb_removed = remove_suffix_a_ya(
                w, rv,
                {U"ла", U"на", U"ете", U"йте", U"ли", U"й", U"л", U"ем", U"н", U"ло",
                 U"но", U"ет", U"ют", U"ны", U"ть", U"ешь", U"нно"},
                {U"ила", U"ыла", U"ена", U"ейте", U"уйте", U"ите", U"или", U"ыли",
                 U"ей", U"уй", U"ил", U"ыл", U"им", U"ым", U"ен", U"ило", U"ыло",
                 U"ено", U"ят", U"ует", U"уют", U"ит", U"ыт", U"ены", U"ить", U"ыть",
                 U"ишь", U"ую", U"ю"}
            );
            if (!verb_removed) {
                remove_suffix(
                    w, rv,
                    {U"а", U"ев", U"ов", U"ие", U"ье", U"е", U"иями", U"ями", U"ами",
                     U"еи", U"ии", U"и", U"ией", U"ей", U"ой", U"ий", U"й", U"иям",
                     U"ям", U"ием", U"ем", U"ам", U"ом", U"о", U"у", U"ах", U"иях",
                     U"ях", U"ы", U"ь", U"ию", U"ью", U"ю", U"ия", U"ья", U"я"}
                );
            }
        }
    }

    // Step 2: remove trailing 'и' in RV
    if (w.size() > rv && w.back() == U'и') {
        w.pop_back();
    }

    // Step 3: derivational in R2
    if (r2 < w.size()) {
        remove_suffix(w, r2, {U"ость", U"ост"});
    }

    // Step 4: undouble 'нн', superlative, soft sign
    if (w.size() > rv && w.back() == U'ь') {
        w.pop_back();
    } else {
        remove_suffix(w, rv, {U"ейше", U"ейш"});
        if (w.size() >= rv + 2 && w[w.size() - 1] == U'н' && w[w.size() - 2] == U'н') {
            w.pop_back();
        }
    }

    std::string out;
    out.reserve(w.size() * 2);
    for (char32_t cp : w) {
        utf8::append_codepoint(out, cp);
    }
    return out;
}

} // namespace bible::search
