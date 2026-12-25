#pragma once

#include <cstdint>
#include <string_view>

namespace bible {

struct VerseMeta {
    uint16_t book_index;   // 0-based (0..65)
    uint16_t chapter_num;  // 1-based (1..chapter_count)
    uint16_t verse_num;    // 1-based verse number
    uint16_t text_length;  // UTF-8 byte length
    const char* text;      // UTF-8 null-terminated verse text (without leading verse number)
};

struct ChapterMeta {
    uint16_t book_index;   // 0-based
    uint16_t chapter_num;  // 1-based
    uint32_t first_verse;  // index into verses[]
    uint16_t verse_count;
};

struct BookMeta {
    uint16_t number;        // 1-based (1..66)
    const char* name;       // Full localized book name (UTF-8)
    const char* short_name; // Short localized name (UTF-8)
    uint16_t first_chapter; // index into chapters[]
    uint16_t chapter_count;
};

struct BibleDataset {
    const BookMeta* books;
    uint32_t book_count;
    const ChapterMeta* chapters;
    uint32_t chapter_count;
    const VerseMeta* verses;
    uint32_t verse_count;
    const char* lang_code;
    const char* lang_name;
    bool use_ru_stemmer;
    bool is_cjk;
    bool is_rtl;

    const BookMeta& book(uint16_t book_num_1based) const noexcept {
        uint32_t idx = (book_num_1based >= 1 && book_num_1based <= book_count)
                           ? static_cast<uint32_t>(book_num_1based - 1)
                           : 0U;
        return books[idx];
    }

    const ChapterMeta& chapter(uint16_t book_num_1based, uint16_t chapter_num_1based) const noexcept {
        const auto& b = book(book_num_1based);
        uint32_t offset = (chapter_num_1based >= 1 && chapter_num_1based <= b.chapter_count)
                              ? static_cast<uint32_t>(chapter_num_1based - 1)
                              : 0U;
        return chapters[b.first_chapter + offset];
    }

    std::string_view verse_text(uint32_t verse_id) const noexcept {
        const auto& v = verses[verse_id];
        return std::string_view(v.text, v.text_length);
    }
};

const BibleDataset& get_bible() noexcept;

inline const BibleDataset& get_ru_bible() noexcept {
    return get_bible();
}

} // namespace bible
