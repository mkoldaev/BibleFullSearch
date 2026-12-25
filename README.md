# BibleFullSearch — Hrvatski (Biblija)

Samostalni interaktivni **C++20** terminalski čitač Biblije s trenutnom pretragom punog teksta (**Hrvatski — Biblija**).

Cjeloviti tekst Biblije (**66 knjiga, 1191 poglavlja, 31 334 redaka**) generiran je iz [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/hr`) i **ugrađen izravno u jednu izvršnu datoteku** — bez vanjskih tekstualnih datoteka ili biblioteka u vremenu izvođenja (`ncurses`, `sqlite`, `icu`). Radi izvorno na sustavima **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) i **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Značajke

- **Potpuna ugrađena Biblija**: 66 knjiga u standardnom kanonskom redoslijedu s trenutnim `O(1)` pristupom svakom poglavlju i retku.
- **Unicode prijelom redaka**: izračun UTF-8 širine neovisan o lokalitetu (sigurno s `LC_ALL=C`), uvučeni brojevi redaka i prilagodba u stvarnom vremenu pri promjeni veličine prozora (`SIGWINCH`).
- **Stalna donja statusna traka**: uvijek prikazuje broj i naziv trenutne knjige, poglavlje, gornji vidljivi redak i indikator zuma.
- **Automatsko spremanje položaja čitanja**: pri prvom pokretanju otvara Postanak 1; pri izlazu atomično sprema knjigu, poglavlje, položaj retka i veličinu fonta u `~/.config/biblefullsearch/state_hr.conf`.
- **Brza pretraga punog teksta (BM25)**: asinkrono pozadinsko indeksiranje (~3 ms pri pokretanju), pretraga neosjetljiva na velika i mala slova, točni izrazi u navodnicima (`"neka bude svjetlost"`), pretraga po prefiksu (`vječn*`) i isticanje pogodaka.

## Tipkovni prečaci

| Prečac | Radnja | Zamjenska tipka (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Sljedeće / prethodno poglavlje (prelazi granice knjiga) | — |
| `Left Shift + →` / `←` | Sljedeća / prethodna knjiga | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Pomicanje teksta poglavlja | `j` / `k`, `Space`, kotačić miša |
| `Ctrl + Shift + C` | Idi na broj poglavlja u trenutnoj knjizi | `c` |
| `Ctrl + Shift + B` | Odabir knjige po broju (`1..66`) ili filtriranju naziva uživo | `b` |
| `Ctrl + Shift + F` | Otvori pretragu punog teksta u cijeloj Bibliji | `f` ili `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Povećaj / smanji / vrati veličinu fonta | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (u rezultatima pretrage) | Idi na odabrani redak s isticanjem | — |
| `n` / `N` | Sljedeći / prethodni rezultat pretrage | `r` (povratak na rezultate) |
| `Esc` | Zatvori unos / ukloni isticanja | — |
| `q` / `Ctrl + Q` | Izađi i spremi položaj čitanja | — |

> **Skaliranje fonta i podrška terminala**:
> - **Lokalni macOS (`Terminal.app`)**: glatko izvorno skaliranje veličine u točkama (`8..48 pt`, korak `2 pt`) uz očuvanje dimenzija prozora.
> - **Preko SSH-a na Linux u `Ghostty`**: glatki izvorni zum putem `Cmd++` / `Cmd+-` / `Cmd+0` uz trenutni `SIGWINCH` prijelom.
> - **Preko SSH-a na Linux u `Kitty 0.40+`**: 6 glatkih stupnjeva (`1.25x` .. `3x`) putem automatski prepoznatog `OSC 66`.
> - **Lokalni Ubuntu Desktop**: izvorno `pt` skaliranje u `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) i `XTerm` (`OSC 50`).
> - **Obični TTY / SSH**: hardverski VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Instalacija gotovog izdanja (bez kompiliranja)

Zasebne izvorne izvršne datoteke za **Ubuntu / Linux (x86_64)** i **macOS (Apple Silicon arm64)** objavljene su na stranici [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-hr-v1.0.0/bible_search-hr-linux-x86_64 -o bible_search-hr
chmod +x bible_search-hr
./bible_search-hr
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-hr-v1.0.0/bible_search-hr-macos-arm64 -o bible_search-hr
chmod +x bible_search-hr
xattr -d com.apple.quarantine bible_search-hr 2>/dev/null || true
./bible_search-hr
```

## Izgradnja iz izvornog koda (Linux i macOS)

Potrebni su samo **C++20** prevoditelj (`g++` ili `clang++`) te `make` ili `cmake` (3.16+).

Pomoću `make`:
```bash
git clone -b lang/hr https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Ili pomoću `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Neinteraktivna CLI pretraga

```bash
./build/bible_search --search "bog ljubio svijet"
./build/bible_search --search '"neka bude svjetlost"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Pokretanje testova

```bash
make test
```

## Ostale jezične grane (50 jezika)

Ova grana `lang/hr` pruža izvornu hrvatsku verziju i sučelje. Zadana grana `main` je ruski (`ru`), dok se ostali jezici iz `bible50cpp` nalaze u zasebnim granama `lang/<code>` s lokaliziranim TUI sučeljem, lokaliziranom datotekom `README.md` i odvojenim izdanjima `lang-<code>-v*` za Linux i macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
