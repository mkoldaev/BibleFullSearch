# BibleFullSearch — Español (Reina-Valera)

Un lector bíblico interactivo e independiente en **C++20** para terminal con búsqueda instantánea de texto completo (**Español — Reina-Valera**).

Todo el texto bíblico (**66 libros, 1191 capítulos, 31 056 versículos**) se genera desde [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/es`) y se **integra directamente en un único binario** — sin archivos de texto externos ni bibliotecas en tiempo de ejecución (`ncurses`, `sqlite`, `icu`). Funciona de forma nativa en **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) y **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Características

- **Biblia completa integrada**: 66 libros en orden canónico estándar con acceso instantáneo `O(1)` a cualquier capítulo y versículo.
- **Ajuste de líneas Unicode**: cálculo de ancho UTF-8 independiente de la configuración regional (seguro con `LC_ALL=C`), sangría francesa para números de versículo y reajuste en vivo al redimensionar la ventana (`SIGWINCH`).
- **Barra de estado inferior persistente**: muestra siempre el número y nombre del libro actual, el capítulo, el primer versículo visible y el indicador de zoom.
- **Guardado automático de la posición de lectura**: abre Génesis 1 en el primer inicio; guarda de forma atómica el libro, el capítulo, el desplazamiento de versículo y el tamaño de fuente en `~/.config/biblefullsearch/state_es.conf` al salir.
- **Búsqueda rápida de texto completo (BM25)**: indexación asíncrona en segundo plano (~3 ms al arrancar), insensible a mayúsculas y minúsculas, frases exactas entre comillas (`"sea la luz"`), comodines de prefijo (`etern*`) y coincidencias resaltadas tanto en la lista de resultados como en la vista del capítulo.

## Atajos de teclado

| Atajo | Acción | Tecla alternativa (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Capítulo siguiente / anterior (cruza los límites entre libros) | — |
| `Left Shift + →` / `←` | Libro siguiente / anterior | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Desplazar el texto del capítulo | `j` / `k`, `Space`, rueda del ratón |
| `Ctrl + Shift + C` | Ir al número de capítulo en el libro actual | `c` |
| `Ctrl + Shift + B` | Ir al libro por número (`1..66`) o filtro de nombre en vivo | `b` |
| `Ctrl + Shift + F` | Abrir búsqueda de texto completo en toda la Biblia | `f` o `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Aumentar / reducir / restablecer tamaño de fuente | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (en resultados de búsqueda) | Ir al versículo seleccionado con resaltado | — |
| `n` / `N` | Coincidencia siguiente / anterior | `r` (volver a resultados) |
| `Esc` | Cerrar línea de entrada / limpiar resaltado | — |
| `q` / `Ctrl + Q` | Salir y guardar la posición de lectura | — |

> **Escalado de fuente y compatibilidad con terminales**:
> - **macOS local (`Terminal.app`)**: escalado nativo fluido en puntos (`8..48 pt`, paso de `2 pt`) conservando las dimensiones de la ventana.
> - **Por SSH a Linux en `Ghostty`**: zoom nativo fluido mediante `Cmd++` / `Cmd+-` / `Cmd+0` con reajuste instantáneo por `SIGWINCH`.
> - **Por SSH a Linux en `Kitty 0.40+`**: 6 niveles fluidos (`1.25x` .. `3x`) mediante `OSC 66` detectado automáticamente sin puentes externos.
> - **Ubuntu Desktop local**: escalado nativo en `pt` en `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) y `XTerm` (`OSC 50`).
> - **TTY / SSH estándar**: VT100 `DECDHL` por hardware (`1x` / `2x` / `2x bold`).

## Instalar versión precompilada (sin compilar)

Se publican binarios nativos independientes para **Ubuntu / Linux (x86_64)** y **macOS (Apple Silicon arm64)** en [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-es-v1.0.1/bible_search-es-linux-x86_64 -o bible_search-es
chmod +x bible_search-es
./bible_search-es
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-es-v1.0.1/bible_search-es-macos-arm64 -o bible_search-es
chmod +x bible_search-es
xattr -d com.apple.quarantine bible_search-es 2>/dev/null || true
./bible_search-es
```

## Compilar desde el código fuente (Linux y macOS)

Solo se requiere un compilador **C++20** (`g++` o `clang++`) y `make` o `cmake` (3.16+).

Con `make`:
```bash
git clone -b lang/es https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

O con `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Búsqueda CLI no interactiva

```bash
./build/bible_search --search "dios amó mundo"
./build/bible_search --search '"sea la luz"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Ejecutar pruebas

```bash
make test
```

## Otras ramas de idioma (50 idiomas)

Esta rama `lang/es` ofrece la compilación e interfaz nativa en español. La rama predeterminada `main` es ruso (`ru`), y los demás idiomas de `bible50cpp` viven en ramas dedicadas `lang/<code>` con TUI localizada, `README.md` localizado y lanzamientos `lang-<code>-v*` independientes para Linux y macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.1)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
