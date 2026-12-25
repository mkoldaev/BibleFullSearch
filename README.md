# BibleFullSearch — Suomi (Pyhä Raamattu 1933/38)

Itsenäinen interaktiivinen **C++20**-pääteohjelma Raamatun lukemiseen ja välittömään kokotekstihakuun (**Suomi — Pyhä Raamattu 1933/38**).

Koko Raamatun teksti (**66 kirjaa, 1189 lukua, 31 087 jaetta**) on generoitu projektista [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/fi`) ja **upotettu suoraan yhteen binääritiedostoon** — ulkoisia tekstitiedostoja tai ajonaikaisia kirjastoja (`ncurses`, `sqlite`, `icu`) ei tarvita. Toimii natiivisti ympäristöissä **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) ja **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Ominaisuudet

- **Täysin upotettu Raamattu**: 66 kirjaa kaanonin järjestyksessä välittömällä `O(1)`-pääsyllä mihin tahansa lukuun ja jakeeseen.
- **Unicode-rivitys**: maa-asetuksista riippumaton UTF-8-leveyslaskenta (`LC_ALL=C`-turvallinen), sisennetyt jaenumerot ja välitön uudelleenrivitys ikkunan koon muuttuessa (`SIGWINCH`).
- **Pysyvä alatilarivi**: näyttää aina nykyisen kirjan numeron ja nimen, luvun, ylimmän näkyvän jakeen ja zoomaustason.
- **Automaattinen lukukohdan tallennus**: avaa ensimmäisellä kerralla 1. Mooseksen kirjan 1. luvun; tallentaa lopetettaessa kirjan, luvun, jaekohdan ja fonttikoon atomisesti tiedostoon `~/.config/biblefullsearch/state_fi.conf`.
- **Nopea kokotekstihaku (BM25)**: asynkroninen taustaindeksointi (~3 ms käynnistys), kirjainkoosta riippumaton haku, tarkat lainausmerkkilausekkeet (`"tulkoon valkeus"`), etuliitehaku (`iankaikk*`) ja osumien korostus tuloslistassa sekä lukunäkymässä.

## Pikanäppäimet

| Pikanäppäin | Toiminto | Varänäppäin (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Seuraava / edellinen luku (ylittää kirjojen rajat) | — |
| `Left Shift + →` / `←` | Seuraava / edellinen kirja | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Vieritä luvun tekstiä | `j` / `k`, `Space`, hiiren rulla |
| `Ctrl + Shift + C` | Siirry nykyisen kirjan luvun numeroon | `c` |
| `Ctrl + Shift + B` | Valitse kirja numerolla (`1..66`) tai reaaliaikaisella nimisuodatuksella | `b` |
| `Ctrl + Shift + F` | Avaa kokotekstihaku koko Raamatusta | `f` tai `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Suurenna / pienennä / palauta fonttikoko | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (hakutuloksissa) | Siirry valittuun jakeeseen korostuksilla | — |
| `n` / `N` | Seuraava / edellinen hakutulos | `r` (takaisin tuloksiin) |
| `Esc` | Sulje syötekenttä / poista korostukset | — |
| `q` / `Ctrl + Q` | Lopeta ja tallenna lukukohta | — |

> **Fontin skaalaus ja päätetuki**:
> - **Paikallinen macOS (`Terminal.app`)**: portaaton natiivi pistekoon säätö (`8..48 pt`, askel `2 pt`) ikkunan mitat säilyttäen.
> - **SSH:n yli Linuxiin `Ghostty`-päätteessä**: sulava fontin zoomaus näppäimillä `Cmd++` / `Cmd+-` / `Cmd+0` ja välitön `SIGWINCH`-rivitys.
> - **SSH:n yli Linuxiin `Kitty 0.40+`-päätteessä**: 6 sulavaa askelta (`1.25x` .. `3x`) automaattisesti tunnistetun `OSC 66`:n kautta.
> - **Paikallinen Ubuntu Desktop**: natiivi `pt`-skaalaus päätteissä `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) ja `XTerm` (`OSC 50`).
> - **Tavallinen TTY / SSH**: laitteistopohjainen VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Valmiin julkaisun asennus (ilman kääntämistä)

Erilliset natiivibinäärit järjestelmille **Ubuntu / Linux (x86_64)** ja **macOS (Apple Silicon arm64)** on julkaistu sivulla [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-fi-v1.0.0/bible_search-fi-linux-x86_64 -o bible_search-fi
chmod +x bible_search-fi
./bible_search-fi
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-fi-v1.0.0/bible_search-fi-macos-arm64 -o bible_search-fi
chmod +x bible_search-fi
xattr -d com.apple.quarantine bible_search-fi 2>/dev/null || true
./bible_search-fi
```

## Kääntäminen lähdekoodista (Linux & macOS)

Tarvitaan vain **C++20**-kääntäjä (`g++` tai `clang++`) sekä `make` tai `cmake` (3.16+).

Käyttäen `make`-komentoa:
```bash
git clone -b lang/fi https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Tai käyttäen `cmake`-komentoa:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Ei-interaktiivinen CLI-haku

```bash
./build/bible_search --search "jumala maailmaa rakastanut"
./build/bible_search --search '"tulkoon valkeus"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Testien suorittaminen

```bash
make test
```

## Muut kielihaarat (50 kieltä)

Tämä `lang/fi`-haara tarjoaa suomenkielisen version ja käyttöliittymän. Oletushaara `main` on venäjä (`ru`), ja muut `bible50cpp`-kielet sijaitsevat omissa `lang/<code>`-haaroissaan lokalisoidulla TUI:lla, lokalisoidulla `README.md`-tiedostolla ja erillisillä `lang-<code>-v*`-julkaisuilla Linuxille ja macOS:lle.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
