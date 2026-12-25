# BibleFullSearch — Nederlands (Statenvertaling)

Een zelfstandige interactieve **C++20**-terminal-Bijbellezer met razendsnelle volledige tekstzoekfunctie (**Nederlands — Statenvertaling**).

De volledige Bijbeltekst (**66 boeken, 1189 hoofdstukken, 31 079 verzen**) is gegenereerd uit [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/du`) en **rechtstreeks in één enkel uitvoerbaar bestand ingebed** — er zijn geen externe tekstbestanden of runtimebibliotheken (`ncurses`, `sqlite`, `icu`) nodig. Werkt natief op **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) en **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Functies

- **Volledig ingebedde Bijbel**: 66 boeken in standaard canonieke volgorde met directe `O(1)`-toegang tot elk hoofdstuk en vers.
- **Unicode-woordafbreking**: locale-onafhankelijke UTF-8-breedteberekening (`LC_ALL=C`-veilig), inspringende versnummers en directe herindeling bij het wijzigen van de venstergrootte (`SIGWINCH`).
- **Vaste statusbalk onderaan**: toont altijd het huidige boeknummer en de naam, het hoofdstuk, het bovenste zichtbare vers en de zoom-indicator.
- **Automatisch opslaan van de leespositie**: opent Genesis 1 bij de eerste start; slaat boek, hoofdstuk, verspositie en lettergrootte bij afsluiten atomisch op in `~/.config/biblefullsearch/state_du.conf`.
- **Snelle volledige tekstzoekfunctie (BM25)**: asynchrone achtergrondindexering (~3 ms opstarttijd), hoofdletterongevoelig zoeken, exacte zinnen tussen aanhalingstekens (`"daar zij licht"`), voorvoegselzoeken (`eeuwig*`) en gemarkeerde resultaten in zowel de resultatenlijst als de hoofdstukweergave.

## Sneltoetsen

| Sneltoets | Actie | Alternatieve toets (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Volgend / vorig hoofdstuk (over boekgrenzen heen) | — |
| `Left Shift + →` / `←` | Volgend / vorig boek | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Blader door de hoofdstuktekst | `j` / `k`, `Space`, muiswiel |
| `Ctrl + Shift + C` | Ga naar hoofdstuknummer in het huidige boek | `c` |
| `Ctrl + Shift + B` | Ga naar boek op nummer (`1..66`) of live naamfilter | `b` |
| `Ctrl + Shift + F` | Open volledige tekstzoekfunctie door de hele Bijbel | `f` of `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Lettergrootte vergroten / verkleinen / herstellen | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (in zoekresultaten) | Ga naar het geselecteerde vers met markering | — |
| `n` / `N` | Volgende / vorige zoektreffer | `r` (terug naar resultaten) |
| `Esc` | Invoerbalk sluiten / markering wissen | — |
| `q` / `Ctrl + Q` | Afsluiten en leespositie opslaan | — |

> **Lettergrootteschaal & terminalondersteuning**:
> - **Lokaal op macOS (`Terminal.app`)**: vloeiende natieve puntgrootteschaal (`8..48 pt`, stap `2 pt`) met behoud van vensterafmetingen.
> - **Via SSH naar Linux in `Ghostty`**: vloeiend natief zoomen met `Cmd++` / `Cmd+-` / `Cmd+0` en directe `SIGWINCH`-herindeling.
> - **Via SSH naar Linux in `Kitty 0.40+`**: 6 vloeiende stappen (`1.25x` .. `3x`) via automatisch gedetecteerde `OSC 66` zonder brug.
> - **Lokaal op Ubuntu Desktop**: natieve `pt`-schaling in `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) en `XTerm` (`OSC 50`).
> - **Gewone TTY / SSH**: hardware-VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Vooraf gebouwde release installeren (zonder compileren)

Afzonderlijke natieve uitvoerbare bestanden voor **Ubuntu / Linux (x86_64)** en **macOS (Apple Silicon arm64)** worden gepubliceerd onder [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-du-v1.0.1/bible_search-du-linux-x86_64 -o bible_search-du
chmod +x bible_search-du
./bible_search-du
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-du-v1.0.1/bible_search-du-macos-arm64 -o bible_search-du
chmod +x bible_search-du
xattr -d com.apple.quarantine bible_search-du 2>/dev/null || true
./bible_search-du
```

## Bouwen vanuit broncode (Linux & macOS)

Alleen een **C++20**-compiler (`g++` of `clang++`) en `make` of `cmake` (3.16+) zijn vereist.

Met `make`:
```bash
git clone -b lang/du https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Of met `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Niet-interactief zoeken via de opdrachtregel (CLI)

```bash
./build/bible_search --search "god wereld lief"
./build/bible_search --search '"daar zij licht"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Tests uitvoeren

```bash
make test
```

## Andere taalbranches (50 talen)

Deze `lang/du`-branch biedt de natieve Nederlandse uitgave en interface. De standaardbranch `main` is Russisch (`ru`), en andere talen uit `bible50cpp` staan in eigen `lang/<code>`-branches met gelokaliseerde TUI, gelokaliseerde `README.md` en afzonderlijke `lang-<code>-v*`-releases voor Linux en macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.1)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.1)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.1)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.1)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.1)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.1)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
