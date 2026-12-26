# BibleFullSearch — Македонски (Свето Писмо)

Самостоен интерактивен **C++20** терминалски читач на Библијата со моментално целосно пребарување (**Македонски — Свето Писмо**).

Целиот текст на Библијата (**66 книги, 1189 глави, 31 373 стихови**) е генериран од [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/mk`) и е **вграден директно во една извршна датотека** — без надворешни текстуални датотеки или библиотеки при извршување (`ncurses`, `sqlite`, `icu`). Работи нативно на **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) и **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Можности

- **Целосно вградена Библија**: 66 книги во канонски редослед со моментален `O(1)` пристап до секоја глава и стих.
- **Unicode преломување на зборови**: пресметка на UTF-8 ширина независна од локалата (`LC_ALL=C`), вовлечени броеви на стихови и моментално пресложување при промена на големината на прозорецот (`SIGWINCH`).
- **Постојана долна статусна лента**: секогаш ги прикажува бројот и името на тековната книга, главата, горниот видлив стих и индикаторот за зум.
- **Автоматско зачувување на позицијата на читање**: при првото стартување ја отвора Битие, глава 1; при излез атомарно ги зачувува книгата, главата, стихот и зумот во `~/.config/biblefullsearch/state_mk.conf`.
- **Брзо целосно пребарување (BM25)**: асинхроно индексирање во заднина (~3 ms до старт), пребарување неосетливо на големи/мали букви, точни фрази во наводници (`"нека биде светлина"`), префиксно пребарување (`веч*`) и истакнување на совпаѓањата и во списокот со резултати и во текстот на главата.

## Кратенки на тастатура

| Кратенка | Дејство | Алтернатива (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Следна / претходна глава (преминува граници на книги) | — |
| `Left Shift + →` / `←` | Следна / претходна книга | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Лизгање низ текстот на главата | `j` / `k`, `Space`, тркалце на глувче |
| `Ctrl + Shift + C` | Премин на број на глава во тековната книга | `c` |
| `Ctrl + Shift + B` | Избор на книга по број (`1..66`) или пребарување по име | `b` |
| `Ctrl + Shift + F` | Отвори целосно пребарување низ целата Библија | `f` или `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Зголеми / намали / врати големина на фонт | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (во резултати од пребарување) | Скокни до избраниот стих со истакнување | — |
| `n` / `N` | Следно / претходно совпаѓање | `r` (назад кон резултатите) |
| `Esc` | Затвори поле за внес / отстрани истакнување | — |
| `q` / `Ctrl + Q` | Излез и зачувување на позицијата | — |

> **Зумирање на фонт и поддршка за терминали**:
> - **Локално на macOS (`Terminal.app`)**: мазно нативно менување во точки (`8..48 pt`, чекор `2 pt`) со зачувување на големината на прозорецот.
> - **Преку SSH кон Linux во `Ghostty`**: мазен нативен зум со `Cmd++` / `Cmd+-` / `Cmd+0` и моментално `SIGWINCH` пресложување.
> - **Преку SSH кон Linux во `Kitty 0.40+`**: 6 мазни чекори (`1.25x` .. `3x`) преку автоматски откриен `OSC 66` без никаков мост.
> - **Локално на Ubuntu Desktop**: нативно `pt` зумирање во `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) и `XTerm` (`OSC 50`).
> - **Обичен TTY / SSH**: хардверски VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Инсталирање готово издание (без компајлирање)

Одделни нативни извршни датотеки за **Ubuntu / Linux (x86_64)** и **macOS (Apple Silicon arm64)** се објавени во [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-mk-v1.0.4/bible_search-mk-linux-x86_64 -o bible_search-mk
chmod +x bible_search-mk
./bible_search-mk
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-mk-v1.0.4/bible_search-mk-macos-arm64 -o bible_search-mk
chmod +x bible_search-mk
xattr -d com.apple.quarantine bible_search-mk 2>/dev/null || true
./bible_search-mk
```

## Компајлирање од изворен код (Linux и macOS)

Потребни се само **C++20** компајлер (`g++` или `clang++`) и `make` или `cmake` (3.16+).

Со `make`:
```bash
git clone -b lang/mk https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Или со `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Неинтерактивно CLI пребарување

```bash
./build/bible_search --search "бог засака светот"
./build/bible_search --search '"нека биде светлина"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Извршување тестови

```bash
make test
```

## Други јазични гранки (50 јазици)

Оваа гранка `lang/mk` ја обезбедува нативната македонска верзија и интерфејс. Стандардната гранка `main` е на руски (`ru`), а останатите јазици од `bible50cpp` се наоѓаат во посебни `lang/<code>` гранки со локализиран TUI, локализиран `README.md` и одделни `lang-<code>-v*` изданија за Linux и macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.4)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
