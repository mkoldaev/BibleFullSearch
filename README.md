# BibleFullSearch — Latviešu (Latviešu Bībele 1965)

Patstāvīgs interaktīvs **C++20** termināļa Bībeles lasītājs ar tūlītēju pilnteksta meklēšanu (**Latviešu — Latviešu Bībele 1965**).

Viss Bībeles teksts (**66 grāmatas, 1188 nodaļas, 31 146 panti**) ir ģenerēts no [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/lv`) un **iebūvēts tieši vienā izpildāmajā failā** — bez ārējiem teksta failiem vai izpildlaika bibliotēkām (`ncurses`, `sqlite`, `icu`). Darbojas tieši **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) un **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Iespējas

- **Pilnībā iebūvēta Bībele**: 66 grāmatas kanoniskajā secībā ar tūlītēju `O(1)` piekļuvi jebkurai nodaļai un pantam.
- **Unicode vārdu aplaušana**: no lokāles neatkarīgs UTF-8 platuma aprēķins (`LC_ALL=C` drošs), pantu numuru atkāpes un automātiska pārkārtošana, mainot loga izmēru (`SIGWINCH`).
- **Pastāvīga apakšējā statusa josla**: vienmēr rāda pašreizējās grāmatas numuru un nosaukumu, nodaļu, augšējo redzamo pantu un tālummaiņas rādītāju.
- **Automātiska lasīšanas pozīcijas saglabāšana**: pirmajā palaišanā atver 1. Mozus grāmatas 1. nodaļu; izejot atomāri saglabā grāmatu, nodaļu, pantu un fonta izmēru failā `~/.config/biblefullsearch/state_lv.conf`.
- **Ātra pilnteksta meklēšana (BM25)**: asinhrona indeksēšana fonā (~3 ms līdz palaišanai), reģistrnejutīga meklēšana ar latviešu diakritiskajām zīmēm, precīzas frāzes pēdiņās (`"lai top gaisma"`), prefiksu meklēšana (`mūžīg*`) un sakritību izcelšana gan rezultātu sarakstā, gan nodaļas skatā.

## Taustiņu īsinājumi

| Taustiņš | Darbība | Alternatīva (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Nākamā / iepriekšējā nodaļa (pārejot starp grāmatām) | — |
| `Left Shift + →` / `←` | Nākamā / iepriekšējā grāmata | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Ritināt nodaļas tekstu | `j` / `k`, `Space`, peles ritenītis |
| `Ctrl + Shift + C` | Pāriet uz nodaļas numuru pašreizējā grāmatā | `c` |
| `Ctrl + Shift + B` | Izvēlēties grāmatu pēc numura (`1..66`) vai dzīvā filtra | `b` |
| `Ctrl + Shift + F` | Atvērt pilnteksta meklēšanu visā Bībelē | `f` vai `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Palielināt / samazināt / atiestatīt fonta izmēru | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (meklēšanas rezultātos) | Pāriet uz izvēlēto pantu ar izcelšanu | — |
| `n` / `N` | Nākamā / iepriekšējā meklēšanas sakritība | `r` (atgriezties pie rezultātiem) |
| `Esc` | Aizvērt ievades joslu / notīrīt izcelšanu | — |
| `q` / `Ctrl + Q` | Iziet un saglabāt lasīšanas pozīciju | — |

> **Fonta mērogošana un termināļu atbalsts**:
> - **Lokāli macOS (`Terminal.app`)**: vienmērīga natīvā izmēra maiņa (`8..48 pt`, solis `2 pt`), saglabājot loga izmēru.
> - **Caur SSH uz Linux ar `Ghostty`**: vienmērīga mērogošana ar `Cmd++` / `Cmd+-` / `Cmd+0` un tūlītēju `SIGWINCH` pārkārtošanu.
> - **Caur SSH uz Linux ar `Kitty 0.40+`**: 6 vienmērīgi soļi (`1.25x` .. `3x`), izmantojot automātiski noteiktu `OSC 66` bez starpniekprogrammas.
> - **Lokāli Ubuntu Desktop**: natīva `pt` mērogošana `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) un `XTerm` (`OSC 50`).
> - **Parasts TTY / SSH**: aparatūras VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Gatavā laidiena instalēšana (bez kompilēšanas)

Atsevišķi natīvie binārie faili operētājsistēmām **Ubuntu / Linux (x86_64)** un **macOS (Apple Silicon arm64)** ir pieejami sadaļā [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-lv-v1.0.0/bible_search-lv-linux-x86_64 -o bible_search-lv
chmod +x bible_search-lv
./bible_search-lv
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-lv-v1.0.0/bible_search-lv-macos-arm64 -o bible_search-lv
chmod +x bible_search-lv
xattr -d com.apple.quarantine bible_search-lv 2>/dev/null || true
./bible_search-lv
```

## Kompilēšana no pirmkoda (Linux un macOS)

Nepieciešams tikai **C++20** kompilators (`g++` vai `clang++`) un `make` vai `cmake` (3.16+).

Ar `make`:
```bash
git clone -b lang/lv https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Vai ar `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Neinteraktīva CLI meklēšana

```bash
./build/bible_search --search "dievs pasauli mīlējis"
./build/bible_search --search '"lai top gaisma"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Testu palaišana

```bash
make test
```

## Citu valodu zari (50 valodas)

Šis zars `lang/lv` nodrošina natīvo latviešu versiju un saskarni. Noklusējuma zars `main` ir krievu valodā (`ru`), bet pārējās valodas no `bible50cpp` atrodas atsevišķos `lang/<code>` zaros ar lokalizētu TUI, lokalizētu `README.md` un atsevišķiem `lang-<code>-v*` laidieniem Linux un macOS sistēmām.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
