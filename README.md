# BibleFullSearch — Українська (Біблія у перекладі Івана Огієнка)

Автономна інтерактивна **C++20** термінальна читалка Біблії з миттєвим повнотекстовим пошуком (**Українська — переклад Івана Огієнка**).

Весь текст Біблії (**66 книг, 1190 розділів, 31 171 віршів**) згенеровано з [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/uk`) і **вбудовано безпосередньо в один виконуваний файл** — жодних зовнішніх текстових файлів або додаткових бібліотек (`ncurses`, `sqlite`, `icu`) не потрібно. Працює нативно в **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) і **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Можливості

- **Повна вбудована Біблія**: 66 книг у стандартному канонічному порядку з миттєвим доступом `O(1)` до будь-якого розділу та вірша.
- **Коректне перенесення рядків Unicode**: незалежний від локалі розрахунок ширини UTF-8 (безпечно під `LC_ALL=C`), акуратний висячий відступ номерів віршів та миттєве переформатування при зміні розміру вікна (`SIGWINCH`).
- **Постійний нижній рядок стану**: завжди показує номер і назву поточної книги, розділ, верхній видимий вірш та індикатор масштабу шрифту.
- **Автоматичне збереження позиції читання**: відкриває Буття 1 під час першого запуску; атомарно зберігає книгу, розділ, позицію вірша та масштаб шрифту у `~/.config/biblefullsearch/state_uk.conf` при виході.
- **Швидкий повнотекстовий пошук (BM25)**: асинхронне фонове індексування (~3 мс при запуску), регістронезалежний пошук (включно з `Є/є`, `І/і`, `Ї/ї`, `Ґ/ґ`), точні фрази в лапках (`"хай станеться світло"`), префіксний пошук (`вічн*`) і підсвічування збігів у списку результатів та тексті розділу.

## Гарячі клавіші

| Скорочення | Дія | Альтернативна клавіша (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Наступний / попередній розділ (із переходом між книгами) | — |
| `Left Shift + →` / `←` | Наступна / попередня книга | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Прокручування тексту розділу | `j` / `k`, `Space`, коліщатко миші |
| `Ctrl + Shift + C` | Перейти до номера розділу поточної книги | `c` |
| `Ctrl + Shift + B` | Перейти до книги за номером (`1..66`) або живим фільтром за назвою | `b` |
| `Ctrl + Shift + F` | Відкрити повнотекстовий пошук по всій Біблії | `f` або `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Збільшити / зменшити / скинути розмір шрифту | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (у результатах пошуку) | Перейти до вибраного вірша з підсвічуванням | — |
| `n` / `N` | Наступний / попередній збіг пошуку | `r` (повернутися до результатів) |
| `Esc` | Закрити рядок введення / зняти підсвічування | — |
| `q` / `Ctrl + Q` | Вийти та зберегти позицію читання | — |

> **Масштабування шрифту та підтримка терміналів**:
> - **Локально на macOS (`Terminal.app`)**: плавна зміна розміру в пунктах (`8..48 pt`, крок `2 pt`) зі збереженням меж вікна.
> - **Через SSH на Linux у `Ghostty`**: плавний масштаб шрифту через `Cmd++` / `Cmd+-` / `Cmd+0` із миттєвим перенесенням рядків (`SIGWINCH`).
> - **Через SSH на Linux у `Kitty 0.40+`**: 6 плавних кроків (`1.25x` .. `3x`) через автовизначуваний `OSC 66` без проміжного мосту.
> - **Локально на Ubuntu Desktop**: нативне масштабування в `pt` у `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) і `XTerm` (`OSC 50`).
> - **Звичайний TTY / SSH**: апаратний VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Встановлення готового релізу (без компіляції)

Окремі нативні бінарні файли для **Ubuntu / Linux (x86_64)** та **macOS (Apple Silicon arm64)** опубліковано на сторінці [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-uk-v1.0.1/bible_search-uk-linux-x86_64 -o bible_search-uk
chmod +x bible_search-uk
./bible_search-uk
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-uk-v1.0.1/bible_search-uk-macos-arm64 -o bible_search-uk
chmod +x bible_search-uk
xattr -d com.apple.quarantine bible_search-uk 2>/dev/null || true
./bible_search-uk
```

## Збірка з вихідного коду (Linux і macOS)

Потрібен лише компілятор **C++20** (`g++` або `clang++`) і `make` або `cmake` (3.16+).

За допомогою `make`:
```bash
git clone -b lang/uk https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Або за допомогою `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Неінтерактивний пошук у командному рядку (CLI)

```bash
./build/bible_search --search "бог полюбив світ"
./build/bible_search --search '"хай станеться світло"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Запуск тестів

```bash
make test
```

## Інші мовні гілки (50 мов)

Ця гілка `lang/uk` містить українську збірку з повністю українським інтерфейсом. Основна гілка `main` — російська (`ru`), а інші мови з `bible50cpp` розміщено в окремих гілках `lang/<code>` із локалізованим TUI, локалізованим `README.md` та окремими релізами `lang-<code>-v*` для Linux і macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.1)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.1)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.1)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.1)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.1)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.1)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
