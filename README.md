# BibleFullSearch — Беларуская (Біблія ў перакладзе В. Сёмухі)

Аўтаномная інтэрактыўная **C++20**-праграма для чытання Бібліі ў тэрмінале з імгненным поўнатэкставым пошукам (**Беларуская — пераклад В. Сёмухі**).

Поўны тэкст Бібліі (**66 кніг, 1191 раздзелаў, 31 151 вершаў**) згенераваны з [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/be`) і **ўбудаваны непасрэдна ў адзін выканальны файл** — не патрабуюцца ні вонкавыя тэкставыя файлы, ні бібліятэкі часу выканання (`ncurses`, `sqlite`, `icu`). Працуе натыўна на **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) і **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Магчымасці

- **Поўная ўбудаваная Біблія**: 66 кніг у стандартным кананічным парадку з імгненным доступам `O(1)` да любога раздзела і верша.
- **Карэктны перанос слоў Unicode**: разлік шырыні UTF-8 без залежнасці ад лакалі (бяспечна пры `LC_ALL=C`), вісячыя водступы нумароў вершаў і імгненны пераразлік пры змене памеру акна (`SIGWINCH`).
- **Пастаянны ніжні радок стану**: заўсёды паказвае нумар і назву кнігі, раздзел, верхні бачны верш і індыкатар маштабу.
- **Аўтаматычнае захаванне пазіцыі чытання**: пры першым запуску адкрывае Быццё 1; пры выхадзе атамарна захоўвае кнігу, раздзел, верш і маштаб шрыфту ў `~/.config/biblefullsearch/state_be.conf`.
- **Хуткі поўнатэкставы пошук (BM25)**: асінхронная фонавая індэксацыя (~3 мс да запуску), рэгістранезалежны пошук, дакладныя фразы ў двукоссях (`"хай будзе сьвятло"`), прэфіксны пошук (`вечн*`) і падсветка супадзенняў у спісе вынікаў і тэксце раздзела.

## Гарачыя клавішы

| Клавіша | Дзеянне | Альтэрнатыва (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Наступны / папярэдні раздзел (з пераходам паміж кнігамі) | — |
| `Left Shift + →` / `←` | Наступная / папярэдняя кніга | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Пракрутка тэксту раздзела | `j` / `k`, `Space`, кола мышы |
| `Ctrl + Shift + C` | Перайсці да нумара раздзела ў бягучай кнізе | `c` |
| `Ctrl + Shift + B` | Перайсці да кнігі па нумары (`1..66`) або жывым фільтры назвы | `b` |
| `Ctrl + Shift + F` | Адкрыць поўнатэкставы пошук па ўсёй Бібліі | `f` або `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Павялічыць / паменшыць / скінуць памер шрыфту | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (у выніках пошуку) | Перайсці да выбранага верша з падсветкай | — |
| `n` / `N` | Наступнае / папярэдняе супадзенне пошуку | `r` (вярнуцца да вынікаў) |
| `Esc` | Закрыць радок уводу / зняць падсветку | — |
| `q` / `Ctrl + Q` | Выйсці і захаваць пазіцыю чытання | — |

> **Маштабаванне шрыфту і падтрымка тэрміналаў**:
> - **Лакальны macOS (`Terminal.app`)**: плаўнае натыўнае маштабаванне ў пунктах (`8..48 pt`, крок `2 pt`) з захаваннем памераў акна.
> - **Праз SSH на Linux у `Ghostty`**: плаўны натыўны зум праз `Cmd++` / `Cmd+-` / `Cmd+0` з імгненным пераносам па `SIGWINCH`.
> - **Праз SSH на Linux у `Kitty 0.40+`**: 6 плаўных прыступак (`1.25x` .. `3x`) праз аўтавызначаны `OSC 66` без дадатковага моста.
> - **Лакальны Ubuntu Desktop**: натыўнае змяненне `pt` у `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) і `XTerm` (`OSC 50`).
> - **Звычайны TTY / SSH**: апаратны VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Усталёўка гатовага рэлізу (без кампіляцыі)

Асобныя натыўныя бінарныя файлы для **Ubuntu / Linux (x86_64)** і **macOS (Apple Silicon arm64)** апублікаваныя ў раздзеле [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-be-v1.0.0/bible_search-be-linux-x86_64 -o bible_search-be
chmod +x bible_search-be
./bible_search-be
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-be-v1.0.0/bible_search-be-macos-arm64 -o bible_search-be
chmod +x bible_search-be
xattr -d com.apple.quarantine bible_search-be 2>/dev/null || true
./bible_search-be
```

## Зборка з зыходнага кода (Linux і macOS)

Патрабуецца толькі кампілятар **C++20** (`g++` або `clang++`) і `make` або `cmake` (3.16+).

З дапамогай `make`:
```bash
git clone -b lang/be https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Або з дапамогай `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Неінтэрактыўны пошук праз CLI

```bash
./build/bible_search --search "бог палюбіў сьвет"
./build/bible_search --search '"хай будзе сьвятло"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Запуск тэстаў

```bash
make test
```

## Іншыя моўныя галіны (50 моў)

Гэтая галіна `lang/be` змяшчае натыўную беларускую зборку і інтэрфейс. Асноўная галіна `main` — руская (`ru`), а іншыя мовы з `bible50cpp` размешчаны ў асобных галінах `lang/<code>` з лакалізаваным TUI, лакалізаваным `README.md` і асобнымі рэлізамі `lang-<code>-v*` для Linux і macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
