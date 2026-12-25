# BibleFullSearch — Қазақша (Киелі Кітап)

Жылдам толық мәтінді іздеуі бар **C++20** тіліндегі автономды интерактивті терминалдық Киелі Кітап оқырманы (**Қазақша — Киелі Кітап**).

Киелі Кітаптың бүкіл мәтіні (**66 кітап, 1189 тарау, 31 062 аят**) [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/kk`) жобасынан генерацияланып, **бір орындалатын файлдың ішіне тікелей енгізілген** — сыртқы мәтін файлдары немесе қосымша кітапханалар (`ncurses`, `sqlite`, `icu`) қажет емес. **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) және **macOS** (`Terminal.app`, `Ghostty`, `Kitty`) терминалдарында тікелей жұмыс істейді.

## Мүмкіндіктер

- **Толық енгізілген Киелі Кітап**: стандартты канондық ретпен 66 кітап және кез келген тарау мен аятқа лезде `O(1)` қолжетімділік.
- **Unicode сөз тасымалдау**: жүйе локаліне тәуелсіз UTF-8 енін есептеу (`LC_ALL=C` қауіпсіз), аят нөмірлерін туралау және терезе өлшемі өзгергенде (`SIGWINCH`) мәтінді лезде қайта құру.
- **Тұрақты төменгі күй жолы**: ағымдағы кітап нөмірі мен атауын, тарауды, жоғарғы көрінетін аятты және масштабтау күйін үнемі көрсетеді.
- **Оқу орнын автоматты сақтау**: бірінші іске қосылғанда Жаратылыстың басталуы 1-тарауы ашылады; шыққан кезде кітап, тарау, орын және қаріп өлшемі `~/.config/biblefullsearch/state_kk.conf` файлына атомарлы сақталады.
- **Жылдам толық мәтінді іздеу (BM25)**: іске қосылғанда фондық асинхронды индекстеу (~3 мс), регистрге тәуелсіз іздеу, тырнақшадағы нақты сөз тіркестері (`"жарық пайда болсын"`), префикстік іздеу (`мәңгі*`) және табылған сөздерді нәтижелер тізімінде де, тарау мәтінінде де ерекшелеп көрсету.

## Перне тіркесімдері

| Тіркесім | Әрекет | Балама перне (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Келесі / алдыңғы тарау (кітаптар арасында өтеді) | — |
| `Left Shift + →` / `←` | Келесі / алдыңғы кітап | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Тарау мәтінін айналдыру | `j` / `k`, `Space`, тінтуір дөңгелегі |
| `Ctrl + Shift + C` | Ағымдағы кітаптың тарау нөміріне өту | `c` |
| `Ctrl + Shift + B` | Кітапқа нөмір (`1..66`) немесе тікелей атау сүзгісімен өту | `b` |
| `Ctrl + Shift + F` | Бүкіл Киелі Кітап бойынша іздеуді ашу | `f` немесе `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Қаріп өлшемін үлкейту / кішірейту / қалпына келтіру | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (іздеу нәтижелерінде) | Таңдалған аятқа ерекшелеумен өту | — |
| `n` / `N` | Келесі / алдыңғы іздеу нәтижесі | `r` (нәтижелерге оралу) |
| `Esc` | Енгізу өрісін жабу / ерекшелеуді тазалау | — |
| `q` / `Ctrl + Q` | Оқу орнын сақтап шығу | — |

> **Қаріпті масштабтау және терминалдарды қолдау**:
> - **Жергілікті macOS (`Terminal.app`)**: терезе шекарасын сақтай отырып нақты `pt` өлшемін бірқалыпты өзгерту (`8..48 pt`, қадам `2 pt`).
> - **SSH арқылы Linux `Ghostty`-де**: `Cmd++` / `Cmd+-` / `Cmd+0` арқылы бірқалыпты масштабтау және `SIGWINCH` лезде қайта тасымалдау.
> - **SSH арқылы Linux `Kitty 0.40+`-те**: көпірсіз автоматты анықталатын `OSC 66` арқылы 6 бірқалыпты қадам (`1.25x` .. `3x`).
> - **Жергілікті Ubuntu Desktop**: `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) және `XTerm` (`OSC 50`) терминалдарында нативті `pt` масштабтау.
> - **Қарапайым TTY / SSH**: аппараттық VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Дайын релизді орнату (құрастырусыз)

**Ubuntu / Linux (x86_64)** және **macOS (Apple Silicon arm64)** үшін жеке нативті орындалатын файлдар [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) бөлімінде жарияланған.

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-kk-v1.0.0/bible_search-kk-linux-x86_64 -o bible_search-kk
chmod +x bible_search-kk
./bible_search-kk
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-kk-v1.0.0/bible_search-kk-macos-arm64 -o bible_search-kk
chmod +x bible_search-kk
xattr -d com.apple.quarantine bible_search-kk 2>/dev/null || true
./bible_search-kk
```

## Бастапқы кодтан құрастыру (Linux және macOS)

Тек **C++20** компиляторы (`g++` немесе `clang++`) және `make` не `cmake` (3.16+) қажет.

`make` арқылы:
```bash
git clone -b lang/kk https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Немесе `cmake` арқылы:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Интерактивті емес CLI іздеу

```bash
./build/bible_search --search "құдай адамзатты мәңгілік"
./build/bible_search --search '"жарық пайда болсын"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Тесттерді іске қосу

```bash
make test
```

## Басқа тілдік тармақтар (50 тіл)

Бұл `lang/kk` тармағы қазақша нативті құрастыру мен интерфейсті ұсынады. Әдепкі `main` тармағы орысша (`ru`), ал `bible50cpp` жобасының қалған тілдері жергіліктендірілген TUI, жергіліктендірілген `README.md` және Linux пен macOS үшін жеке `lang-<code>-v*` релиздері бар `lang/<code>` тармақтарында орналасқан.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
