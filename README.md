# BibleFullSearch — Română (Dumitru Cornilescu)

Un cititor biblic de terminal interactiv și autonom în **C++20**, cu căutare instantanee în întregul text (**Română — Dumitru Cornilescu**).

Întregul text al Bibliei (**66 cărți, 1189 capitole, 31 375 versete**) este generat din [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/ro`) și **încorporat direct într-un singur executabil** — fără fișiere text externe și fără biblioteci suplimentare de rulare (`ncurses`, `sqlite`, `icu`). Funcționează nativ pe **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) și **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Funcționalități

- **Biblia completă încorporată**: 66 cărți în ordinea canonică standard, cu acces instantaneu `O(1)` la orice capitol și verset.
- **Încadrare inteligentă Unicode**: calcul al lățimii UTF-8 independent de localizare (sigur cu `LC_ALL=C`), indentare suspendată pentru numerele versetelor și reformatare instantanee la redimensionarea ferestrei (`SIGWINCH`).
- **Bară de stare inferioară permanentă**: afișează întotdeauna numărul și numele cărții curente, capitolul, primul verset vizibil și indicatorul de zoom.
- **Salvarea automată a poziției de citire**: deschide Geneza 1 la prima pornire; la ieșire salvează atomic cartea, capitolul, versetul și zoom-ul fontului în `~/.config/biblefullsearch/state_ro.conf`.
- **Căutare rapidă în text integral (BM25)**: indexare asincronă în fundal (~3 ms la pornire), căutare fără diferențiere între majuscule și minuscule cu diacritice românești, expresii exacte între ghilimele (`"să fie lumină"`), căutare după prefix (`vecin*`) și evidențierea rezultatelor atât în listă, cât și în capitol.

## Scurtături de tastatură

| Scurtătură | Acțiune | Alternativă (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Capitolul următor / anterior (trece între cărți) | — |
| `Left Shift + →` / `←` | Cartea următoare / anterioară | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Derulează textul capitolului | `j` / `k`, `Space`, rotița mouse-ului |
| `Ctrl + Shift + C` | Sari la numărul capitolului din cartea curentă | `c` |
| `Ctrl + Shift + B` | Selectează cartea după număr (`1..66`) sau filtru după nume | `b` |
| `Ctrl + Shift + F` | Deschide căutarea în text integral în toată Biblia | `f` sau `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Mărește / micșorează / resetează dimensiunea fontului | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (în rezultatele căutării) | Sari la versetul selectat cu evidențiere | — |
| `n` / `N` | Următorul / anteriorul rezultat al căutării | `r` (înapoi la rezultate) |
| `Esc` | Închide câmpul de introducere / elimină evidențierea | — |
| `q` / `Ctrl + Q` | Ieșire și salvarea poziției de citire | — |

> **Scalarea fontului și suportul pentru terminale**:
> - **Local pe macOS (`Terminal.app`)**: scalare nativă fluidă în puncte (`8..48 pt`, pas de `2 pt`) cu păstrarea dimensiunii ferestrei.
> - **Prin SSH spre Linux în `Ghostty`**: zoom nativ fluid prin `Cmd++` / `Cmd+-` / `Cmd+0` cu reîncadrare instantanee `SIGWINCH`.
> - **Prin SSH spre Linux în `Kitty 0.40+`**: 6 trepte fluide (`1.25x` .. `3x`) prin `OSC 66` detectat automat, fără niciun bridge.
> - **Local pe Ubuntu Desktop**: scalare nativă în `pt` în `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) și `XTerm` (`OSC 50`).
> - **TTY / SSH simplu**: VT100 hardware `DECDHL` (`1x` / `2x` / `2x bold`).

## Instalare versiune precompilată (fără compilare)

Binare native separate pentru **Ubuntu / Linux (x86_64)** și **macOS (Apple Silicon arm64)** sunt publicate în secțiunea [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-ro-v1.0.4/bible_search-ro-linux-x86_64 -o bible_search-ro
chmod +x bible_search-ro
./bible_search-ro
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-ro-v1.0.4/bible_search-ro-macos-arm64 -o bible_search-ro
chmod +x bible_search-ro
xattr -d com.apple.quarantine bible_search-ro 2>/dev/null || true
./bible_search-ro
```

## Compilare din codul sursă (Linux și macOS)

Sunt necesare doar un compilator **C++20** (`g++` sau `clang++`) și `make` sau `cmake` (3.16+).

Folosind `make`:
```bash
git clone -b lang/ro https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Sau folosind `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Căutare CLI neinteractivă

```bash
./build/bible_search --search "iubit dumnezeu lumea"
./build/bible_search --search '"să fie lumină"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Rularea testelor

```bash
make test
```

## Alte ramuri de limbă (50 de limbi)

Această ramură `lang/ro` oferă ediția și interfața nativă în limba română. Ramura implicită `main` este în limba rusă (`ru`), iar celelalte limbi din `bible50cpp` se află în ramuri dedicate `lang/<code>` cu TUI localizat, `README.md` localizat și versiuni separate `lang-<code>-v*` pentru Linux și macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.4)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
