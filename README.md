# BibleFullSearch — Magyar (Szent Biblia — Károli)

Önálló, interaktív **C++20** terminálos Biblia-olvasó azonnali teljes szövegű kereséssel (**Magyar — Károli-fordítás**).

A teljes Biblia szövege (**66 könyv, 1189 fejezet, 31 065 vers**) a [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/hu`) projektből készült, és **közvetlenül egyetlen bináris fájlba van beágyazva** — nincs szükség külső szövegfájlokra vagy futásidejű könyvtárakra (`ncurses`, `sqlite`, `icu`). Natívan fut **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) és **macOS** (`Terminal.app`, `Ghostty`, `Kitty`) rendszereken.

## Funkciók

- **Teljes beágyazott Biblia**: 66 könyv kánoni sorrendben, azonnali `O(1)` eléréssel bármely fejezethez és vershez.
- **Unicode sortörés**: területi beállítástól független UTF-8 szélességszámítás (`LC_ALL=C`-biztos), behúzott versszámok és élő újratördelés ablakátméretezéskor (`SIGWINCH`).
- **Állandó alsó állapotsor**: folyamatosan mutatja az aktuális könyv számát és nevét, a fejezetet, a legfelső látható verset és a nagyítási szintet.
- **Olvasási pozíció automatikus mentése**: első indításkor az 1. Mózes 1. fejezetét nyitja meg; kilépéskor atomikusan elmenti a könyvet, fejezetet, verspozíciót és betűméretet a `~/.config/biblefullsearch/state_hu.conf` fájlba.
- **Gyors teljes szövegű keresés (BM25)**: aszinkron háttérindexelés (~3 ms indulás), kis- és nagybetű-érzéketlen keresés, pontos idézőjeles kifejezések (`"legyen világosság"`), előtagos keresés (`örök*`) és a találatok kiemelése.

## Billentyűparancsok

| Billentyűparancs | Művelet | Alternatív billentyű (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Következő / előző fejezet (könyvhatárokon át is) | — |
| `Left Shift + →` / `←` | Következő / előző könyv | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Fejezet szövegének görgetése | `j` / `k`, `Space`, egérgörgő |
| `Ctrl + Shift + C` | Ugrás fejezetszámra az aktuális könyvben | `c` |
| `Ctrl + Shift + B` | Könyv választása szám (`1..66`) vagy élő névszűrés alapján | `b` |
| `Ctrl + Shift + F` | Teljes szövegű keresés megnyitása az egész Bibliában | `f` vagy `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Betűméret növelése / csökkentése / alaphelyzet | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (a találatok között) | Ugrás a kiválasztott versre kiemeléssel | — |
| `n` / `N` | Következő / előző keresési találat | `r` (vissza a találatokhoz) |
| `Esc` | Beviteli mező bezárása / kiemelések törlése | — |
| `q` / `Ctrl + Q` | Kilépés és az olvasási pozíció mentése | — |

> **Betűméret-skálázás és termináltámogatás**:
> - **Helyi macOS (`Terminal.app`)**: fokozatmentes natív pontméret-állítás (`8..48 pt`, lépésköz `2 pt`) az ablakméret megőrzésével.
> - **SSH-n keresztül Linuxra `Ghostty`-ban**: sima natív nagyítás a `Cmd++` / `Cmd+-` / `Cmd+0` billentyűkkel, azonnali `SIGWINCH` újratördeléssel.
> - **SSH-n keresztül Linuxra `Kitty 0.40+`-ban**: 6 finom fokozat (`1.25x` .. `3x`) automatikusan felismert `OSC 66` protokollon át.
> - **Helyi Ubuntu Desktop**: natív `pt` méretezés `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) és `XTerm` (`OSC 50`) terminálokban.
> - **Egyszerű TTY / SSH**: hardveres VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Előre lefordított kiadás telepítése (fordítás nélkül)

Külön natív binárisok érhetők el **Ubuntu / Linux (x86_64)** és **macOS (Apple Silicon arm64)** rendszerekre a [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) oldalon.

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-hu-v1.0.0/bible_search-hu-linux-x86_64 -o bible_search-hu
chmod +x bible_search-hu
./bible_search-hu
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-hu-v1.0.0/bible_search-hu-macos-arm64 -o bible_search-hu
chmod +x bible_search-hu
xattr -d com.apple.quarantine bible_search-hu 2>/dev/null || true
./bible_search-hu
```

## Fordítás forráskódból (Linux és macOS)

Mindössze egy **C++20** fordító (`g++` vagy `clang++`), valamint `make` vagy `cmake` (3.16+) szükséges.

A `make` használatával:
```bash
git clone -b lang/hu https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Vagy a `cmake` használatával:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Nem interaktív CLI keresés

```bash
./build/bible_search --search "isten szerette világot"
./build/bible_search --search '"legyen világosság"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Tesztek futtatása

```bash
make test
```

## További nyelvi ágak (50 nyelv)

Ez a `lang/hu` ág a natív magyar kiadást és felületet biztosítja. Az alapértelmezett `main` ág orosz (`ru`), a `bible50cpp` többi nyelve pedig külön `lang/<code>` ágakban érhető el honosított TUI-val, honosított `README.md` fájllal és külön `lang-<code>-v*` kiadásokkal Linuxra és macOS-re.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
