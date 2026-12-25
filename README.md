# BibleFullSearch — Íslenska (Biblían)

Sjálfstæður gagnvirkur **C++20** biblíulesari fyrir skjáhermi með leiftursnaggri heildartextaleit (**Íslenska — Biblían**).

Allur texti Biblíunnar (**66 bækur, 1189 kaflar, 31 108 vers**) er unninn úr [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/is`) og **innbyggður beint í eina keyrsluskrá** — engar ytri textaskrár né utanaðkomandi forritasöfn (`ncurses`, `sqlite`, `icu`) eru nauðsynleg. Virkar beint á **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) og **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Eiginleikar

- **Innbyggð Biblía í heild sinni**: 66 bækur í hefðbundinni kanónískri röð með augnabliks `O(1)` aðgangi að hverjum kafla og versi.
- **Unicode orðaskipting**: óháð svæðisstillingum kerfisins (`LC_ALL=C` öruggt), hangandi inndráttur fyrir versnúmer og samstundis endurröðun við breytingu á gluggastærð (`SIGWINCH`).
- **Föst neðri stöðustika**: sýnir alltaf bókarnúmer og bókarheiti, kafla, efsta sýnilega vers og leturstækkunarham.
- **Sjálfvirk vistun lestrarstöðu**: opnar 1. Mósebók 1 við fyrstu keyrslu; vistar bók, kafla, staðsetningu og leturstærð örugglega í `~/.config/biblefullsearch/state_is.conf` við lokun.
- **Hröð heildartextaleit (BM25)**: ósamstillt bakgrunnsflokkun (~3 ms ræsing), hástafaóháð leit, nákvæm orðasambönd í gæsalöppum (`"verði ljós"`), forskeytisleit (`eilíf*`) og auðkenning fundinna orða bæði í niðurstöðulista og kaflatexta.

## Flýtilyklar

| Flýtilykill | Aðgerð | Varalykill (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Næsti / fyrri kafli (fer yfir bókamörk) | — |
| `Left Shift + →` / `←` | Næsta / fyrri bók | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Skruna kaflatexta | `j` / `k`, `Space`, músarhjól |
| `Ctrl + Shift + C` | Fara á kaflanúmer í núverandi bók | `c` |
| `Ctrl + Shift + B` | Fara í bók eftir númeri (`1..66`) eða síuðu heiti | `b` |
| `Ctrl + Shift + F` | Opna heildartextaleit um alla Biblíuna | `f` eða `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Stækka / minnka / endurstilla leturstærð | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (í leitarniðurstöðum) | Hoppa í valið vers með auðkenningu | — |
| `n` / `N` | Næsta / fyrri leitarniðurstaða | `r` (aftur í niðurstöður) |
| `Esc` | Loka innsláttarglugga / hreinsa auðkenningu | — |
| `q` / `Ctrl + Q` | Hætta og vista lestrarstöðu | — |

> **Leturstækkun og stuðningur við skjáherma**:
> - **Staðbundið á macOS (`Terminal.app`)**: mjúk upprunaleg punktastækkun (`8..48 pt`, skref `2 pt`) sem heldur gluggastærð.
> - **Yfir SSH á Linux í `Ghostty`**: mjúk leturstækkun með `Cmd++` / `Cmd+-` / `Cmd+0` og tafarlausu `SIGWINCH` orðabroti.
> - **Yfir SSH á Linux í `Kitty 0.40+`**: 6 mjúk þrep (`1.25x` .. `3x`) með sjálfvirkri `OSC 66` greiningu án brúar.
> - **Staðbundið Ubuntu skrifborð**: upprunaleg `pt` stækkun í `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) og `XTerm` (`OSC 50`).
> - **Einfaldur TTY / SSH**: vélbúnaðar VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Setja upp tilbúna útgáfu (án þýðingar)

Aðskildar keyrsluskrár fyrir **Ubuntu / Linux (x86_64)** og **macOS (Apple Silicon arm64)** eru gefnar út undir [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-is-v1.0.0/bible_search-is-linux-x86_64 -o bible_search-is
chmod +x bible_search-is
./bible_search-is
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-is-v1.0.0/bible_search-is-macos-arm64 -o bible_search-is
chmod +x bible_search-is
xattr -d com.apple.quarantine bible_search-is 2>/dev/null || true
./bible_search-is
```

## Þýða úr frumkóða (Linux og macOS)

Aðeins er þörf á **C++20** þýðanda (`g++` eða `clang++`) og `make` eða `cmake` (3.16+).

Með `make`:
```bash
git clone -b lang/is https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Eða með `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Ógagnvirk CLI-leit

```bash
./build/bible_search --search "elskaði guð heiminn"
./build/bible_search --search '"verði ljós"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Keyra prófanir

```bash
make test
```

## Aðrar tungumálagreinar (50 tungumál)

Þessi `lang/is` grein býður upp á íslenska útgáfu og viðmót. Sjálfgefna greinin `main` er á rússnesku (`ru`), og önnur tungumál úr `bible50cpp` eru í sérstökum `lang/<code>` greinum með þýddu TUI, þýddu `README.md` og aðskildum `lang-<code>-v*` útgáfum fyrir Linux og macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
