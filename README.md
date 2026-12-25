# BibleFullSearch — Русский (Синодальный перевод)

Автономная консольная интерактивная программа на **C++20** для чтения и полнотекстового поиска по Библии (**Русский Синодальный перевод**).

Весь текст Библии (**66 книг, 1191 глав, 31 274 стихов**) сгенерирован из [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/ru`) и **вшит прямо в исполняемый файл** — внешние текстовые файлы и библиотеки (`ncurses`, `sqlite`, `icu`) не требуются. Программа работает в терминалах **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) и **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Возможности

- **Встроенный текст Библии**: 66 книг в синодальном порядке с мгновенным `O(1)` доступом к любой главе и стиху.
- **Корректный перенос слов**: расчёт ширины глифов UTF-8 без зависимости от локали (`LC_ALL=C`), выравнивание номеров стихов и мгновенный пересчёт при изменении размера окна (`SIGWINCH`).
- **Постоянная нижняя строка статуса**: всегда показывает номер и название текущей книги, главу, верхний видимый стих и текущий режим масштабирования.
- **Сохранение позиции чтения**: при первом запуске открывается 1-я книга, 1-я глава (*Бытие, глава 1*); при выходе позиция и шрифт атомарно сохраняются в `~/.config/biblefullsearch/state.conf` (или `$XDG_STATE_HOME/biblefullsearch/state.conf`).
- **Полнотекстовый поиск на русском языке**: фоновое построение индекса при старте (~3 мс до отрисовки экрана), нормализация регистра и `ё → е`, русский стеммер Snowball, ранжирование **BM25**, точные фразы в кавычках (`"да будет свет"`), префиксы (`возлюб*`) и подсветка найденных слов в списке и в тексте главы.

## Горячие клавиши

| Клавиша | Действие | Резервная клавиша (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Глава вперёд / назад (с переходом между книгами) | — |
| `Left Shift + →` / `←` | Книга вперёд / назад | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Прокрутка текста главы | `j` / `k`, `Space`, колесо мыши |
| `Ctrl + Shift + C` | Ввести номер главы текущей книги | `c` |
| `Ctrl + Shift + B` | Ввести номер (`1..66`) или название книги с фильтром | `b` |
| `Ctrl + Shift + F` | Открыть полнотекстовый поиск по всей Библии | `f` или `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Увеличить / уменьшить / сбросить шрифт | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (в результатах поиска) | Перейти к найденному стиху с подсветкой | — |
| `n` / `N` | Следующий / предыдущий результат поиска | `r` (вернуться к списку) |
| `Esc` | Закрыть окно ввода / снять подсветку | — |
| `q` / `Ctrl + Q` | Выход с сохранением позиции и шрифта | — |

> **Масштабирование шрифта и выбор терминала**:
> - **Локально на macOS (`Terminal.app`)**: плавное изменение реального размера шрифта (`8..48 pt`, шаг `2 pt`) с сохранением границ окна.
> - **По SSH на Ubuntu из `Ghostty`**: плавный многошаговый зум через `Cmd++` / `Cmd+-` / `Cmd+0` с мгновенным пересчётом переноса слов по `SIGWINCH`.
> - **По SSH на Ubuntu из `Kitty 0.40+`**: 6 плавных шагов (`1.25x` .. `3x`) через автоопределяемый `OSC 66` без мостов.
> - **Локально на Ubuntu Desktop**: нативная смена `pt` в `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) и `XTerm` (`OSC 50`).
> - **В простом TTY / `Terminal.app` по SSH без моста**: аппаратный VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Установка готового релиза (без сборки)

В разделе [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) публикуются раздельные нативные сборки под **Ubuntu / Linux (x86_64)** и **macOS (Apple Silicon arm64)**.

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/latest/download/bible_search-linux-x86_64 -o bible_search
chmod +x bible_search
./bible_search
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/latest/download/bible_search-macos-arm64 -o bible_search
chmod +x bible_search
xattr -d com.apple.quarantine bible_search 2>/dev/null || true
./bible_search
```

## Сборка из исходников (Linux и macOS)

Требуется только компилятор **C++20** (`g++` или `clang++`) и `make` либо `cmake` (3.16+).

Через `make`:
```bash
git clone -b main https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Или через `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Неинтерактивный CLI-поиск

```bash
./build/bible_search --search "возлюбил бог мир"
./build/bible_search --search '"да будет свет"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Тестирование

```bash
make test
```

## Другие языковые ветки (50 языков)

Ветка `main` содержит русскую сборку по умолчанию. Остальные языки из `bible50cpp` размещены в отдельных ветках `lang/<code>` (например `lang/en`, `lang/de`, `lang/ara`, `lang/zh`) с родным интерфейсом, родным `README.md` и отдельными релизами `lang-<code>-v*` под Linux и macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.1)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.1)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.1)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.1)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.1)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.1)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
