#!/usr/bin/env python3
"""
Генератор встроенного C++ датасета Библии из сгенерированных заголовков
(lang/ru/gen/Bible1..66.h) или текстовых файлов (lang/ru/1..66/*.txt)
репозитория mkoldaev/bible50cpp.
"""

import argparse
import os
import re
import sys

# Синодальный порядок 66 книг в bible50cpp/lang/ru (проверен по 1-м стихам всех 66 книг)
RU_BOOKS = [
    ("Бытие", "Быт."),
    ("Исход", "Исх."),
    ("Левит", "Лев."),
    ("Числа", "Чис."),
    ("Второзаконие", "Втор."),
    ("Иисус Навин", "Нав."),
    ("Судьи", "Суд."),
    ("Руфь", "Руф."),
    ("1-я Царств", "1 Цар."),
    ("2-я Царств", "2 Цар."),
    ("3-я Царств", "3 Цар."),
    ("4-я Царств", "4 Цар."),
    ("1-я Паралипоменон", "1 Пар."),
    ("2-я Паралипоменон", "2 Пар."),
    ("Ездра", "Ездр."),
    ("Неемия", "Неем."),
    ("Есфирь", "Есф."),
    ("Иов", "Иов."),
    ("Псалтирь", "Пс."),
    ("Притчи", "Притч."),
    ("Екклесиаст", "Еккл."),
    ("Песнь Песней", "Песн."),
    ("Исаия", "Ис."),
    ("Иеремия", "Иер."),
    ("Плач Иеремии", "Плач."),
    ("Иезекииль", "Иез."),
    ("Даниил", "Дан."),
    ("Осия", "Ос."),
    ("Иоиль", "Иоил."),
    ("Амос", "Ам."),
    ("Авдий", "Авд."),
    ("Иона", "Ион."),
    ("Михей", "Мих."),
    ("Наум", "Наум."),
    ("Аввакум", "Авв."),
    ("Софония", "Соф."),
    ("Аггей", "Агг."),
    ("Захария", "Зах."),
    ("Малахия", "Мал."),
    ("От Матфея", "Мф."),
    ("От Марка", "Мк."),
    ("От Луки", "Лк."),
    ("От Иоанна", "Ин."),
    ("Деяния", "Деян."),
    ("Иакова", "Иак."),
    ("1-е Петра", "1 Пет."),
    ("2-е Петра", "2 Пет."),
    ("1-е Иоанна", "1 Ин."),
    ("2-е Иоанна", "2 Ин."),
    ("3-е Иоанна", "3 Ин."),
    ("Иуды", "Иуд."),
    ("Римлянам", "Рим."),
    ("1-е Коринфянам", "1 Кор."),
    ("2-е Коринфянам", "2 Кор."),
    ("Галатам", "Гал."),
    ("Ефесянам", "Еф."),
    ("Филиппийцам", "Флп."),
    ("Колоссянам", "Кол."),
    ("1-е Фессалоникийцам", "1 Фес."),
    ("2-е Фессалоникийцам", "2 Фес."),
    ("1-е Тимофею", "1 Тим."),
    ("2-е Тимофею", "2 Тим."),
    ("Титу", "Тит."),
    ("Филимону", "Флм."),
    ("Евреям", "Евр."),
    ("Откровение", "Откр."),
]


def escape_cpp_string(text: str) -> str:
    return (
        text.replace("\\", "\\\\")
        .replace('"', '\\"')
        .replace("\r", "")
        .replace("\n", "\\n")
        .replace("\t", "\\t")
    )


def parse_verse_line(line: str, fallback_num: int):
    s = line.strip()
    m = re.match(r"^(\d+)\s+(.*)$", s)
    if m:
        return int(m.group(1)), m.group(2).strip()
    return fallback_num, s


def load_from_gen_headers(gen_dir: str):
    """Читает уже сгенерированные C++ заголовки Bible1.h .. Bible66.h из bible50cpp."""
    books_chapters = []
    view_re = re.compile(r"static void view(\d+)\(\)\s*\{")
    poem_re = re.compile(r'^\s*\{(\d+),\s*"(.*)"\},\s*$')

    for b in range(1, 67):
        hpath = os.path.join(gen_dir, f"Bible{b}.h")
        if not os.path.isfile(hpath):
            raise FileNotFoundError(f"Missing generated header: {hpath}")
        chapters = {}
        cur_ch = None
        with open(hpath, "r", encoding="utf-8") as f:
            for raw in f:
                vm = view_re.search(raw)
                if vm:
                    cur_ch = int(vm.group(1))
                    chapters[cur_ch] = []
                    continue
                if cur_ch is not None:
                    pm = poem_re.match(raw)
                    if pm:
                        idx = int(pm.group(1))
                        raw_msg = pm.group(2).replace('\\"', '"').replace("\\\\", "\\")
                        vnum, vtext = parse_verse_line(raw_msg, idx)
                        chapters[cur_ch].append((vnum, vtext))
        ch_nums = sorted(chapters.keys())
        if not ch_nums or ch_nums != list(range(1, len(ch_nums) + 1)):
            raise ValueError(f"Invalid chapter sequence in {hpath}")
        books_chapters.append([chapters[c] for c in ch_nums])
    return books_chapters


