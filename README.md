# BibleFullSearch — Polski (Biblia Gdańska)

Samodzielny interaktywny terminalowy czytnik Biblii w **C++20** z błyskawicznym wyszukiwaniem pełnotekstowym (**Polski — Biblia Gdańska**).

Cały tekst Biblii (**66 ksiąg, 1189 rozdziałów, 62 146 wersetów**) został wygenerowany z [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/pl`) i **wbudowany bezpośrednio w pojedynczy plik wykonywalny** — bez zewnętrznych plików tekstowych i bez dodatkowych bibliotek uruchomieniowych (`ncurses`, `sqlite`, `icu`). Działa natywnie na **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) oraz **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Funkcje

- **Kompletna wbudowana Biblia**: 66 ksiąg w standardowym porządku kanonicznym z natychmiastowym dostępem `O(1)` do każdego rozdziału i wersetu.
- **Zawijanie wierszy Unicode**: niezależne od ustawień regionalnych obliczanie szerokości UTF-8 (bezpieczne przy `LC_ALL=C`), wysunięte numery wersetów i płynne przeliczanie układu przy zmianie rozmiaru okna (`SIGWINCH`).
- **Stały dolny pasek stanu**: zawsze wyświetla numer i nazwę bieżącej księgi, rozdział, górny widoczny werset oraz wskaźnik powiększenia.
- **Automatyczny zapis pozycji czytania**: przy pierwszym uruchomieniu otwiera Księgę Rodzaju, rozdział 1; przy wyjściu atomowo zapisuje księgę, rozdział, werset i rozmiar czcionki do `~/.config/biblefullsearch/state_pl.conf`.
- **Szybkie wyszukiwanie pełnotekstowe (BM25)**: asynchroniczne indeksowanie w tle (~3 ms startu), wyszukiwanie bez rozróżniania wielkości liter z polskimi znakami diakrytycznymi, dokładne frazy w cudzysłowie (`"niech będzie światłość"`), wyszukiwanie prefiksowe (`wieczn*`) oraz podświetlanie dopasowań na liście wyników i w treści rozdziału.

## Skróty klawiszowe

| Skrót | Działanie | Alternatywa (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Następny / poprzedni rozdział (z przejściem między księgami) | — |
| `Left Shift + →` / `←` | Następna / poprzednia księga | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Przewijanie tekstu rozdziału | `j` / `k`, `Space`, kółko myszy |
| `Ctrl + Shift + C` | Przejdź do numeru rozdziału w bieżącej księdze | `c` |
| `Ctrl + Shift + B` | Wybierz księgę po numerze (`1..66`) lub filtruj po nazwie | `b` |
| `Ctrl + Shift + F` | Otwórz wyszukiwanie pełnotekstowe w całej Biblii | `f` lub `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Powiększ / pomniejsz / zresetuj rozmiar czcionki | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (w wynikach wyszukiwania) | Przejdź do wybranego wersetu z podświetleniem | — |
| `n` / `N` | Następny / poprzedni wynik wyszukiwania | `r` (powrót do listy wyników) |
| `Esc` | Zamknij pole wprowadzania / usuń podświetlenie | — |
| `q` / `Ctrl + Q` | Wyjdź i zapisz pozycję czytania | — |

> **Skalowanie czcionki i obsługa terminali**:
> - **Lokalnie na macOS (`Terminal.app`)**: płynna natywna zmiana rozmiaru w punktach (`8..48 pt`, krok `2 pt`) z zachowaniem rozmiaru okna.
> - **Przez SSH na Linux w `Ghostty`**: płynne natywne skalowanie przez `Cmd++` / `Cmd+-` / `Cmd+0` z natychmiastowym przeliczaniem zawijania (`SIGWINCH`).
> - **Przez SSH na Linux w `Kitty 0.40+`**: 6 płynnych stopni (`1.25x` .. `3x`) przez automatycznie wykrywane `OSC 66` bez żadnego mostu.
> - **Lokalnie na Ubuntu Desktop**: natywne skalowanie `pt` w `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) oraz `XTerm` (`OSC 50`).
> - **Zwykły TTY / SSH**: sprzętowe VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Instalacja gotowego wydania (bez kompilacji)

Oddzielne natywne pliki binarne dla **Ubuntu / Linux (x86_64)** i **macOS (Apple Silicon arm64)** są dostępne w zakładce [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-pl-v1.0.0/bible_search-pl-linux-x86_64 -o bible_search-pl
chmod +x bible_search-pl
./bible_search-pl
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-pl-v1.0.0/bible_search-pl-macos-arm64 -o bible_search-pl
chmod +x bible_search-pl
xattr -d com.apple.quarantine bible_search-pl 2>/dev/null || true
./bible_search-pl
```

## Kompilacja ze źródeł (Linux i macOS)

Wymagany jest wyłącznie kompilator **C++20** (`g++` lub `clang++`) oraz `make` lub `cmake` (3.16+).

Za pomocą `make`:
```bash
git clone -b lang/pl https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Lub za pomocą `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Nieinteraktywne wyszukiwanie CLI

```bash
./build/bible_search --search "bóg umiłował świat"
./build/bible_search --search '"niech będzie światłość"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Uruchamianie testów

```bash
make test
```

## Inne gałęzie językowe (50 języków)

Ta gałąź `lang/pl` zawiera natywną polską wersję i interfejs. Domyślna gałąź `main` jest w języku rosyjskim (`ru`), a pozostałe języki z `bible50cpp` znajdują się w osobnych gałęziach `lang/<code>` ze zlokalizowanym TUI, zlokalizowanym `README.md` oraz osobnymi wydaniami `lang-<code>-v*` dla systemów Linux i macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
