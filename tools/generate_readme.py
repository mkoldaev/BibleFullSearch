#!/usr/bin/env python3
"""
Генератор подробного README.md на родном языке ветки из i18n/langs/<code>.json
и фактической статистики корпуса bible50cpp/lang/<code>.
"""

import argparse
import json
import os
import re


def count_corpus_stats(source_dir: str, lang_code: str = ""):
    gen_dir = os.path.join(source_dir, "gen")
    repo_root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    view_re = re.compile(r"static void view(\d+)\(\)\s*\{")
    poem_re = re.compile(r'^\s*\{(\d+),\s*"(.*)"\},\s*$')
    chapters = 0
    verses = 0
    for b in range(1, 67):
        patch_path = os.path.join(repo_root, "tools", "patches", lang_code, "gen", f"Bible{b}.h") if lang_code else ""
        hpath = patch_path if (patch_path and os.path.isfile(patch_path)) else os.path.join(gen_dir, f"Bible{b}.h")
        text = open(hpath, encoding="utf-8").read()
        chapters += sum(1 for _ in view_re.finditer(text))
        verses += sum(1 for line in text.splitlines() if poem_re.match(line))
    return 66, chapters, verses


def main():
    parser = argparse.ArgumentParser(description="Generate localized README.md")
    parser.add_argument("--i18n", required=True)
    parser.add_argument("--source", required=True)
    parser.add_argument("--output", required=True)
    args = parser.parse_args()

    meta = json.load(open(args.i18n, encoding="utf-8"))
    code = meta["code"]
    rm = meta["readme"]
    ui = meta["ui"]
    books, chapters, verses = count_corpus_stats(args.source, code)

    def fmt(s: str) -> str:
        return s.format(books=books, chapters=chapters, verses=f"{verses:,}".replace(",", " "))

    if code == "ru":
        dl_linux = "https://github.com/mkoldaev/BibleFullSearch/releases/latest/download/bible_search-linux-x86_64"
        dl_macos = "https://github.com/mkoldaev/BibleFullSearch/releases/latest/download/bible_search-macos-arm64"
        bin_linux = "bible_search"
        bin_macos = "bible_search"
    else:
        tag = meta["release_tag"]
        dl_linux = f"https://github.com/mkoldaev/BibleFullSearch/releases/download/{tag}/bible_search-{code}-linux-x86_64"
        dl_macos = f"https://github.com/mkoldaev/BibleFullSearch/releases/download/{tag}/bible_search-{code}-macos-arm64"
        bin_linux = f"bible_search-{code}"
        bin_macos = f"bible_search-{code}"

    lines = [
        f"# {rm['title']}",
        "",
        fmt(rm["intro"]),
        "",
        fmt(rm["embedded_desc"]),
        "",
        f"## {rm['sec_features']}",
        "",
    ]
    for feat in rm["features"]:
        lines.append(f"- {fmt(feat)}")

    lines += [
        "",
        f"## {rm['sec_hotkeys']}",
        "",
        f"| {rm['tbl_key']} | {rm['tbl_action']} | {rm['tbl_alt']} |",
        "|---|---|---|",
    ]
    for k, act, alt in rm["hotkeys"]:
        lines.append(f"| {k} | {act} | {alt} |")

    lines.append("")
    for zline in rm["zoom_note"].splitlines():
        lines.append(f"> {zline}")

    lines += [
        "",
        f"## {rm['sec_install']}",
        "",
        rm["install_intro"],
        "",
        f"### {rm['linux_heading']}",
        "```bash",
        f"curl -fL {dl_linux} -o {bin_linux}",
        f"chmod +x {bin_linux}",
        f"./{bin_linux}",
        "```",
        "",
        f"### {rm['macos_heading']}",
        "```bash",
        f"curl -fL {dl_macos} -o {bin_macos}",
        f"chmod +x {bin_macos}",
        f"xattr -d com.apple.quarantine {bin_macos} 2>/dev/null || true",
        f"./{bin_macos}",
        "```",
        "",
        f"## {rm['sec_build']}",
        "",
        rm["build_intro"],
        "",
        rm["make_label"],
        "```bash",
        f"git clone -b {meta['branch']} https://github.com/mkoldaev/BibleFullSearch.git",
        "cd BibleFullSearch",
        "make -j",
        "./build/bible_search",
        "```",
        "",
        rm["cmake_label"],
        "```bash",
        "cmake -S . -B build -DCMAKE_BUILD_TYPE=Release",
        "cmake --build build -j",
        "./build/bible_search",
        "```",
        "",
        f"## {rm['sec_cli']}",
        "",
        "```bash",
        f'./build/bible_search --search "{ui["sample_search_query"]}"',
        f"./build/bible_search --search '{ui['sample_phrase_query']}'",
        "./build/bible_search --lang-info",
        "./build/bible_search --help",
        "```",
        "",
        f"## {rm['sec_test']}",
        "",
        "```bash",
        "make test",
        "```",
        "",
        f"## {rm['sec_langs']}",
        "",
        rm["langs_desc"],
        "",
    ]

    # Add compact index of all 50 language branches from i18n/langs/*.json
    langs_dir = os.path.dirname(os.path.abspath(args.i18n))
    all_langs = []
    for fn in sorted(os.listdir(langs_dir)):
        if not fn.endswith(".json"):
            continue
        m = json.load(open(os.path.join(langs_dir, fn), encoding="utf-8"))
        c = m["code"]
        br = m["branch"]
        tag_ref = m["release_tag"]
        native = m["native_name"]
        all_langs.append(
            f"[`{c}` ({native})](https://github.com/mkoldaev/BibleFullSearch/tree/{br})"
            f" ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/{tag_ref}))"
        )
    if all_langs:
        lines.append(" · ".join(all_langs))
        lines.append("")

    with open(args.output, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"Generated {args.output} ({code}: {books} books, {chapters} chapters, {verses} verses)")


if __name__ == "__main__":
    main()
