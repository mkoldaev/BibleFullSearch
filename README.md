# BibleFullSearch — Deutsch

Ein eigenständiges, interaktives **C++20**-Terminalprogramm zum Lesen und Durchsuchen der gesamten Bibel (**Deutsch**).

Der vollständige Bibeltext (**66 Bücher, 1191 Kapitel, 31 077 Verse**) wurde aus [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/de`) generiert und **direkt in die ausführbare Datei eingebettet** — ohne externe Textdateien oder Laufzeitbibliotheken (`ncurses`, `sqlite`, `icu`). Läuft nativ auf **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) und **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Funktionen

- **Vollständig eingebetteter Bibeltext**: 66 Bücher mit sofortigem `O(1)`-Zugriff auf jedes Kapitel und jeden Vers.
- **Sauberer Unicode-Wortumbruch**: locale-unabhängige UTF-8-Breitenberechnung (`LC_ALL=C`), eingerückte Versnummern und sofortige Neuberechnung bei Fenstergrößenänderung (`SIGWINCH`).
- **Feste Statuszeile unten**: zeigt stets Buchnummer, Buchnamen, Kapitel, obersten sichtbaren Vers und Zoom-Status an.
- **Automatische Speicherung der Leseposition**: öffnet beim ersten Start 1. Mose Kapitel 1 und speichert Buch, Kapitel, Versposition und Zoom beim Beenden atomar in `~/.config/biblefullsearch/state_de.conf`.
- **Schnelle Volltextsuche (BM25)**: asynchroner Hintergrundindex (~3 ms bis zur Anzeige), Groß-/Kleinschreibung mit Umlauten (`Ä/Ö/Ü`), exakte Phrasen in Anführungszeichen (`"es werde licht"`), Präfixsuche (`ewig*`) und farbige Hervorhebung der Treffer.

## Tastenkombinationen

| Taste | Aktion | Alternative (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Nächstes / vorheriges Kapitel (auch über Buchgrenzen) | — |
| `Left Shift + →` / `←` | Nächstes / vorheriges Buch | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Kapiteltext scrollen | `j` / `k`, `Space`, Mausrad |
| `Ctrl + Shift + C` | Kapitelnummer des aktuellen Buches eingeben | `c` |
| `Ctrl + Shift + B` | Buchnummer (`1..66`) oder Buchnamen mit Live-Filter wählen | `b` |
| `Ctrl + Shift + F` | Volltextsuche in der gesamten Bibel öffnen | `f` oder `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Schriftgröße vergrößern / verkleinern / zurücksetzen | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (in Suchergebnissen) | Zum ausgewählten Vers mit Markierung springen | — |
| `n` / `N` | Nächster / vorheriger Suchtreffer | `r` (zur Trefferliste) |
| `Esc` | Eingabezeile schließen / Markierung entfernen | — |
| `q` / `Ctrl + Q` | Beenden und Leseposition speichern | — |

> **Schriftgrößen-Skalierung & Terminals**:
> - **Lokal auf macOS (`Terminal.app`)**: stufenlose native Punktgröße (`8..48 pt`, Schritt `2 pt`) mit Erhalt der Fenstergröße.
> - **Über SSH auf Linux mit `Ghostty`**: stufenloses Zoomen per `Cmd++` / `Cmd+-` / `Cmd+0` mit sofortigem `SIGWINCH`-Umbruch.
> - **Über SSH auf Linux mit `Kitty 0.40+`**: 6 flüssige Stufen (`1.25x` .. `3x`) über automatisch erkanntes `OSC 66` ohne Bridge.
> - **Lokal auf Ubuntu Desktop**: native `pt`-Anpassung in `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) und `XTerm` (`OSC 50`).
> - **Einfaches TTY / SSH**: Hardware-VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Fertige Releases herunterladen (ohne Kompilieren)

Getrennte native Binärdateien für **Ubuntu / Linux (x86_64)** und **macOS (Apple Silicon arm64)** stehen unter [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) bereit.

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-de-v1.0.0/bible_search-de-linux-x86_64 -o bible_search-de
chmod +x bible_search-de
./bible_search-de
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-de-v1.0.0/bible_search-de-macos-arm64 -o bible_search-de
chmod +x bible_search-de
xattr -d com.apple.quarantine bible_search-de 2>/dev/null || true
./bible_search-de
```

## Aus dem Quellcode bauen (Linux & macOS)

Benötigt wird lediglich ein **C++20**-Compiler (`g++` oder `clang++`) sowie `make` oder `cmake` (3.16+).

Mit `make`:
```bash
git clone -b lang/de https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Oder mit `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Nicht-interaktive CLI-Suche

```bash
./build/bible_search --search "gott welt geliebt"
./build/bible_search --search '"es werde licht"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Tests ausführen

```bash
make test
```

## Weitere Sprach-Branches (50 Sprachen)

Dieser Branch `lang/de` enthält die native deutsche Ausgabe. Der Standard-Branch `main` ist Russisch (`ru`); alle weiteren Sprachen aus `bible50cpp` liegen in eigenen `lang/<code>`-Branches mit lokalisiertem TUI, lokalisiertem `README.md` und eigenen `lang-<code>-v*`-Releases für Linux und macOS.
