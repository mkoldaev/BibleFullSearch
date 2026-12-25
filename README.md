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
