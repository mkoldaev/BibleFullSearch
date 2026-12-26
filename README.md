# BibleFullSearch — Italiano (La Sacra Bibbia Riveduta 1927)

Un lettore biblico da terminale interattivo e autonomo in **C++20** con ricerca full-text istantanea (**Italiano — La Sacra Bibbia Riveduta 1927**).

L'intero testo biblico (**66 libri, 1189 capitoli, 31 102 versetti**) è generato da [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/it`) e **integrato direttamente in un unico eseguibile** — senza file di testo esterni né librerie a runtime (`ncurses`, `sqlite`, `icu`). Funziona nativamente su **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) e **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Funzionalità

- **Bibbia completa integrata**: 66 libri in ordine canonico standard con accesso istantaneo `O(1)` a qualsiasi capitolo e versetto.
- **A capo Unicode accurato**: calcolo della larghezza UTF-8 indipendente dalla locale (`LC_ALL=C` sicuro), rientri sporgenti per i numeri dei versetti e riadattamento immediato al ridimensionamento della finestra (`SIGWINCH`).
- **Barra di stato inferiore fissa**: mostra sempre numero e nome del libro corrente, capitolo, primo versetto visibile e stato dello zoom.
- **Salvataggio automatico della posizione**: apre Genesi 1 al primo avvio; salva atomicamente libro, capitolo, scorrimento e dimensione del font in `~/.config/biblefullsearch/state_it.conf` all'uscita.
- **Ricerca full-text veloce (BM25)**: indicizzazione asincrona in background (~3 ms all'avvio), ricerca insensibile a maiuscole/minuscole, frasi esatte tra virgolette (`"sia la luce"`), prefissi con asterisco (`etern*`) ed evidenziazione delle corrispondenze sia nell'elenco dei risultati sia nel testo del capitolo.

## Scorciatoie da tastiera

| Scorciatoia | Azione | Tasto alternativo (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Capitolo successivo / precedente (attraversa i confini dei libri) | — |
| `Left Shift + →` / `←` | Libro successivo / precedente | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Scorri il testo del capitolo | `j` / `k`, `Space`, rotella del mouse |
| `Ctrl + Shift + C` | Vai al numero di capitolo nel libro corrente | `c` |
| `Ctrl + Shift + B` | Vai al libro per numero (`1..66`) o filtro nome dal vivo | `b` |
| `Ctrl + Shift + F` | Apri la ricerca full-text su tutta la Bibbia | `f` o `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Aumenta / riduci / ripristina dimensione del font | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (nei risultati di ricerca) | Vai al versetto selezionato con evidenziazione | — |
| `n` / `N` | Risultato di ricerca successivo / precedente | `r` (torna ai risultati) |
| `Esc` | Chiudi il riquadro di input / rimuovi evidenziazioni | — |
| `q` / `Ctrl + Q` | Esci e salva la posizione di lettura | — |

> **Ridimensionamento font e supporto terminali**:
> - **macOS locale (`Terminal.app`)**: variazione fluida nativa in punti (`8..48 pt`, passo `2 pt`) preservando le dimensioni della finestra.
> - **Via SSH su Linux con `Ghostty`**: zoom fluido nativo tramite `Cmd++` / `Cmd+-` / `Cmd+0` con ricalcolo istantaneo `SIGWINCH`.
> - **Via SSH su Linux con `Kitty 0.40+`**: 6 livelli fluidi (`1.25x` .. `3x`) tramite `OSC 66` rilevato automaticamente senza bridge.
> - **Ubuntu Desktop locale**: ridimensionamento nativo in `pt` su `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) e `XTerm` (`OSC 50`).
> - **TTY / SSH standard**: VT100 hardware `DECDHL` (`1x` / `2x` / `2x bold`).

## Installazione della release precompilata (senza compilare)

Eseguibili nativi separati per **Ubuntu / Linux (x86_64)** e **macOS (Apple Silicon arm64)** sono pubblicati nella pagina [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-it-v1.0.5/bible_search-it-linux-x86_64 -o bible_search-it
chmod +x bible_search-it
./bible_search-it
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-it-v1.0.5/bible_search-it-macos-arm64 -o bible_search-it
chmod +x bible_search-it
xattr -d com.apple.quarantine bible_search-it 2>/dev/null || true
./bible_search-it
```

## Compilazione dai sorgenti (Linux e macOS)

Sono richiesti soltanto un compilatore **C++20** (`g++` o `clang++`) e `make` oppure `cmake` (3.16+).

Con `make`:
```bash
git clone -b lang/it https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Oppure con `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Ricerca CLI non interattiva

```bash
./build/bible_search --search "iddio amato mondo"
./build/bible_search --search '"sia la luce"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Esecuzione dei test

```bash
make test
```

## Altri branch linguistici (50 lingue)

Questo branch `lang/it` fornisce la build e l'interfaccia nativa in italiano. Il branch predefinito `main` è in russo (`ru`), mentre le altre lingue di `bible50cpp` risiedono in branch dedicati `lang/<code>` con TUI tradotta, `README.md` localizzato e release `lang-<code>-v*` dedicate per Linux e macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.5)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.5)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.5)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.5)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.5)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.5)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.5)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.5)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.5)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.5)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.5)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.5)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.5))
