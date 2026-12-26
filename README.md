# BibleFullSearch — Kiswahili (Swahili Union Version)

Programu huru shirikishi ya **C++20** ya kusoma Biblia kwenye terminal yenye utafutaji wa haraka wa maandishi yote (**Kiswahili — Swahili Union Version**).

Maandishi yote ya Biblia (**vitabu 66, sura 1189, mistari 31 052**) yametolewa kutoka [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/sw`) na **kupachikwa moja kwa moja ndani ya faili moja inayotekelezeka** — hakuna faili za nje za maandishi wala maktaba za ziada (`ncurses`, `sqlite`, `icu`) zinazohitajika. Inafanya kazi moja kwa moja kwenye **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) na **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Vipengele Muhimu

- **Biblia Kamili Iliyopachikwa**: vitabu 66 katika mpangilio wa kawaida wa kanoni vyenye ufikiaji wa papo hapo `O(1)` kwa sura na mstari wowote.
- **Ukunjaji wa Mistari wa Unicode**: hesabu sahihi ya upana wa UTF-8 bila kutegemea mipangilio ya lugha ya mfumo (`LC_ALL=C`), ujongezaji wa nambari za mistari, na upangaji upya wa papo hapo dirisha likibadilishwa ukubwa (`SIGWINCH`).
- **Upau wa Hali wa Chini wa Kudumu**: huonyesha daima nambari na jina la kitabu cha sasa, sura, mstari wa juu unaoonekana, na kiwango cha ukuzaji wa herufi.
- **Uhifadhi wa Kiotomatiki wa Nafasi ya Usomaji**: hufungua Mwanzo 1 mara ya kwanza; huhifadhi kitabu, sura, nafasi ya mstari, na ukubwa wa herufi kwenye `~/.config/biblefullsearch/state_sw.conf` unapofunga.
- **Utafutaji wa Haraka wa Maandishi Yote (BM25)**: uwekaji faharasa chinichini (~3 ms wakati wa kuanza), utafutaji usiojali herufi kubwa/ndogo, virai halisi ndani ya alama za kunukuu (`"iwe nuru"`), utafutaji wa kiambishi awali (`uzim*`), na kuangazia maneno yaliyopatikana katika orodha ya matokeo na mwonekano wa sura.

## Vifupisho vya Kibodi

| Kifupisho | Kitendo | Kitufe Mbadala (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Sura inayofuata / iliyotangulia (huvuka mipaka ya vitabu) | — |
| `Left Shift + →` / `←` | Kitabu kinachofuata / kilichotangulia | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Sogeza maandishi ya sura | `j` / `k`, `Space`, gurudumu la kipanya |
| `Ctrl + Shift + C` | Ruka hadi nambari ya sura katika kitabu cha sasa | `c` |
| `Ctrl + Shift + B` | Ruka hadi kitabu kwa nambari (`1..66`) au kuchuja kwa jina | `b` |
| `Ctrl + Shift + F` | Fungua utafutaji wa maandishi yote katika Biblia nzima | `f` au `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Kuza / punguza / rejesha ukubwa wa herufi | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (kwenye matokeo ya utafutaji) | Ruka hadi mstari uliochaguliwa ukiwa umeangaziwa | — |
| `n` / `N` | Matokeo yanayofuata / yaliyotangulia ya utafutaji | `r` (rudi kwenye matokeo) |
| `Esc` | Funga sehemu ya kuingiza / ondoa mwangaza | — |
| `q` / `Ctrl + Q` | Toka na uhifadhi nafasi ya usomaji | — |

> **Ukuzaji wa Herufi na Usaidizi wa Terminal**:
> - **Ndani ya macOS (`Terminal.app`)**: ukuzaji laini wa ukubwa wa pointi (`8..48 pt`, hatua ya `2 pt`) ukihifadhi vipimo vya dirisha.
> - **Kupitia SSH kwenda Linux ndani ya `Ghostty`**: ukuzaji laini wa herufi kwa `Cmd++` / `Cmd+-` / `Cmd+0` na upangaji upya wa papo hapo wa mistari (`SIGWINCH`).
> - **Kupitia SSH kwenda Linux ndani ya `Kitty 0.40+`**: hatua 6 laini (`1.25x` .. `3x`) kupitia `OSC 66` inayotambuliwa kiotomatiki bila daraja.
> - **Ndani ya Ubuntu Desktop**: ukuzaji halisi wa `pt` kwenye `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus), na `XTerm` (`OSC 50`).
> - **TTY / SSH ya kawaida**: ukuzaji wa VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Sakinisha Toleo Lililotayarishwa (Bila Kukusanya Msimbo)

Faili tofauti za moja kwa moja kwa **Ubuntu / Linux (x86_64)** na **macOS (Apple Silicon arm64)** zimechapishwa kwenye ukurasa wa [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-sw-v1.0.5/bible_search-sw-linux-x86_64 -o bible_search-sw
chmod +x bible_search-sw
./bible_search-sw
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-sw-v1.0.5/bible_search-sw-macos-arm64 -o bible_search-sw
chmod +x bible_search-sw
xattr -d com.apple.quarantine bible_search-sw 2>/dev/null || true
./bible_search-sw
```

## Jenga Kutoka Kwenye Msimbo Chanzo (Linux na macOS)

Inahitaji tu mkusanyaji wa **C++20** (`g++` au `clang++`) pamoja na `make` au `cmake` (3.16+).

Kwa kutumia `make`:
```bash
git clone -b lang/sw https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Au kwa kutumia `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Utafutaji Kupitia Mstari wa Amri (CLI)

```bash
./build/bible_search --search "mungu aliupenda ulimwengu"
./build/bible_search --search '"iwe nuru"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Kuendesha Majaribio

```bash
make test
```

## Matawi ya Lugha Nyingine (Lugha 50)

Tawi hili la `lang/sw` linatoa toleo la Kiswahili lenye kiolesura kamili cha Kiswahili. Tawi chaguo-msingi `main` ni Kirusi (`ru`), na lugha nyingine kutoka `bible50cpp` ziko kwenye matawi tofauti ya `lang/<code>` zikiwa na TUI iliyotafsiriwa, `README.md` iliyotafsiriwa, na matoleo tofauti ya `lang-<code>-v*` kwa Linux na macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.5)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.5)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.5)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.5)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.5)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.5)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.5)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.5)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.5)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.5)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.5)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.5)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.5))
