# BibleFullSearch — Deutsch

Ein eigenständiges, interaktives **C++20**-Terminalprogramm zum Lesen und Durchsuchen der gesamten Bibel (**Deutsch**).

Der vollständige Bibeltext (**66 Bücher, 1189 Kapitel, 31 077 Verse**) wurde aus [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/de`) generiert und **direkt in die ausführbare Datei eingebettet** — ohne externe Textdateien oder Laufzeitbibliotheken (`ncurses`, `sqlite`, `icu`). Läuft nativ auf **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) und **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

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
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-de-v1.0.5/bible_search-de-linux-x86_64 -o bible_search-de
chmod +x bible_search-de
./bible_search-de
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-de-v1.0.5/bible_search-de-macos-arm64 -o bible_search-de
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

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.5)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.5)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.5)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.5)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.5)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.5)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.5)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.5)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.5)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.5)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.5)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.5)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.5))
