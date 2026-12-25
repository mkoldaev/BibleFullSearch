# BibleFullSearch — Lietuvių (Šventasis Raštas)

Savarankiška interaktyvi **C++20** terminalo Biblijos skaityklė su akimirksniu veikiančia pilno teksto paieška (**Lietuvių — Šventasis Raštas**).

Visas Biblijos tekstas (**66 knygos, 1189 skyriai, 31 101 eilutės**) sugeneruotas iš [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/lt`) ir **įterptas tiesiogiai į vieną vykdomąjį failą** — nereikia jokių išorinių tekstinių failų ar papildomų bibliotekų (`ncurses`, `sqlite`, `icu`). Veikia tiesiogiai **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) ir **macOS** (`Terminal.app`, `Ghostty`, `Kitty`) terminaluose.

## Funkcijos

- **Pilna įterpta Biblija**: 66 knygos standartine kanonine tvarka su akimirksniu `O(1)` pasiekiamu bet kuriuo skyriumi ir eilute.
- **Unicode žodžių kėlimas**: nuo sistemos lokalės nepriklausomas UTF-8 pločio skaičiavimas (`LC_ALL=C` saugus), eilučių numerių įtraukos ir momentinis teksto perskaičiavimas keičiant lango dydį (`SIGWINCH`).
- **Nuolatinė apatinė būsenos juosta**: visada rodo esamos knygos numerį ir pavadinimą, skyrių, pirmą matomą eilutę bei šrifto mastelio režimą.
- **Automatinis skaitymo vietos išsaugojimas**: pirmą kartą atveria Pradžios knygos 1 skyrių; išeinant knyga, skyrius, slinkties vieta ir šrifto dydis atomiškai išsaugomi faile `~/.config/biblefullsearch/state_lt.conf`.
- **Greita pilno teksto paieška (BM25)**: asinchroninis indeksavimas fone (~3 ms paleidžiant), raidžių dydžiui nejautri paieška, tikslios frazės kabutėse (`"teatsiranda šviesa"`), priešdėlių paieška (`amžin*`) ir rastų žodžių paryškinimas tiek rezultatų sąraše, tiek skyriaus tekste.

## Spartieji klavišai

| Klavišas | Veiksmas | Atsarginis klavišas (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Kitas / ankstesnis skyrius (pereina per knygų ribas) | — |
| `Left Shift + →` / `←` | Kita / ankstesnė knyga | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Slinkti skyriaus tekstą | `j` / `k`, `Space`, pelės ratukas |
| `Ctrl + Shift + C` | Pereiti prie skyriaus numerio esamoje knygoje | `c` |
| `Ctrl + Shift + B` | Pereiti prie knygos pagal numerį (`1..66`) ar pavadinimo filtrą | `b` |
| `Ctrl + Shift + F` | Atverti pilno teksto paiešką visoje Biblijoje | `f` arba `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Padidinti / sumažinti / atstatyti šrifto dydį | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (paieškos rezultatuose) | Pereiti prie pasirinktos eilutės su paryškinimu | — |
| `n` / `N` | Kitas / ankstesnis paieškos atitikmuo | `r` (grįžti į rezultatus) |
| `Esc` | Uždaryti įvesties lauką / pašalinti paryškinimus | — |
| `q` / `Ctrl + Q` | Išeiti ir išsaugoti skaitymo vietą | — |

> **Šrifto mastelis ir terminalų palaikymas**:
> - **Vietinis macOS (`Terminal.app`)**: sklandus natūralus taškų dydžio keitimas (`8..48 pt`, žingsnis `2 pt`), išlaikant lango ribas.
> - **Per SSH į Linux su `Ghostty`**: sklandus mastelis naudojant `Cmd++` / `Cmd+-` / `Cmd+0` su akimirksniu veikiančiu `SIGWINCH` eilučių perskaičiavimu.
> - **Per SSH į Linux su `Kitty 0.40+`**: 6 sklandūs žingsniai (`1.25x` .. `3x`) per automatiškai aptinkamą `OSC 66` be jokio tilto.
> - **Vietinis Ubuntu darbalaukis**: natūralus `pt` keitimas `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) ir `XTerm` (`OSC 50`) terminaluose.
> - **Paprastas TTY / SSH**: aparatinis VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Paruošto leidimo diegimas (be kompiliavimo)

Atskiri vykdomieji failai **Ubuntu / Linux (x86_64)** ir **macOS (Apple Silicon arm64)** sistemoms publikuojami skyriuje [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-lt-v1.0.0/bible_search-lt-linux-x86_64 -o bible_search-lt
chmod +x bible_search-lt
./bible_search-lt
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-lt-v1.0.0/bible_search-lt-macos-arm64 -o bible_search-lt
chmod +x bible_search-lt
xattr -d com.apple.quarantine bible_search-lt 2>/dev/null || true
./bible_search-lt
```

## Kompiliavimas iš išeities kodo (Linux ir macOS)

Reikalingas tik **C++20** kompiliatorius (`g++` arba `clang++`) ir `make` arba `cmake` (3.16+).

Naudojant `make`:
```bash
git clone -b lang/lt https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Arba naudojant `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Neinteraktyvi CLI paieška

```bash
./build/bible_search --search "dievas pamilo pasaulį"
./build/bible_search --search '"teatsiranda šviesa"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Testų vykdymas

```bash
make test
```

## Kitos kalbų šakos (50 kalbų)

Ši `lang/lt` šaka suteikia lietuvišką programos rinkinį ir sąsają. Numatytoji šaka `main` yra rusiška (`ru`), o kitos `bible50cpp` kalbos pateikiamos atskirose `lang/<code>` šakose su išversta TUI sąsaja, išverstu `README.md` ir atskirais `lang-<code>-v*` leidimais Linux ir macOS sistemoms.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
