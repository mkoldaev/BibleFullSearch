# BibleFullSearch — Tagalog / Filipino (Ang Biblia 1905)

Isang nakapag-iisa at interactive na **C++20** terminal Bible reader na may agarang buong-tekstong paghahanap (**Tagalog — Ang Biblia 1905**).

Ang buong teksto ng Biblia (**66 aklat, 1189 kabanata, 31 102 talata**) ay nilikha mula sa [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/tl`) at **direktang nakapaloob sa iisang binary file** — hindi kailangan ng mga panlabas na text file o runtime library (`ncurses`, `sqlite`, `icu`). Gumagana nang direkta sa **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) at **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Mga Tampok

- **Nakapaloob na Buong Biblia**: 66 aklat sa karaniwang kanonikal na pagkakasunod-sunod na may agarang `O(1)` na pagbukas sa anumang kabanata at talata.
- **Unicode Word Wrapping**: pagkalkula ng lapad ng UTF-8 na hindi nakadepende sa locale (`LC_ALL=C` safe), malinis na hanging indent para sa mga numero ng talata, at agarang muling pag-aayos kapag nagbago ang laki ng window (`SIGWINCH`).
- **Permanenteng Status Bar sa Ibaba**: laging ipinapakita ang numero at pangalan ng kasalukuyang aklat, kabanata, unang nakikitang talata, at antas ng zoom.
- **Awtomatikong Pag-save ng Posisyon ng Pagbabasa**: nagbubukas sa Genesis 1 sa unang pagtakbo; awtomatikong sini-save ang aklat, kabanata, posisyon ng talata, at font zoom sa `~/.config/biblefullsearch/state_tl.conf` kapag lumabas.
- **Mabilis na Buong-Tekstong Paghahanap (BM25)**: asynchronous na pag-index sa background (~3 ms pagsisimula), case-insensitive na paghahanap, eksaktong parirala sa loob ng panipi (`"magkaroon ng liwanag"`), prefix wildcard (`liwan*`), at naka-highlight na tugma sa listahan ng resulta at sa teksto ng kabanata.

## Mga Shortcut sa Keyboard

| Shortcut | Gawain | Alternatibong Key (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Susunod / nakaraang kabanata (lumilipat sa katabing aklat) | — |
| `Left Shift + →` / `←` | Susunod / nakaraang aklat | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Mag-scroll sa teksto ng kabanata | `j` / `k`, `Space`, mouse wheel |
| `Ctrl + Shift + C` | Tumalon sa numero ng kabanata sa kasalukuyang aklat | `c` |
| `Ctrl + Shift + B` | Tumalon sa aklat gamit ang numero (`1..66`) o live na pagsala ng pangalan | `b` |
| `Ctrl + Shift + F` | Buksan ang buong-tekstong paghahanap sa buong Biblia | `f` o `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Palakihin / paliitin / i-reset ang laki ng font | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (sa mga resulta ng paghahanap) | Tumalon sa napiling talata na may highlight | — |
| `n` / `N` | Susunod / nakaraang tugma sa paghahanap | `r` (bumalik sa mga resulta) |
| `Esc` | Isara ang prompt / alisin ang mga highlight | — |
| `q` / `Ctrl + Q` | Lumabas at i-save ang posisyon ng pagbabasa | — |

> **Pagpapalaki ng Font at Suporta sa Terminal**:
> - **Lokal na macOS (`Terminal.app`)**: maayos na native point-size scaling (`8..48 pt`, hakbang na `2 pt`) nang hindi nagbabago ang sukat ng window.
> - **Sa pamamagitan ng SSH papuntang Linux sa `Ghostty`**: maayos na font zoom gamit ang `Cmd++` / `Cmd+-` / `Cmd+0` na may agarang `SIGWINCH` reflow.
> - **Sa pamamagitan ng SSH papuntang Linux sa `Kitty 0.40+`**: 6 maayos na hakbang (`1.25x` .. `3x`) gamit ang awtomatikong `OSC 66` nang walang bridge.
> - **Lokal na Ubuntu Desktop**: native `pt` scaling sa `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus), at `XTerm` (`OSC 50`).
> - **Karaniwang TTY / SSH**: hardware VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## I-install ang Handang Release (Walang Compilation)

Magkahiwalay na native binary para sa **Ubuntu / Linux (x86_64)** at **macOS (Apple Silicon arm64)** ang nakalathala sa [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-tl-v1.0.0/bible_search-tl-linux-x86_64 -o bible_search-tl
chmod +x bible_search-tl
./bible_search-tl
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-tl-v1.0.0/bible_search-tl-macos-arm64 -o bible_search-tl
chmod +x bible_search-tl
xattr -d com.apple.quarantine bible_search-tl 2>/dev/null || true
./bible_search-tl
```

## Mag-build Mula sa Source Code (Linux at macOS)

Kailangan lamang ng **C++20** compiler (`g++` o `clang++`) at `make` o `cmake` (3.16+).

Gamit ang `make`:
```bash
git clone -b lang/tl https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

O gamit ang `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Paghahanap sa Command Line (CLI)

```bash
./build/bible_search --search "pagsinta dios sanglibutan"
./build/bible_search --search '"magkaroon ng liwanag"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Pagpapatakbo ng mga Pagsusuri

```bash
make test
```

## Ibang Mga Sangay ng Wika (50 Wika)

Ang sangay na `lang/tl` na ito ay nagbibigay ng katutubong bersyong Tagalog na may lokal na interface. Ang default na sangay na `main` ay Russian (`ru`), at ang iba pang wika mula sa `bible50cpp` ay nasa kani-kaniyang sangay na `lang/<code>` na may lokal na TUI, lokal na `README.md`, at hiwalay na mga release na `lang-<code>-v*` para sa Linux at macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
