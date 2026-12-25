#!/usr/bin/env python3
"""
Универсальный генератор встроенного C++20 датасета Библии и локализации TUI
для любого из 50 языков репозитория mkoldaev/bible50cpp.
"""

import argparse
import json
import os
import re
import sys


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


def load_from_gen_headers(gen_dir: str, lang_code: str = ""):
    """Читает сгенерированные C++ заголовки Bible1.h .. Bible66.h из bible50cpp."""
    books_chapters = []
    view_re = re.compile(r"static void view(\d+)\(\)\s*\{")
    poem_re = re.compile(r'^\s*\{(\d+),\s*"(.*)"\},\s*$')
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

    def parse_header(path: str):
        chapters = {}
        cur_ch = None
        with open(path, "r", encoding="utf-8") as f:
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
        return chapters

    for b in range(1, 67):
        hpath = os.path.join(gen_dir, f"Bible{b}.h")
        if not os.path.isfile(hpath):
            raise FileNotFoundError(f"Missing generated header: {hpath}")
        chapters = parse_header(hpath)
        ch_nums = sorted(chapters.keys())
        if not ch_nums and lang_code:
            patch_path = os.path.join(repo_root, "tools", "patches", lang_code, "gen", f"Bible{b}.h")
            if os.path.isfile(patch_path):
                chapters = parse_header(patch_path)
                ch_nums = sorted(chapters.keys())
        if not ch_nums:
            print(f"Warning: {hpath} has 0 chapters in source corpus; inserting placeholder chapter", file=sys.stderr)
            books_chapters.append([[(1, "[—]")]])
            continue
        if ch_nums != list(range(1, len(ch_nums) + 1)):
            raise ValueError(f"Invalid chapter sequence in {hpath}: {ch_nums[:5]}..{ch_nums[-5:]}")
        books_chapters.append([chapters[c] for c in ch_nums])
    return books_chapters


