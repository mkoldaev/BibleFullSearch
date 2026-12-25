# BibleFullSearch — Čeština (Bible kralická)

Samostatná interaktivní **C++20** terminálová čtečka Bible s bleskovým fulltextovým vyhledáváním (**Čeština — Bible kralická**).

Celý text Bible (**66 knih, 1189 kapitol, 31 080 veršů**) je vygenerován z [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/cs`) a **vestavěn přímo do jediného spustitelného souboru** — nejsou potřeba žádné externí textové soubory ani běhové knihovny (`ncurses`, `sqlite`, `icu`). Funguje nativně na **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) i **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Funkce

- **Kompletní vestavěná Bible**: 66 knih ve standardním kanonickém pořadí s okamžitým přístupem `O(1)` ke každé kapitole a verši.
- **Zalamování slov v Unicode**: výpočet šířky UTF-8 nezávislý na locale (bezpečné při `LC_ALL=C`), předsazená čísla veršů a okamžité přelomení při změně velikosti okna (`SIGWINCH`).
- **Stálý spodní stavový řádek**: vždy zobrazuje číslo a název aktuální knihy, kapitolu, horní viditelný verš a ukazatel zvětšení.
- **Automatické ukládání pozice čtení**: při prvním spuštění otevře Genesis 1; při ukončení atomicky uloží knihu, kapitolu, pozici verše i velikost písma do `~/.config/biblefullsearch/state_cs.conf`.
- **Rychlé fulltextové vyhledávání (BM25)**: asynchronní indexace na pozadí (~3 ms start), vyhledávání bez ohledu na velikost písmen, přesné fráze v uvozovkách (`"buď světlo"`), prefixové vyhledávání (`věčn*`) a zvýraznění shod v seznamu výsledků i v textu kapitoly.

## Klávesové zkratky

| Zkratka | Akce | Alternativní klávesa (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Další / předchozí kapitola (přechází mezi knihami) | — |
| `Left Shift + →` / `←` | Další / předchozí kniha | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Posun textu kapitoly | `j` / `k`, `Space`, kolečko myši |
| `Ctrl + Shift + C` | Přejít na číslo kapitoly v aktuální knize | `c` |
| `Ctrl + Shift + B` | Přejít na knihu podle čísla (`1..66`) nebo živého filtru názvu | `b` |
| `Ctrl + Shift + F` | Otevřít fulltextové vyhledávání v celé Bibli | `f` nebo `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Zvětšit / zmenšit / obnovit velikost písma | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (ve výsledcích hledání) | Přejít na vybraný verš se zvýrazněním | — |
| `n` / `N` | Další / předchozí výsledek hledání | `r` (zpět na výsledky) |
| `Esc` | Zavřít vstupní řádek / zrušit zvýraznění | — |
| `q` / `Ctrl + Q` | Ukončit a uložit pozici čtení | — |

> **Změna velikosti písma a podpora terminálů**:
> - **Lokální macOS (`Terminal.app`)**: plynulá nativní změna velikosti v bodech (`8..48 pt`, krok `2 pt`) se zachováním rozměrů okna.
> - **Přes SSH na Linux v `Ghostty`**: plynulý nativní zoom přes `Cmd++` / `Cmd+-` / `Cmd+0` s okamžitým přelomením přes `SIGWINCH`.
> - **Přes SSH na Linux v `Kitty 0.40+`**: 6 plynulých kroků (`1.25x` .. `3x`) přes automaticky detekovaný `OSC 66` bez pomocného mostu.
> - **Lokální Ubuntu Desktop**: nativní škálování `pt` v `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) a `XTerm` (`OSC 50`).
> - **Prostý TTY / SSH**: hardwarové VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Instalace předkompilovaného vydání (bez kompilace)

Samostatné nativní binární soubory pro **Ubuntu / Linux (x86_64)** a **macOS (Apple Silicon arm64)** jsou zveřejněny v sekci [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-cs-v1.0.0/bible_search-cs-linux-x86_64 -o bible_search-cs
chmod +x bible_search-cs
./bible_search-cs
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-cs-v1.0.0/bible_search-cs-macos-arm64 -o bible_search-cs
chmod +x bible_search-cs
xattr -d com.apple.quarantine bible_search-cs 2>/dev/null || true
./bible_search-cs
```

## Sestavení ze zdrojového kódu (Linux a macOS)

Vyžadován je pouze kompilátor **C++20** (`g++` nebo `clang++`) a `make` nebo `cmake` (3.16+).

Pomocí `make`:
```bash
git clone -b lang/cs https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Nebo pomocí `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Neinteraktivní vyhledávání z příkazové řádky (CLI)

```bash
./build/bible_search --search "bůh miloval svět"
./build/bible_search --search '"buď světlo"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Spuštění testů

```bash
make test
```

## Další jazykové větve (50 jazyků)

Tato větev `lang/cs` poskytuje nativní českou verzi a uživatelské rozhraní. Výchozí větev `main` je ruština (`ru`) a ostatní jazyky z `bible50cpp` žijí ve vlastních větvích `lang/<code>` s lokalizovaným TUI, lokalizovaným `README.md` a samostatnými vydáními `lang-<code>-v*` pro Linux a macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