def load_from_txt(lang_dir: str):
    books_chapters = []
    for b in range(1, 67):
        bdir = os.path.join(lang_dir, str(b))
        chs = sorted(
            int(fn.rsplit("_", 1)[-1].split(".")[0])
            for fn in os.listdir(bdir)
            if fn.endswith(".txt")
        )
        if not chs or chs != list(range(1, len(chs) + 1)):
            raise ValueError(f"Invalid chapter files in {bdir}")
        cur_book = []
        for c in chs:
            path = os.path.join(bdir, f"bible_ru_{b}_{c}.txt")
            verses = []
            with open(path, "r", encoding="utf-8") as f:
                for idx, raw in enumerate(f, 1):
                    if not raw.strip():
                        continue
                    verses.append(parse_verse_line(raw, idx))
            cur_book.append(verses)
        books_chapters.append(cur_book)
    return books_chapters


def main():
    parser = argparse.ArgumentParser(description="Generate embedded C++ Russian Bible dataset")
    parser.add_argument(
        "--source",
        required=True,
        help="Path to bible50cpp/lang/ru directory",
    )
    parser.add_argument(
        "--output",
        required=True,
        help="Output path for generated .cpp file",
    )
    parser.add_argument(
        "--mode",
        choices=["gen", "txt"],
        default="gen",
        help="Read from bible50cpp/lang/ru/gen/Bible*.h (default) or raw .txt files",
    )
    args = parser.parse_args()

    if args.mode == "gen":
        gen_dir = os.path.join(args.source, "gen")
        books_data = load_from_gen_headers(gen_dir)
    else:
        books_data = load_from_txt(args.source)

    assert len(books_data) == len(RU_BOOKS) == 66

    books_entries = []
    chapters_entries = []
    verses_entries = []

    for b_idx, chapters in enumerate(books_data):
        name, short_name = RU_BOOKS[b_idx]
        first_ch = len(chapters_entries)
        books_entries.append((b_idx + 1, name, short_name, first_ch, len(chapters)))
        for c_idx, verses in enumerate(chapters):
            first_v = len(verses_entries)
            chapters_entries.append((b_idx, c_idx + 1, first_v, len(verses)))
            for vnum, vtext in verses:
                byte_len = len(vtext.encode("utf-8"))
                verses_entries.append((b_idx, c_idx + 1, vnum, byte_len, vtext))

    os.makedirs(os.path.dirname(os.path.abspath(args.output)), exist_ok=True)
    with open(args.output, "w", encoding="utf-8") as out:
        out.write("// Auto-generated from mkoldaev/bible50cpp (lang/ru). Do not edit manually.\n")
        out.write('#include "data/bible_data.hpp"\n\n')
        out.write("namespace bible {\nnamespace {\n\n")

        out.write("const VerseMeta kRuVerses[] = {\n")
        for b_idx, ch_num, v_num, blen, text in verses_entries:
            out.write(
                f'    {{{b_idx}U, {ch_num}U, {v_num}U, {blen}U, "{escape_cpp_string(text)}"}},\n'
            )
        out.write("};\n\n")

        out.write("const ChapterMeta kRuChapters[] = {\n")
        for b_idx, ch_num, first_v, v_cnt in chapters_entries:
            out.write(f"    {{{b_idx}U, {ch_num}U, {first_v}U, {v_cnt}U}},\n")
        out.write("};\n\n")

        out.write("const BookMeta kRuBooks[] = {\n")
        for num, name, sname, first_ch, ch_cnt in books_entries:
            out.write(
                f'    {{{num}U, "{escape_cpp_string(name)}", "{escape_cpp_string(sname)}", {first_ch}U, {ch_cnt}U}},\n'
            )
        out.write("};\n\n")

        out.write("const BibleDataset kRuDataset = {\n")
        out.write("    kRuBooks,\n")
        out.write(f"    {len(books_entries)}U,\n")
        out.write("    kRuChapters,\n")
        out.write(f"    {len(chapters_entries)}U,\n")
        out.write("    kRuVerses,\n")
        out.write(f"    {len(verses_entries)}U,\n")
        out.write("};\n\n")
        out.write("} // namespace\n\n")
        out.write("const BibleDataset& get_ru_bible() noexcept {\n")
        out.write("    return kRuDataset;\n")
        out.write("}\n\n")
        out.write("} // namespace bible\n")

    print(
        f"Generated {args.output}: {len(books_entries)} books, "
        f"{len(chapters_entries)} chapters, {len(verses_entries)} verses (mode={args.mode})"
    )


if __name__ == "__main__":
    main()