def load_from_txt(lang_dir: str, lang_code: str):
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
            path = os.path.join(bdir, f"bible_{lang_code}_{b}_{c}.txt")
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
    parser = argparse.ArgumentParser(description="Generate embedded C++ Bible dataset & UI strings")
    parser.add_argument("--source", required=True, help="Path to bible50cpp/lang/<code> directory")
    parser.add_argument("--i18n", required=True, help="Path to i18n/langs/<code>.json")
    parser.add_argument("--output", required=True, help="Output path for generated .cpp file")
    parser.add_argument("--mode", choices=["gen", "txt"], default="gen")
    args = parser.parse_args()

    with open(args.i18n, "r", encoding="utf-8") as f:
        meta = json.load(f)

    lang_code = meta["code"]
    books_meta = meta["books"]
    if len(books_meta) != 66:
        raise ValueError(f"Expected 66 books in {args.i18n}, got {len(books_meta)}")

    if args.mode == "gen":
        books_data = load_from_gen_headers(os.path.join(args.source, "gen"), lang_code)
    else:
        books_data = load_from_txt(args.source, lang_code)

    assert len(books_data) == 66

    # Validate NT book ordering against Bible45 chapter count (5 = James/synodal, 16 = Romans/west)
    b45_chs = len(books_data[44])
    expected_order = meta.get("order", "west")
    if expected_order == "synodal" and b45_chs != 5:
        raise ValueError(f"{lang_code}: expected synodal order (Bible45=5 ch), got {b45_chs}")
    if expected_order == "west" and b45_chs != 16:
        raise ValueError(f"{lang_code}: expected west order (Bible45=16 ch), got {b45_chs}")

    books_entries = []
    chapters_entries = []
    verses_entries = []

    for b_idx, chapters in enumerate(books_data):
        name, short_name = books_meta[b_idx]
        first_ch = len(chapters_entries)
        books_entries.append((b_idx + 1, name, short_name, first_ch, len(chapters)))
        for c_idx, verses in enumerate(chapters):
            first_v = len(verses_entries)
            chapters_entries.append((b_idx, c_idx + 1, first_v, len(verses)))
            for vnum, vtext in verses:
                byte_len = len(vtext.encode("utf-8"))
                verses_entries.append((b_idx, c_idx + 1, vnum, byte_len, vtext))

    ui = meta["ui"]

    os.makedirs(os.path.dirname(os.path.abspath(args.output)), exist_ok=True)
    with open(args.output, "w", encoding="utf-8") as out:
        out.write(f"// Auto-generated from mkoldaev/bible50cpp (lang/{lang_code}). Do not edit manually.\n")
        out.write('#include "data/bible_data.hpp"\n')
        out.write('#include "i18n/ui_strings.hpp"\n\n')
        out.write("namespace bible {\nnamespace {\n\n")

        out.write("const VerseMeta kVerses[] = {\n")
        for b_idx, ch_num, v_num, blen, text in verses_entries:
            out.write(
                f'    {{{b_idx}U, {ch_num}U, {v_num}U, {blen}U, "{escape_cpp_string(text)}"}},\n'
            )
        out.write("};\n\n")

        out.write("const ChapterMeta kChapters[] = {\n")
        for b_idx, ch_num, first_v, v_cnt in chapters_entries:
            out.write(f"    {{{b_idx}U, {ch_num}U, {first_v}U, {v_cnt}U}},\n")
        out.write("};\n\n")

        out.write("const BookMeta kBooks[] = {\n")
        for num, name, sname, first_ch, ch_cnt in books_entries:
            out.write(
                f'    {{{num}U, "{escape_cpp_string(name)}", "{escape_cpp_string(sname)}", {first_ch}U, {ch_cnt}U}},\n'
            )
        out.write("};\n\n")

        use_ru = "true" if meta.get("use_ru_stemmer", False) else "false"
        is_cjk = "true" if meta.get("is_cjk", False) else "false"
        is_rtl = "true" if meta.get("is_rtl", False) else "false"

        out.write("const BibleDataset kDataset = {\n")
        out.write("    kBooks,\n")
        out.write(f"    {len(books_entries)}U,\n")
        out.write("    kChapters,\n")
        out.write(f"    {len(chapters_entries)}U,\n")
        out.write("    kVerses,\n")
        out.write(f"    {len(verses_entries)}U,\n")
        out.write(f'    "{escape_cpp_string(lang_code)}",\n')
        out.write(f'    "{escape_cpp_string(meta["native_name"])}",\n')
        out.write(f"    {use_ru},\n")
        out.write(f"    {is_cjk},\n")
        out.write(f"    {is_rtl},\n")
        out.write("};\n\n")

        out.write("const UiStrings kUiStrings = {\n")
        str_fields = [
            ("lang_code", lang_code),
            ("lang_native_name", meta["native_name"]),
            ("chapter_hdr_tpl", ui["chapter_hdr_tpl"]),
            ("status_left_tpl", ui["status_left_tpl"]),
            ("verse_word", ui["verse_word"]),
            ("status_hints", ui["status_hints"]),
            ("book_picker_hdr_tpl", ui["book_picker_hdr_tpl"]),
            ("book_row_tpl", ui["book_row_tpl"]),
            ("search_hdr_tpl", ui["search_hdr_tpl"]),
            ("search_partial_tag", ui["search_partial_tag"]),
            ("search_no_results", ui["search_no_results"]),
            ("prompt_chapter_tpl", ui["prompt_chapter_tpl"]),
            ("prompt_book_tpl", ui["prompt_book_tpl"]),
            ("prompt_search", ui["prompt_search"]),
            ("err_enter_num_tpl", ui["err_enter_num_tpl"]),
            ("err_chapter_range_tpl", ui["err_chapter_range_tpl"]),
            ("err_book_range_tpl", ui["err_book_range_tpl"]),
            ("err_book_not_found", ui["err_book_not_found"]),
            ("err_tty_required", ui["err_tty_required"]),
            ("err_unknown_arg", ui["err_unknown_arg"]),
            ("err_use_help", ui["err_use_help"]),
            ("cli_query_tpl", ui["cli_query_tpl"]),
            ("cli_partial_tag", ui["cli_partial_tag"]),
            ("help_text", ui["help_text"]),
            ("sample_search_query", ui["sample_search_query"]),
        ]
        for _fname, val in str_fields:
            out.write(f'    "{escape_cpp_string(val)}",\n')
        out.write(f'    {int(ui["sample_book"])}U,\n')
        out.write(f'    {int(ui["sample_chapter"])}U,\n')
        out.write(f'    {int(ui["sample_verse"])}U,\n')
        out.write(f'    "{escape_cpp_string(ui["sample_phrase_query"])}",\n')
        out.write(f'    {int(ui["sample_phrase_verse"])}U,\n')
        out.write("};\n\n")

        out.write("} // namespace\n\n")
        out.write("const BibleDataset& get_bible() noexcept {\n")
        out.write("    return kDataset;\n")
        out.write("}\n\n")
        out.write("const UiStrings& get_ui_strings() noexcept {\n")
        out.write("    return kUiStrings;\n")
        out.write("}\n\n")
        out.write("} // namespace bible\n")

    print(
        f"Generated {args.output} ({lang_code}): {len(books_entries)} books, "
        f"{len(chapters_entries)} chapters, {len(verses_entries)} verses (order={expected_order})"
    )


if __name__ == "__main__":
    main()
