# BibleFullSearch — Български (Българска Библия 1940)

Самостоятелен интерактивен **C++20** терминален четец на Библията с мигновено пълнотекстово търсене (**Български — Българска Библия 1940**).

Целият текст на Библията (**66 книги, 1189 глави, 31 101 стиха**) е генериран от [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/bg`) и е **вграден директно в един изпълним файл** — без външни текстови файлове или библиотеки за изпълнение (`ncurses`, `sqlite`, `icu`). Работи нативно на **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) и **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Функционалности

- **Пълна вградена Библия**: 66 книги в стандартен каноничен ред с мигновен достъп `O(1)` до всяка глава и стих.
- **Unicode пренасяне на думи**: изчисляване на ширината на UTF-8 независимо от локала (безопасно при `LC_ALL=C`), висящи отстъпи за номерата на стиховете и мигновено преформатиране при промяна на прозореца (`SIGWINCH`).
- **Постоянна долна лента на състоянието**: винаги показва номера и името на текущата книга, главата, най-горния видим стих и индикатора за мащаб.
- **Автоматично запазване на позицията за четене**: при първо стартиране отваря Битие 1; при изход атомарно запазва книгата, главата, стиха и размера на шрифта в `~/.config/biblefullsearch/state_bg.conf`.
- **Бързо пълнотекстово търсене (BM25)**: асинхронно фоново индексиране (~3 мс старт), търсене без чувствителност към регистъра, точни фрази в кавички (`"да бъде светлина"`), префиксно търсене (`веч*`) и оцветени съвпадения в списъка с резултати и в текста на главата.

## Клавишни комбинации

| Комбинация | Действие | Алтернативен клавиш (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Следваща / предишна глава (преминава между книгите) | — |
| `Left Shift + →` / `←` | Следваща / предишна книга | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Превъртане на текста на главата | `j` / `k`, `Space`, колелце на мишката |
| `Ctrl + Shift + C` | Преход към номер на глава в текущата книга | `c` |
| `Ctrl + Shift + B` | Преход към книга по номер (`1..66`) или живо филтриране по име | `b` |
| `Ctrl + Shift + F` | Отваряне на пълнотекстово търсене в цялата Библия | `f` или `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Увеличаване / намаляване / нулиране на размера на шрифта | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (в резултатите от търсенето) | Преход към избрания стих с маркиране | — |
| `n` / `N` | Следващо / предишно съвпадение от търсенето | `r` (връщане към резултатите) |
| `Esc` | Затваряне на полето за въвеждане / изчистване на маркирането | — |
| `q` / `Ctrl + Q` | Изход и запазване на позицията за четене | — |

> **Мащабиране на шрифта и поддръжка на терминали**:
> - **Локален macOS (`Terminal.app`)**: плавно нативно мащабиране в пунктове (`8..48 pt`, стъпка `2 pt`) със запазване на размерите на прозореца.
> - **През SSH към Linux в `Ghostty`**: плавен нативен зум чрез `Cmd++` / `Cmd+-` / `Cmd+0` с мигновено пренасяне при `SIGWINCH`.
> - **През SSH към Linux в `Kitty 0.40+`**: 6 плавни стъпки (`1.25x` .. `3x`) чрез автоматично разпознат `OSC 66` без помощен мост.
> - **Локален Ubuntu Desktop**: нативно мащабиране в `pt` за `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) и `XTerm` (`OSC 50`).
> - **Обикновен TTY / SSH**: хардуерен VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Инсталиране на готов релиз (без компилация)

Отделни нативни изпълними файлове за **Ubuntu / Linux (x86_64)** и **macOS (Apple Silicon arm64)** са публикувани в [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-bg-v1.0.0/bible_search-bg-linux-x86_64 -o bible_search-bg
chmod +x bible_search-bg
./bible_search-bg
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-bg-v1.0.0/bible_search-bg-macos-arm64 -o bible_search-bg
chmod +x bible_search-bg
xattr -d com.apple.quarantine bible_search-bg 2>/dev/null || true
./bible_search-bg
```

## Компилиране от изходен код (Linux и macOS)

Необходими са само **C++20** компилатор (`g++` или `clang++`) и `make` или `cmake` (3.16+).

С `make`:
```bash
git clone -b lang/bg https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Или с `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Неинтерактивно търсене от командния ред (CLI)

```bash
./build/bible_search --search "бог възлюби света"
./build/bible_search --search '"да бъде светлина"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Стартиране на тестовете

```bash
make test
```

## Други езикови клонове (50 езика)

Този клон `lang/bg` предоставя нативната българска версия и интерфейс. Основният клон `main` е руски (`ru`), а останалите езици от `bible50cpp` се намират в отделни клонове `lang/<code>` с локализиран TUI, локализиран `README.md` и отделни релийзи `lang-<code>-v*` за Linux и macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
