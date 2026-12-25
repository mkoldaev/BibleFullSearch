# BibleFullSearch — Afrikaans (Afrikaanse Bybel 1933/1953)

'n Selfstandige interaktiewe **C++20**-terminaal-Bybelleser met blitsvinnige voltekssoektog (**Afrikaans — Afrikaanse Bybel 1933/1953**).

Die volledige Bybelteks (**66 boeke, 1189 hoofstukke, 31 203 verse**) word gegenereer uit [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/af`) en **direk in een uitvoerbare lêer ingebed** — geen eksterne tekslêers of looptydbiblioteke (`ncurses`, `sqlite`, `icu`) word benodig nie. Werk inheems op **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) en **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Kenmerke

- **Volledig ingebedde Bybel**: 66 boeke in standaard kanonieke volgorde met onmiddellike `O(1)`-toegang tot enige hoofstuk en vers.
- **Unicode-woordomvou**: lokaal-onafhanklike UTF-8-breedteberekening (`LC_ALL=C`-veilig), ingespringde versnommers en onmiddellike hervloei wanneer die venster vergroot of verklein word (`SIGWINCH`).
- **Vaste statusbalk onderaan**: vertoon altyd die huidige boeknommer en -naam, hoofstuk, boonste sigbare vers en zoem-aanwyser.
- **Outomatiese stoor van leesposisie**: open Genesis 1 by eerste opstart; stoor boek, hoofstuk, versposisie en lettergrootte atomies na `~/.config/biblefullsearch/state_af.conf` by afsluiting.
- **Vinnige voltekssoektog (BM25)**: asinchrone agtergrondindeksering (~3 ms opstart), hoofletter-onsensitiewe soektog, presiese aanhalingsfrases (`"laat daar lig wees"`), voorvoegsel-soektog (`ewig*`) en gemerkte treffers in sowel die resultaatlys as die hoofstukaansig.

## Sleutelbordkortpaaie

| Kortpad | Aksie | Alternatiewe sleutel (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Volgende / vorige hoofstuk (oor boekgrense heen) | — |
| `Left Shift + →` / `←` | Volgende / vorige boek | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Rol deur hoofstukteks | `j` / `k`, `Space`, muiswiel |
| `Ctrl + Shift + C` | Spring na hoofstuknommer in huidige boek | `c` |
| `Ctrl + Shift + B` | Spring na boek volgens nommer (`1..66`) of lewendige naamfilter | `b` |
| `Ctrl + Shift + F` | Open voltekssoektog deur die hele Bybel | `f` of `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Vergroot / verklein / herstel lettergrootte | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (in soekresultate) | Spring na gekose vers met markering | — |
| `n` / `N` | Volgende / vorige soektreffer | `r` (terug na resultate) |
| `Esc` | Sluit invoerbalk / verwyder markering | — |
| `q` / `Ctrl + Q` | Sluit af en stoor leesposisie | — |

> **Lettergrootte-skalering & terminaalondersteuning**:
> - **Plaaslike macOS (`Terminal.app`)**: gladde inheemse puntgrootteskalering (`8..48 pt`, stap `2 pt`) met behoud van vensterafmetings.
> - **Oor SSH na Linux in `Ghostty`**: gladde inheemse zoem via `Cmd++` / `Cmd+-` / `Cmd+0` met onmiddellike `SIGWINCH`-woordomvou.
> - **Oor SSH na Linux in `Kitty 0.40+`**: 6 gladde stappe (`1.25x` .. `3x`) via outomaties bespeurde `OSC 66` sonder enige brug.
> - **Plaaslike Ubuntu Desktop**: inheemse `pt`-skalering in `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) en `XTerm` (`OSC 50`).
> - **Gewone TTY / SSH**: hardeware-VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Installeer voorafgeboude vrystelling (geen kompilasie)

Afsonderlike inheemse uitvoerbare lêers vir **Ubuntu / Linux (x86_64)** en **macOS (Apple Silicon arm64)** word gepubliseer onder [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-af-v1.0.0/bible_search-af-linux-x86_64 -o bible_search-af
chmod +x bible_search-af
./bible_search-af
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-af-v1.0.0/bible_search-af-macos-arm64 -o bible_search-af
chmod +x bible_search-af
xattr -d com.apple.quarantine bible_search-af 2>/dev/null || true
./bible_search-af
```

## Bou vanaf bronkode (Linux & macOS)

Slegs 'n **C++20**-kompileerder (`g++` of `clang++`) en `make` of `cmake` (3.16+) word benodig.

Met `make`:
```bash
git clone -b lang/af https://github.com/mkoldaev/BibleFullSearch.git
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

## Nie-interaktiewe CLI-soektog

```bash
./build/bible_search --search "god wêreld lief"
./build/bible_search --search '"laat daar lig wees"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Voer toetse uit

```bash
make test
```

## Ander taaltakke (50 tale)

Hierdie `lang/af`-tak bied die inheemse Afrikaanse uitgawe en gebruikerskoppelvlak. Die verstek-tak `main` is Russies (`ru`), en ander tale uit `bible50cpp` woon in afsonderlike `lang/<code>`-takke met gelokaliseerde TUI, gelokaliseerde `README.md` en afsonderlike `lang-<code>-v*`-vrystellings vir Linux en macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
