#include "data/bible_data.hpp"
#include <iostream>

int main() {
    const auto& ds = bible::get_ru_bible();
    const auto& b1 = ds.book(1);
    const auto& ch1 = ds.chapter(1, 1);
    std::cout << b1.name << " 1:1 — " << ds.verse_text(ch1.first_verse) << "\n";
    std::cout << "Всего книг: " << ds.book_count << ", глав: " << ds.chapter_count
              << ", стихов: " << ds.verse_count << "\n";
    return 0;
}
