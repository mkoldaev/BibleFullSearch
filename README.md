# BibleFullSearch — Slovenčina (Sväté písmo)

Samostatná interaktívna terminálová čítačka Biblie v **C++20** s okamžitým fulltextovým vyhľadávaním (**Slovenčina — Sväté písmo**).

Celý text Biblie (**66 kníh, 1197 kapitol, 31 711 veršov**) je vygenerovaný z [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/sk`) a **vstavaný priamo do jedného spustiteľného súboru** — bez externých textových súborov alebo behových knižníc (`ncurses`, `sqlite`, `icu`). Funguje natívne na **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) a **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Funkcie

- **Kompletná vstavaná Biblia**: 66 kníh v štandardnom kánonickom poradí s okamžitým `O(1)` prístupom ku každej kapitole a veršu.
- **Zalamovanie slov Unicode**: výpočet šírky UTF-8 nezávislý od lokality (bezpečné pri `LC_ALL=C`), predsadené čísla veršov a plynulé prepočítanie pri zmene veľkosti okna (`SIGWINCH`).
- **Stály spodný stavový riadok**: vždy zobrazuje číslo a názov aktuálnej knihy, kapitolu, prvý viditeľný verš a indikátor zväčšenia.
- **Automatické ukladanie pozície čítania**: pri prvom spustení otvorí Genezis 1; pri ukončení atomicky uloží knihu, kapitolu, pozíciu verša a veľkosť písma do `~/.config/biblefullsearch/state_sk.conf`.
- **Rýchle fulltextové vyhľadávanie (BM25)**: asynchrónne indexovanie na pozadí (~3 ms štart), vyhľadávanie bez ohľadu na veľkosť písmen vrátane slovenskej diakritiky, presné frázy v úvodzovkách (`"buď svetlo"`), prefixové vyhľadávanie (`večn*`) a zvýraznenie zhôd v zozname výsledkov aj v zobrazení kapitoly.

## Klávesové skratky

| Skratka | Akcia | Alternatívny kláves (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Ďalšia / predchádzajúca kapitola (prechádza hranice kníh) | — |
| `Left Shift + →` / `←` | Ďalšia / predchádzajúca kniha | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Posúvanie textu kapitoly | `j` / `k`, `Space`, koliesko myši |
| `Ctrl + Shift + C` | Prejsť na číslo kapitoly v aktuálnej knihe | `c` |
| `Ctrl + Shift + B` | Vybrať knihu podľa čísla (`1..66`) alebo filtra názvu | `b` |
| `Ctrl + Shift + F` | Otvoriť fulltextové vyhľadávanie v celej Biblii | `f` alebo `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Zväčšiť / zmenšiť / obnoviť veľkosť písma | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (vo výsledkoch hľadania) | Prejsť na vybraný verš so zvýraznením | — |
| `n` / `N` | Ďalšia / predchádzajúca zhoda vyhľadávania | `r` (návrat k výsledkom) |
| `Esc` | Zavrieť vstupný riadok / zrušiť zvýraznenie | — |
| `q` / `Ctrl + Q` | Ukončiť a uložiť pozíciu čítania | — |

> **Škálovanie písma a podpora terminálov**:
> - **Lokálne na macOS (`Terminal.app`)**: plynulá natívna zmena veľkosti v bodoch (`8..48 pt`, krok `2 pt`) so zachovaním rozmerov okna.
> - **Cez SSH na Linux v `Ghostty`**: plynulý natívny zoom cez `Cmd++` / `Cmd+-` / `Cmd+0` s okamžitým prepočtom zalamovania (`SIGWINCH`).
> - **Cez SSH na Linux v `Kitty 0.40+`**: 6 plynulých krokov (`1.25x` .. `3x`) cez automaticky rozpoznané `OSC 66` bez akéhokoľvek mosta.
> - **Lokálne na Ubuntu Desktop**: natívne `pt` škálovanie v `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) a `XTerm` (`OSC 50`).
> - **Obyčajný TTY / SSH**: hardvérové VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Inštalácia hotového vydania (bez kompilácie)

Samostatné natívne binárne súbory pre **Ubuntu / Linux (x86_64)** a **macOS (Apple Silicon arm64)** sú zverejnené v sekcii [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-sk-v1.0.4/bible_search-sk-linux-x86_64 -o bible_search-sk
chmod +x bible_search-sk
./bible_search-sk
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-sk-v1.0.4/bible_search-sk-macos-arm64 -o bible_search-sk
chmod +x bible_search-sk
xattr -d com.apple.quarantine bible_search-sk 2>/dev/null || true
./bible_search-sk
```

## Kompilácia zo zdrojového kódu (Linux a macOS)

Potrebný je iba kompilátor **C++20** (`g++` alebo `clang++`) a `make` alebo `cmake` (3.16+).

Pomocou `make`:
```bash
git clone -b lang/sk https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Alebo pomocou `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Neinteraktívne CLI vyhľadávanie

```bash
./build/bible_search --search "boh miloval svet"
./build/bible_search --search '"buď svetlo"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Spustenie testov

```bash
make test
```

## Ďalšie jazykové vetvy (50 jazykov)

Táto vetva `lang/sk` poskytuje natívne slovenské zostavenie a rozhranie. Predvolená vetva `main` je v ruštine (`ru`) a ostatné jazyky z `bible50cpp` sa nachádzajú v samostatných vetvách `lang/<code>` s lokalizovaným TUI, lokalizovaným `README.md` a samostatnými vydaniami `lang-<code>-v*` pre Linux a macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.4)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
