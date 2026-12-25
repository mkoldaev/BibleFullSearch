# BibleFullSearch

Автономная консольная интерактивная программа на **C++20** для чтения и полнотекстового поиска по Библии (русский Синодальный перевод).

Весь текст Библии (66 книг, 1191 глава, 31 274 стиха) сгенерирован из [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) и **вшит прямо в исполняемый файл** — внешние файлы с текстом и внешние библиотеки (`ncurses`, БД и т.д.) не требуются. Программа работает в обычных headless-терминалах **Linux** (TTY, SSH, tmux, screen) и **macOS**.

## Возможности

- **Встроенный текст Библии**: 66 книг в синодальном порядке с быстрым `O(1)` доступом к любой главе и стиху.
- **Корректный перенос слов в терминале**: расчёт ширины по Unicode-колонкам (без зависимости от системной локали `LC_ALL`), перенос по границам слов с выравниванием номеров стихов и мгновенный пересчёт при изменении размера окна (`SIGWINCH`).
- **Постоянная нижняя строка статуса**: всегда показывает номер и название текущей книги, текущую главу и текущий стих.
- **Сохранение позиции чтения**:
  - при первом запуске автоматически открывается 1-я книга, 1-я глава (*Бытие, глава 1*);
  - при выходе сохраняются книга, глава и позиция текста в окне (`~/.config/biblefullsearch/state.conf` или `$XDG_STATE_HOME/biblefullsearch/state.conf`) и восстанавливаются при следующем запуске.
- **Полнотекстовый поиск на русском языке**:
  - нормализация регистра и `ё → е`;
  - русский стеммер Snowball (поиск по словоформам);
  - инвертированный индекс с ранжированием **BM25** и бонусом за точное совпадение фразы;
  - поддержка точных фраз в кавычках (`"да будет свет"`) и префиксов (`возлюб*`);
  - цветовая подсветка найденных слов в списке результатов и в тексте главы после перехода.

## Горячие клавиши

| Клавиша | Действие | Резервная клавиша (для простых TTY / tmux) |
|---|---|---|
| `→` / `←` | Глава вперёд / назад | — |
| `Left Shift + →` / `←` | Книга вперёд / назад | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Прокрутка текста главы | `j` / `k`, `Space`, колесо мыши |
| `Ctrl + Shift + C` | Ввести номер главы текущей книги | `c` |
| `Ctrl + Shift + B` | Ввести номер (`1..66`) или название книги | `b` |
| `Ctrl + Shift + F` | Открыть полнотекстовый поиск | `f` или `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Увеличить / уменьшить / сбросить шрифт (сохраняется) | `+` (`=`) / `-` / `0` |
| `Enter` (в результатах поиска) | Перейти к найденному стиху с подсветкой | — |
| `n` / `N` | Следующий / предыдущий результат поиска | `r` (вернуться к списку) |
| `Esc` | Закрыть окно ввода / сбросить подсветку | — |
| `q` / `Ctrl + Q` | Выход с сохранением позиции | — |

> **Примечание для терминалов**: программа автоматически активирует `Kitty keyboard protocol` и xterm `modifyOtherKeys`, а в обычном headless-терминале (`termios` с отключённым `ISIG`) также принимает классические коды `Ctrl+Shift+C/B/F`.
>
> **Масштабирование шрифта (`Ctrl++` / `Ctrl+-` / `Ctrl+0`, также `+`/`=`/`-`/`0`)**:
> - **Локально в macOS `Terminal.app`**: нативное плавное изменение размера шрифта (`8..48 pt`, шаг `2 pt`) с сохранением границ окна и отображением `[14pt]`, `[16pt]`, `[18pt]` в строке статуса.
> - **По SSH на Linux из обычного macOS `Terminal.app` (`ssh kolda`)**: точно такое же плавное `pt`-изменение (`8..48 pt`, шаг `2 pt`) через фоновый агент `tools/macos_font_bridge.py` (`127.0.0.1:47831`), без обёрток вокруг `ssh` и запуска программы.
> - **Нативно на Ubuntu Desktop (без SSH)**: плавное многошаговое `pt`-изменение (`8..48 pt`, шаг `2 pt`) в `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) и `XTerm` (`OSC 50`).
> - **В прочих терминалах с `OSC 66` / голом TTY**: автоматическое переключение на `OSC 66`, а в голом TTY без моста — на VT100 `DECDHL` (`1x` / `2x`).

## Установка готового релиза (без сборки)

В разделе [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) опубликованы отдельные нативные сборки под **Linux (Ubuntu x86_64)** и **macOS (Apple Silicon arm64)**.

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

Требуется только компилятор C++20 (`g++` или `clang++`), плюс `make` или `cmake` (3.16+).

Через `make` (без `cmake`):

```bash
make -j
./build/bible_search
```

Или через `cmake`:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

### Неинтерактивный CLI-режим

```bash
./build/bible_search --search "возлюбил бог мир"
./build/bible_search --search '"да будет свет"'
./build/bible_search --help
```

## Тестирование

```bash
ctest --test-dir build --output-on-failure
python3 tests/test_pty.py ./build/bible_search
```

## Перегенерация встроенного текста из `bible50cpp`

```bash
python3 tools/generate_bible_data.py \
  --source /path/to/bible50cpp/lang/ru \
  --output src/data/bible_ru_data.cpp \
  --mode gen
```

## Структура проекта

```text
BibleFullSearch/
├── CMakeLists.txt
├── tools/generate_bible_data.py   # Генератор встроенного C++ датасета из bible50cpp
├── src/
│   ├── main.cpp                   # Точка входа (TUI + CLI --search/--state/--help)
│   ├── data/                      # Встроенный текст Библии (66 книг, 1191 глава, 31 274 стиха)
│   ├── text/                      # UTF-8 ширины и правильный перенос слов
│   ├── state/                     # Атомарное сохранение/восстановление позиции
│   ├── search/                    # Русский стеммер Snowball + инвертированный индекс BM25
│   └── tui/                       # Headless POSIX termios/ANSI интерфейс и парсер клавиш
└── tests/
    ├── test_core.cpp              # Unit-тесты ядра, поиска, переноса, парсера клавиш
    └── test_pty.py                # Интеграционный PTY-тест интерактивного терминала
```
