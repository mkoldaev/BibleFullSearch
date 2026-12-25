#!/usr/bin/env python3
"""
Автоматическое создание/обновление языковой ветки `lang/<code>` от `main`,
генерация встроенного C++ датасета и подробного родного README.md,
сборка + полный прогон unit- и PTY-тестов, коммит и (опционально) тег + push.
"""

import argparse
import os
import subprocess
import sys

AUTHOR = "Maksim Koldaev <58213161+mkoldaev@users.noreply.github.com>"


def run(cmd, cwd=None, check=True):
    print("+", " ".join(cmd), flush=True)
    return subprocess.run(cmd, cwd=cwd, check=check)


def main():
    parser = argparse.ArgumentParser(description="Build & publish language branch(es) for BibleFullSearch")
    parser.add_argument("--langs", nargs="+", required=True, help="Language codes, e.g. en de ara zh")
    parser.add_argument("--bible50-dir", default="/home/max/work/bible/bible50cpp_all/lang")
    parser.add_argument("--version", default="v1.0.0", help="Release suffix for tag lang-<code>-<version>")
    parser.add_argument("--push", action="store_true", help="Push branch and release tag to origin")
    parser.add_argument("--tag", action="store_true", help="Create annotated release tag lang-<code>-<version>")
    parser.add_argument("--skip-pty", action="store_true", help="Run only ./build/test_core (skip python PTY)")
    args = parser.parse_args()

    repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    orig_branch = subprocess.check_output(["git", "rev-parse", "--abbrev-ref", "HEAD"], cwd=repo, text=True).strip()

    try:
        for code in args.langs:
            branch = f"lang/{code}"
            tag_name = f"lang-{code}-{args.version}"
            i18n_path = os.path.join(repo, "i18n", "langs", f"{code}.json")
            src_dir = os.path.join(args.bible50_dir, code)
            if not os.path.isfile(i18n_path):
                raise FileNotFoundError(f"Missing i18n file: {i18n_path}")
            if not os.path.isdir(src_dir):
                raise FileNotFoundError(f"Missing bible50cpp source dir: {src_dir}")

            # Reset/create branch cleanly from main so every language branch shares latest core
            run(["git", "checkout", "-B", branch, "main"], cwd=repo)

            run([
                sys.executable, "tools/generate_bible_data.py",
                "--source", src_dir,
                "--i18n", i18n_path,
                "--output", "src/data/bible_lang_data.cpp",
            ], cwd=repo)
            run([
                sys.executable, "tools/generate_readme.py",
                "--source", src_dir,
                "--i18n", i18n_path,
                "--output", "README.md",
            ], cwd=repo)

            # Build and test native binary for this language
            nproc = str(os.cpu_count() or 4)
            run(["make", f"-j{nproc}", "build/bible_search", "build/test_core"], cwd=repo)
            run(["./build/test_core"], cwd=repo)
            if not args.skip_pty:
                pty_env = os.environ.copy()
                pty_env["BIBLE_SEARCH_SKIP_LIVE_BRIDGE"] = "1"
                pty_env["BIBLE_SEARCH_SKIP_XTERM"] = "1"
                print("+ python3 tests/test_pty.py ./build/bible_search", flush=True)
                subprocess.run([sys.executable, "tests/test_pty.py", "./build/bible_search"], cwd=repo, env=pty_env, check=True)

            run(["git", "add", "src/data/bible_lang_data.cpp", "README.md"], cwd=repo)
            diff_rc = subprocess.run(["git", "diff", "--cached", "--quiet"], cwd=repo).returncode
            if diff_rc != 0:
                run([
                    "git", "commit",
                    f"--author={AUTHOR}",
                    "-m", f"feat(lang/{code}): embed {code} Bible dataset, native TUI and localized README",
                ], cwd=repo)

            if args.tag:
                run(["git", "tag", "-f", "-a", tag_name, "-m", f"Release {tag_name} (Linux x86_64 & macOS arm64)"], cwd=repo)

            if args.push:
                run(["git", "push", "--force-with-lease", "-u", "origin", branch], cwd=repo)
                if args.tag:
                    run(["git", "push", "origin", tag_name], cwd=repo)
    finally:
        run(["git", "checkout", "--", "README.md", "src/data/bible_lang_data.cpp"], cwd=repo, check=False)
        run(["git", "checkout", orig_branch], cwd=repo, check=False)
        nproc = str(os.cpu_count() or 4)
        run(["make", f"-j{nproc}", "build/bible_search"], cwd=repo, check=False)

    print("Done building language branches:", ", ".join(args.langs))


if __name__ == "__main__":
    main()
