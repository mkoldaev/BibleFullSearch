# BibleFullSearch — English (King James Version)

A standalone interactive **C++20** terminal Bible reader with instant full-text search (**English — King James Version**).

The entire Bible text (**66 books, 1191 chapters, 31 094 verses**) is generated from [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/en`) and **embedded directly into a single binary** — no external text files or runtime libraries (`ncurses`, `sqlite`, `icu`) are required. Works natively on **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) and **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Features

- **Embedded Complete Bible**: 66 books in standard canonical order with instant `O(1)` access to any chapter and verse.
- **Unicode Word Wrapping**: locale-independent UTF-8 width calculation (`LC_ALL=C` safe), hanging verse number indents, and live reflow on window resize (`SIGWINCH`).
- **Persistent Bottom Status Bar**: always displays the current book number and name, chapter, top visible verse, and zoom indicator.
- **Automatic Reading Position Persistence**: opens Genesis 1 on first launch; saves book, chapter, verse offset, and font zoom atomically to `~/.config/biblefullsearch/state_en.conf` on exit.
- **Fast Full-Text Search (BM25)**: asynchronous background indexing (~3 ms startup), case-insensitive search, exact quoted phrases (`"let there be light"`), prefix wildcards (`everlast*`), and highlighted matches in both the results list and chapter view.

## Keyboard Shortcuts

| Shortcut | Action | Fallback Key (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Next / previous chapter (crosses book boundaries) | — |
| `Left Shift + →` / `←` | Next / previous book | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Scroll chapter text | `j` / `k`, `Space`, mouse wheel |
| `Ctrl + Shift + C` | Jump to chapter number in current book | `c` |
| `Ctrl + Shift + B` | Jump to book by number (`1..66`) or live name filter | `b` |
| `Ctrl + Shift + F` | Open full-text search across the entire Bible | `f` or `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Increase / decrease / reset font size | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (in search results) | Jump to selected verse with highlights | — |
| `n` / `N` | Next / previous search match | `r` (return to results) |
| `Esc` | Close input prompt / clear highlights | — |
| `q` / `Ctrl + Q` | Quit and save reading position | — |

> **Font Scaling & Terminal Support**:
> - **Local macOS (`Terminal.app`)**: smooth native point-size scaling (`8..48 pt`, step `2 pt`) preserving window bounds.
> - **Over SSH to Linux in `Ghostty`**: smooth native font zoom via `Cmd++` / `Cmd+-` / `Cmd+0` with instant `SIGWINCH` word-wrap reflow.
> - **Over SSH to Linux in `Kitty 0.40+`**: 6 smooth steps (`1.25x` .. `3x`) via auto-probed `OSC 66` without any bridge.
> - **Local Ubuntu Desktop**: native `pt` scaling in `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus), and `XTerm` (`OSC 50`).
> - **Plain TTY / SSH**: hardware VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Install Prebuilt Release (No Compilation)

Separate native binaries for **Ubuntu / Linux (x86_64)** and **macOS (Apple Silicon arm64)** are published under [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-en-v1.0.0/bible_search-en-linux-x86_64 -o bible_search-en
chmod +x bible_search-en
./bible_search-en
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-en-v1.0.0/bible_search-en-macos-arm64 -o bible_search-en
chmod +x bible_search-en
xattr -d com.apple.quarantine bible_search-en 2>/dev/null || true
./bible_search-en
```

## Build from Source (Linux & macOS)

Only a **C++20** compiler (`g++` or `clang++`) and `make` or `cmake` (3.16+) are required.

Using `make`:
```bash
git clone -b lang/en https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Or using `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Non-Interactive CLI Search

```bash
./build/bible_search --search "god loved world"
./build/bible_search --search '"let there be light"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Running Tests

```bash
make test
```

## Other Language Branches (50 Languages)

This `lang/en` branch provides the native English build and UI. The default branch `main` is Russian (`ru`), and other languages from `bible50cpp` live in dedicated `lang/<code>` branches with localized TUI, localized `README.md`, and separate `lang-<code>-v*` releases for Linux and macOS.
