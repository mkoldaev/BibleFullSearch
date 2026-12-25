# BibleFullSearch — Dansk (Dansk Bibel 1931/1907)

En selvstændig interaktiv **C++20**-terminal-Bibellæser med lynhurtig fuldtekstsøgning (**Dansk — Dansk Bibel 1931/1907**).

Hele Bibelens tekst (**66 bøger, 1189 kapitler, 31 102 vers**) er genereret fra [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/da`) og **indlejret direkte i én enkelt binær fil** — ingen eksterne tekstfiler eller køretidsbiblioteker (`ncurses`, `sqlite`, `icu`) er nødvendige. Virker nativt på **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) og **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Funktioner

- **Fuldt indlejret Bibel**: 66 bøger i standard kanonisk rækkefølge med øjeblikkelig `O(1)`-adgang til ethvert kapitel og vers.
- **Unicode-ordombrydning**: lokalitets-uafhængig UTF-8-breddeberegning (`LC_ALL=C`-sikker), hængende versnumre og øjeblikkelig ombrydning ved ændring af vinduesstørrelse (`SIGWINCH`).
- **Fast statuslinje i bunden**: viser altid aktuelt bognummer og navn, kapitel, øverste synlige vers og zoom-indikator.
- **Automatisk lagring af læseposition**: åbner 1. Mosebog kapitel 1 ved første opstart; gemmer bog, kapitel, versposition og skriftstørrelse atomart i `~/.config/biblefullsearch/state_da.conf` ved afslutning.
- **Hurtig fuldtekstsøgning (BM25)**: asynkron baggrundsindeksering (~3 ms opstart), søgning uden forskel på store og små bogstaver, nøjagtige fraser i anførselstegn (`"der blive lys"`), præfikssøgning (`evig*`) og fremhævede træffere i både resultatlisten og kapitelvisningen.

## Tastaturgenveje

| Genvej | Handling | Alternativ tast (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Næste / forrige kapitel (krydser boggrænser) | — |
| `Left Shift + →` / `←` | Næste / forrige bog | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Rul gennem kapitelteksten | `j` / `k`, `Space`, musehjul |
| `Ctrl + Shift + C` | Gå til kapitelnummer i den aktuelle bog | `c` |
| `Ctrl + Shift + B` | Gå til bog efter nummer (`1..66`) eller direkte navnefilter | `b` |
| `Ctrl + Shift + F` | Åbn fuldtekstsøgning i hele Bibelen | `f` eller `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Forstør / formindsk / nulstil skriftstørrelse | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (i søgeresultater) | Gå til valgt vers med fremhævning | — |
| `n` / `N` | Næste / forrige søgeresultat | `r` (tilbage til resultater) |
| `Esc` | Luk indtastningsfelt / fjern fremhævning | — |
| `q` / `Ctrl + Q` | Afslut og gem læseposition | — |

> **Skriftstørrelsesskalering og terminalunderstøttelse**:
> - **Lokal macOS (`Terminal.app`)**: jævn nativ punktstørrelsesskalering (`8..48 pt`, trin `2 pt`) med bevarelse af vinduesstørrelsen.
> - **Over SSH til Linux i `Ghostty`**: jævn nativ zoom via `Cmd++` / `Cmd+-` / `Cmd+0` med øjeblikkelig `SIGWINCH`-ombrydning.
> - **Over SSH til Linux i `Kitty 0.40+`**: 6 jævne trin (`1.25x` .. `3x`) via automatisk registreret `OSC 66` uden bro.
> - **Lokal Ubuntu Desktop**: nativ `pt`-skalering i `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) og `XTerm` (`OSC 50`).
> - **Almindelig TTY / SSH**: hardware-VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Installér færdigbygget udgivelse (uden kompilering)

Separate native binærfiler til **Ubuntu / Linux (x86_64)** og **macOS (Apple Silicon arm64)** er udgivet under [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-da-v1.0.0/bible_search-da-linux-x86_64 -o bible_search-da
chmod +x bible_search-da
./bible_search-da
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-da-v1.0.0/bible_search-da-macos-arm64 -o bible_search-da
chmod +x bible_search-da
xattr -d com.apple.quarantine bible_search-da 2>/dev/null || true
./bible_search-da
```

## Byg fra kildekode (Linux og macOS)

Kun en **C++20**-kompiler (`g++` eller `clang++`) samt `make` eller `cmake` (3.16+) er påkrævet.

Med `make`:
```bash
git clone -b lang/da https://github.com/mkoldaev/BibleFullSearch.git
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

## Ikke-interaktiv CLI-søgning

```bash
./build/bible_search --search "gud elskede verden"
./build/bible_search --search '"der blive lys"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Kørsel af tests

```bash
make test
```

## Andre sproggrene (50 sprog)

Denne `lang/da`-gren leverer den native danske udgave og brugergrænseflade. Standardgrenen `main` er russisk (`ru`), og øvrige sprog fra `bible50cpp` findes i dedikerede `lang/<code>`-grene med lokaliseret TUI, lokaliseret `README.md` og separate `lang-<code>-v*`-udgivelser til Linux og macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
