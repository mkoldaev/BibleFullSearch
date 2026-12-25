# BibleFullSearch — Shqip (Bibla Shqip)

Një lexues interaktiv i pavarur i Biblës për terminal në **C++20** me kërkim të menjëhershëm në të gjithë tekstin (**Shqip — Bibla Shqip**).

I gjithë teksti i Biblës (**66 libra, 1189 kapituj, 31 102 vargje**) është gjeneruar nga [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/sq`) dhe **është integruar drejtpërdrejt në një skedar të vetëm ekzekutues** — pa skedarë të jashtëm teksti dhe pa biblioteka shtesë (`ncurses`, `sqlite`, `icu`). Funksionon në mënyrë native në **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) dhe **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Veçoritë

- **Bibla e plotë e integruar**: 66 libra në rendin standard kanonik me qasje të menjëhershme `O(1)` në çdo kapitull dhe varg.
- **Ndarja e rreshtave Unicode**: llogaritje e gjerësisë UTF-8 e pavarur nga lokali (`LC_ALL=C`), numra vargjesh të rreshtuar dhe riformatim i menjëhershëm kur ndryshohet madhësia e dritares (`SIGWINCH`).
- **Shiriti i poshtëm i përhershëm i statusit**: shfaq gjithmonë numrin dhe emrin e librit aktual, kapitullin, vargun e parë të dukshëm dhe treguesin e zmadhimit.
- **Ruajtja automatike e pozicionit të leximit**: hap Zanafillën 1 në nisjen e parë; në dalje ruan në mënyrë atomike librin, kapitullin, vargun dhe madhësinë e shkronjave në `~/.config/biblefullsearch/state_sq.conf`.
- **Kërkim i shpejtë në tekst të plotë (BM25)**: indeksim asinkron në sfond (~3 ms nisje), kërkim pa dallim shkronjash të mëdha/të vogla me shkronjat shqipe (`ë`, `ç`), fraza të sakta në thonjëza (`"u bëftë drita"`), kërkim me parashtesë (`përjet*`) dhe theksim i përputhjeve si në listën e rezultateve ashtu edhe në tekstin e kapitullit.

## Shkurtoret e tastierës

| Shkurtorja | Veprimi | Tasti alternativ (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Kapitulli tjetër / i mëparshëm (kalon kufijtë e librave) | — |
| `Left Shift + →` / `←` | Libri tjetër / i mëparshëm | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Lëviz në tekstin e kapitullit | `j` / `k`, `Space`, rrota e mausit |
| `Ctrl + Shift + C` | Kalo te numri i kapitullit në librin aktual | `c` |
| `Ctrl + Shift + B` | Zgjidh librin sipas numrit (`1..66`) ose filtrit të emrit | `b` |
| `Ctrl + Shift + F` | Hap kërkimin e plotë tekstual në të gjithë Biblën | `f` ose `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Zmadho / zvogëlo / rikthe madhësinë e shkronjave | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (në rezultatet e kërkimit) | Kalo te vargu i zgjedhur me theksim | — |
| `n` / `N` | Rezultati tjetër / i mëparshëm i kërkimit | `r` (kthim te rezultatet) |
| `Esc` | Mbyll fushën e futjes / hiq theksimin | — |
| `q` / `Ctrl + Q` | Dil dhe ruaj pozicionin e leximit | — |

> **Zmadhimi i shkronjave dhe mbështetja e terminaleve**:
> - **Lokalisht në macOS (`Terminal.app`)**: zmadhim nativ i butë në pika (`8..48 pt`, hap `2 pt`) duke ruajtur përmasat e dritares.
> - **Përmes SSH drejt Linux në `Ghostty`**: zmadhim nativ i butë me `Cmd++` / `Cmd+-` / `Cmd+0` dhe riformatim të menjëhershëm `SIGWINCH`.
> - **Përmes SSH drejt Linux në `Kitty 0.40+`**: 6 hapa të butë (`1.25x` .. `3x`) përmes `OSC 66` të zbuluar automatikisht pa urë shtesë.
> - **Lokalisht në Ubuntu Desktop**: shkallëzim nativ në `pt` në `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) dhe `XTerm` (`OSC 50`).
> - **TTY / SSH i thjeshtë**: VT100 harduerik `DECDHL` (`1x` / `2x` / `2x bold`).

## Instalimi i versionit të gatshëm (pa kompilim)

Skedarë binarë nativë të veçantë për **Ubuntu / Linux (x86_64)** dhe **macOS (Apple Silicon arm64)** publikohen te [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-sq-v1.0.0/bible_search-sq-linux-x86_64 -o bible_search-sq
chmod +x bible_search-sq
./bible_search-sq
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-sq-v1.0.0/bible_search-sq-macos-arm64 -o bible_search-sq
chmod +x bible_search-sq
xattr -d com.apple.quarantine bible_search-sq 2>/dev/null || true
./bible_search-sq
```

## Kompilimi nga kodi burimor (Linux dhe macOS)

Kërkohen vetëm një kompilues **C++20** (`g++` ose `clang++`) dhe `make` ose `cmake` (3.16+).

Duke përdorur `make`:
```bash
git clone -b lang/sq https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Ose duke përdorur `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Kërkim CLI jo-interaktiv

```bash
./build/bible_search --search "perëndia deshi botën"
./build/bible_search --search '"u bëftë drita"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Ekzekutimi i testeve

```bash
make test
```

## Degë të tjera gjuhësore (50 gjuhë)

Kjo degë `lang/sq` ofron versionin dhe ndërfaqen native në gjuhën shqipe. Dega e parazgjedhur `main` është në rusisht (`ru`), ndërsa gjuhët e tjera nga `bible50cpp` ndodhen në degë të dedikuara `lang/<code>` me TUI të lokalizuar, `README.md` të lokalizuar dhe publikime të veçanta `lang-<code>-v*` për Linux dhe macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
