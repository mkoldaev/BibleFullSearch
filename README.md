# BibleFullSearch — Eesti (Piibel)

Iseseisev interaktiivne **C++20** terminali Piibli luger kiire täistekstotsinguga (**Eesti — Piibel**).

Kogu Piibli tekst (**66 raamatut, 1189 peatükki, 31 458 salmi**) on genereeritud repositooriumist [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/et`) ning **manustatud otse ühte käivitatavasse faili** — väliseid tekstifaile ega käitusaja teeke (`ncurses`, `sqlite`, `icu`) pole vaja. Töötab loomulikult süsteemides **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) ja **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Funktsioonid

- **Täielik manustatud Piibel**: 66 raamatut kanoonilises järjekorras kohese `O(1)` ligipääsuga igale peatükile ja salmile.
- **Unicode'i sõnamurdmine**: lokaadist sõltumatu UTF-8 laiuse arvutus (`LC_ALL=C` kindel), taandega salminumbrid ja automaatne ümberpaigutus akna suuruse muutmisel (`SIGWINCH`).
- **Püsiv alumine olekuriba**: kuvab alati praeguse raamatu numbri ja nime, peatüki, ülemise nähtava salmi ning suumi taseme.
- **Automaatne lugemisjärje salvestamine**: avab esmakäivitusel 1. Moosese 1. peatüki; väljumisel salvestab raamatu, peatüki, salmi asukoha ja fondi suuruse atomaarselt faili `~/.config/biblefullsearch/state_et.conf`.
- **Kiire täistekstotsing (BM25)**: asünkroonne taustindekseerimine (~3 ms käivitus), tõstutundetu otsing, täpsed fraasid jutumärkides (`"saagu valgus"`), eesliiteotsing (`igave*`) ja vastete esiletõstmine nii tulemuste loendis kui ka peatüki vaates.

## Kiirklahvid

| Kiirklahv | Tegevus | Varuklahv (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Järgmine / eelmine peatükk (ületab raamatute piire) | — |
| `Left Shift + →` / `←` | Järgmine / eelmine raamat | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Keri peatüki teksti | `j` / `k`, `Space`, hiireratas |
| `Ctrl + Shift + C` | Liigu praeguse raamatu peatüki numbrile | `c` |
| `Ctrl + Shift + B` | Vali raamat numbri (`1..66`) või reaalajas nimefiltri järgi | `b` |
| `Ctrl + Shift + F` | Ava täistekstotsing kogu Piiblist | `f` või `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Suurenda / vähenda / lähtesta fondi suurus | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (otsingutulemustes) | Liigu valitud salmile koos esiletõstmisega | — |
| `n` / `N` | Järgmine / eelmine otsingutulemus | `r` (tagasi tulemustesse) |
| `Esc` | Sulge sisestusväli / eemalda esiletõstmised | — |
| `q` / `Ctrl + Q` | Välju ja salvesta lugemisjärg | — |

> **Fondi skaleerimine ja terminalide tugi**:
> - **Kohalik macOS (`Terminal.app`)**: sujuv natiivne punktisuuruse muutmine (`8..48 pt`, samm `2 pt`) akna mõõtmeid säilitades.
> - **Üle SSH Linuxisse rakenduses `Ghostty`**: sujuv fondi suumimine klahvidega `Cmd++` / `Cmd+-` / `Cmd+0` koos kohese `SIGWINCH` ümbermurdmisega.
> - **Üle SSH Linuxisse rakenduses `Kitty 0.40+`**: 6 sujuvat astet (`1.25x` .. `3x`) automaatselt tuvastatud `OSC 66` kaudu.
> - **Kohalik Ubuntu Desktop**: natiivne `pt`-skaleerimine terminalides `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) ja `XTerm` (`OSC 50`).
> - **Tavaline TTY / SSH**: riistvaraline VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Eelkompileeritud väljalaske paigaldamine (ilma kompileerimata)

Eraldi natiivsed binaarfailid süsteemidele **Ubuntu / Linux (x86_64)** ja **macOS (Apple Silicon arm64)** on avaldatud lehel [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-et-v1.0.4/bible_search-et-linux-x86_64 -o bible_search-et
chmod +x bible_search-et
./bible_search-et
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-et-v1.0.4/bible_search-et-macos-arm64 -o bible_search-et
chmod +x bible_search-et
xattr -d com.apple.quarantine bible_search-et 2>/dev/null || true
./bible_search-et
```

## Kompileerimine lähtekoodist (Linux ja macOS)

Vajalik on ainult **C++20** kompilaator (`g++` või `clang++`) ning `make` või `cmake` (3.16+).

Kasutades `make`:
```bash
git clone -b lang/et https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Või kasutades `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Mitteinteraktiivne CLI otsing

```bash
./build/bible_search --search "jumal maailma armastanud"
./build/bible_search --search '"saagu valgus"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Testide käivitamine

```bash
make test
```

## Teised keeleharud (50 keelt)

See `lang/et` haru pakub eestikeelset versiooni ja kasutajaliidest. Vaikeharu `main` on vene keel (`ru`) ning teised `bible50cpp` keeled asuvad eraldi `lang/<code>` harudes koos lokaliseeritud TUI, lokaliseeritud `README.md` faili ja eraldi `lang-<code>-v*` väljalasetega Linuxi ja macOS-i jaoks.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.4)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
