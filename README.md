# BibleFullSearch — Norsk (Det Norske Bibelselskap 1930)

En frittstående interaktiv **C++20** terminal-bibelleser med umiddelbart fulltekstsøk (**Norsk — Det Norske Bibelselskap 1930**).

Hele bibelteksten (**66 bøker, 1189 kapitler, 31 563 vers**) er generert fra [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/no`) og **innebygd direkte i én enkelt binærfil** — ingen eksterne tekstfiler eller kjøretidsbiblioteker (`ncurses`, `sqlite`, `icu`) kreves. Fungerer nativt på **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) og **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Funksjoner

- **Komplett innebygd Bibel**: 66 bøker i standard kanonisk rekkefølge med umiddelbar `O(1)`-tilgang til ethvert kapittel og vers.
- **Unicode-ordbryting**: lokalitetuavhengig UTF-8-breddeberegning (`LC_ALL=C`-sikker), innrykkede versnummer og umiddelbar ombryting ved endring av vindusstørrelse (`SIGWINCH`).
- **Fast bunnlinje**: viser alltid gjeldende boknummer og boknavn, kapittel, øverste synlige vers og zoom-indikator.
- **Automatisk lagring av leseposisjon**: åpner 1. Mosebok kapittel 1 ved første oppstart; lagrer bok, kapittel, versposisjon og skriftstørrelse atomisk til `~/.config/biblefullsearch/state_no.conf` ved avslutning.
- **Raskt fulltekstsøk (BM25)**: asynkron bakgrunnsindeksering (~3 ms oppstart), søk uavhengig av store/små bokstaver (inkludert `Æ/Ø/Å`), eksakte fraser i anførselstegn (`"det bli lys"`), prefikssøk (`evig*`) og uthevede treff både i resultatlisten og i kapittelvisningen.

## Hurtigtaster

| Tast | Handling | Alternativ tast (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Neste / forrige kapittel (krysser bokgrenser) | — |
| `Left Shift + →` / `←` | Neste / forrige bok | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Bla i kapittelteksten | `j` / `k`, `Space`, mushjul |
| `Ctrl + Shift + C` | Hopp til kapittelnummer i gjeldende bok | `c` |
| `Ctrl + Shift + B` | Velg bok etter nummer (`1..66`) eller navnefilter | `b` |
| `Ctrl + Shift + F` | Åpne fulltekstsøk i hele Bibelen | `f` eller `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Øk / reduser / tilbakestill skriftstørrelse | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (i søkeresultater) | Hopp til valgt vers med utheving | — |
| `n` / `N` | Neste / forrige søketreff | `r` (tilbake til resultatene) |
| `Esc` | Lukk inndatafelt / fjern utheving | — |
| `q` / `Ctrl + Q` | Avslutt og lagre leseposisjon | — |

> **Skriftskalering og terminalstøtte**:
> - **Lokalt på macOS (`Terminal.app`)**: jevn nativ punktstørrelse (`8..48 pt`, trinn `2 pt`) med bevart vindusstørrelse.
> - **Over SSH til Linux i `Ghostty`**: jevn nativ zoom via `Cmd++` / `Cmd+-` / `Cmd+0` med umiddelbar `SIGWINCH`-ombryting.
> - **Over SSH til Linux i `Kitty 0.40+`**: 6 jevne trinn (`1.25x` .. `3x`) via automatisk oppdaget `OSC 66` uten noen bro.
> - **Lokalt på Ubuntu Desktop**: nativ `pt`-skalering i `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) og `XTerm` (`OSC 50`).
> - **Enkel TTY / SSH**: maskinvare-VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Installer ferdig utgivelse (uten kompilering)

Separate native binærfiler for **Ubuntu / Linux (x86_64)** og **macOS (Apple Silicon arm64)** er publisert under [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-no-v1.0.0/bible_search-no-linux-x86_64 -o bible_search-no
chmod +x bible_search-no
./bible_search-no
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-no-v1.0.0/bible_search-no-macos-arm64 -o bible_search-no
chmod +x bible_search-no
xattr -d com.apple.quarantine bible_search-no 2>/dev/null || true
./bible_search-no
```

## Bygg fra kildekode (Linux og macOS)

Kun en **C++20**-kompilator (`g++` eller `clang++`) og `make` eller `cmake` (3.16+) kreves.

Med `make`:
```bash
git clone -b lang/no https://github.com/mkoldaev/BibleFullSearch.git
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

## Ikke-interaktivt CLI-søk

```bash
./build/bible_search --search "gud elsket verden"
./build/bible_search --search '"det bli lys"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Kjøre tester

```bash
make test
```

## Andre språkgrener (50 språk)

Denne grenen `lang/no` inneholder den norske utgaven og grensesnittet. Standardgrenen `main` er russisk (`ru`), og andre språk fra `bible50cpp` finnes i egne `lang/<code>`-grener med lokalisert TUI, lokalisert `README.md` og egne `lang-<code>-v*`-utgivelser for Linux og macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
