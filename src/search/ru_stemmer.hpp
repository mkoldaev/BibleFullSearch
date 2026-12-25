#pragma once

#include <string>
#include <string_view>

namespace bible::search {

// Russian Snowball (Porter) stemmer.
// Expects a lowercased UTF-8 word (with 'ё' folded to 'е').
std::string stem_russian(std::string_view lower_utf8_word);

} // namespace bible::search
