# BibleFullSearch — Svenska (1917 års kyrkobibel)

En fristående interaktiv **C++20**-Bibelläsare för terminalen med blixtsnabb fulltextsökning (**Svenska — 1917 års kyrkobibel**).

Hela bibeltexten (**66 böcker, 1189 kapitel, 31 424 verser**) genereras från [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/sv`) och **bäddas in direkt i en enda körbar fil** — inga externa textfiler eller körtidsbibliotek (`ncurses`, `sqlite`, `icu`) krävs. Fungerar inbyggt på **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) och **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Funktioner

- **Inbäddad komplett Bibel**: 66 böcker i klassisk kanonisk ordning med direkt `O(1)`-åtkomst till varje kapitel och vers.
- **Unicode-radbrytning**: lokaloberoende UTF-8-breddberäkning (säker under `LC_ALL=C`), hängande versnummerindrag och direkt ombrytning vid ändrad fönsterstorlek (`SIGWINCH`).
- **Ständig nedre statusrad**: visar alltid aktuellt boknummer och boknamn, kapitel, översta synliga vers och zoomnivå.
- **Automatisk sparning av läsposition**: öppnar Första Moseboken kapitel 1 vid första start; sparar bok, kapitel, versposition och teckenzoom atomiskt till `~/.config/biblefullsearch/state_sv.conf` vid avslut.
- **Snabb fulltextsökning (BM25)**: asynkron bakgrundsindexering (~3 ms uppstart), skiftlägesokänslig sökning, exakta fraser inom citattecken (`"varde ljus"`), prefixsökning (`evig*`) och färgmarkering av träffar i både träfflistan och kapitelvyn.

## Kortkommandon

| Kortkommando | Åtgärd | Alternativ tangent (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Nästa / föregående kapitel (går även över bokgränser) | — |
| `Left Shift + →` / `←` | Nästa / föregående bok | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Rulla kapiteltexten | `j` / `k`, `Space`, mushjul |
| `Ctrl + Shift + C` | Hoppa till kapitelnummer i aktuell bok | `c` |
| `Ctrl + Shift + B` | Hoppa till bok via nummer (`1..66`) eller direkt namnfiltrering | `b` |
| `Ctrl + Shift + F` | Öppna fulltextsökning i hela Bibeln | `f` eller `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Öka / minska / återställ textstorlek | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (i sökresultat) | Hoppa till vald vers med färgmarkering | — |
| `n` / `N` | Nästa / föregående sökträff | `r` (tillbaka till resultaten) |
| `Esc` | Stäng inmatningsrad / rensa markeringar | — |
| `q` / `Ctrl + Q` | Avsluta och spara läsposition | — |

> **Textskalning och terminalstöd**:
> - **Lokalt på macOS (`Terminal.app`)**: mjuk inbyggd skalning i punkter (`8..48 pt`, steg `2 pt`) med bevarad fönsterstorlek.
> - **Via SSH till Linux i `Ghostty`**: mjuk inbyggd textzoom via `Cmd++` / `Cmd+-` / `Cmd+0` med direkt `SIGWINCH`-ombrytning.
> - **Via SSH till Linux i `Kitty 0.40+`**: 6 mjuka steg (`1.25x` .. `3x`) via automatiskt detekterad `OSC 66` utan brygga.
> - **Lokalt på Ubuntu Desktop**: inbyggd `pt`-skalning i `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) och `XTerm` (`OSC 50`).
> - **Ren TTY / SSH**: hårdvarustödd VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Installera färdig utgåva (utan kompilering)

Separata inbyggda binärer för **Ubuntu / Linux (x86_64)** och **macOS (Apple Silicon arm64)** finns publicerade under [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-sv-v1.0.4/bible_search-sv-linux-x86_64 -o bible_search-sv
chmod +x bible_search-sv
./bible_search-sv
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-sv-v1.0.4/bible_search-sv-macos-arm64 -o bible_search-sv
chmod +x bible_search-sv
xattr -d com.apple.quarantine bible_search-sv 2>/dev/null || true
./bible_search-sv
```

## Bygg från källkod (Linux & macOS)

Endast en **C++20**-kompilator (`g++` eller `clang++`) samt `make` eller `cmake` (3.16+) krävs.

Med `make`:
```bash
git clone -b lang/sv https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Eller med `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Icke-interaktiv sökning via CLI

```bash
./build/bible_search --search "älskade gud världen"
./build/bible_search --search '"varde ljus"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Köra tester

```bash
make test
```

## Andra språkgrenar (50 språk)

Denna gren `lang/sv` tillhandahåller den svenska versionen med svenskt gränssnitt. Standardgrenen `main` är ryska (`ru`), och övriga språk från `bible50cpp` finns i egna `lang/<code>`-grenar med lokaliserad TUI, lokaliserad `README.md` och separata `lang-<code>-v*`-utgåvor för Linux och macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.4)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
