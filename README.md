# BibleFullSearch — አማርኛ (የአማርኛ መጽሐፍ ቅዱስ 1962)

ፈጣን ሙሉ ጽሑፍ ፍለጋ ያለው ራሱን የቻለ መስተጋብራዊ **C++20** የተርሚናል መጽሐፍ ቅዱስ አንባቢ (**አማርኛ — የአማርኛ መጽሐፍ ቅዱስ 1962**).

ሙሉው የመጽሐፍ ቅዱስ ጽሑፍ (**66 መጻሕፍት፣ 1189 ምዕራፎች፣ 30 356 ቁጥሮች**) ከ[mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/am`) የተዘጋጀ ሲሆን **በቀጥታ በአንድ ፕሮግራም ውስጥ ተካቷል** — ምንም ውጫዊ የጽሑፍ ፋይሎች ወይም ተጨማሪ ቤተ-መጻሕፍት (`ncurses`, `sqlite`, `icu`) አያስፈልጉም። በ**Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) እና በ**macOS** (`Terminal.app`, `Ghostty`, `Kitty`) ላይ በቀጥታ ይሰራል።

## ዋና ባህሪያት

- **ሙሉው መጽሐፍ ቅዱስ በውስጡ የተካተተ**: 66 መጻሕፍት በመደበኛ ቀኖናዊ ቅደም ተከተል እና ወደ ማንኛውም ምዕራፍና ቁጥር ፈጣን `O(1)` መድረሻ።
- **የዩኒኮድ (Unicode) መስመር መጠቅለል**: ከሎኬል ነጻ የሆነ የUTF-8 ስፋት ስሌት (`LC_ALL=C` አስተማማኝ)፣ የተስተካከሉ የቁጥር መግቢያዎች እና መስኮቱ ሲቀየር ፈጣን ማስተካከያ (`SIGWINCH`)።
- **ቋሚ የታችኛው ሁኔታ አሞሌ**: የአሁኑን መጽሐፍ ቁጥርና ስም፣ ምዕራፍ፣ የላይኛውን ቁጥር እና የማጉያ ሁኔታ ሁልጊዜ ያሳያል።
- **ራስ-ሰር የንባብ ቦታ ማስቀመጫ**: በመጀመሪያ ሲከፈት ኦሪት ዘፍጥረት ምዕራፍ 1ን ይከፍታል፤ ሲዘጋ መጽሐፍ፣ ምዕራፍ፣ ቁጥር እና የፊደል መጠንን በአስተማማኝ ሁኔታ በ`~/.config/biblefullsearch/state_am.conf` ያስቀምጣል።
- **ፈጣን ሙሉ ጽሑፍ ፍለጋ (BM25)**: ከበስተጀርባ ፈጣን መረጃ ጠቋሚ (~3 ms ጅማሬ)፣ ትክክለኛ ሐረግ ፍለጋ በትምህርተ ጥቅስ (`"ብርሃን ይሁን"`)፣ የቅድመ-ቃል ፍለጋ (`ብርሃ*`) እና በውጤት ዝርዝርም ሆነ በምዕራፍ ውስጥ ድምቀት።

## የቁልፍ ሰሌዳ አቋራጮች

| አቋራጭ | ተግባር | አማራጭ ቁልፍ (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | ቀጣይ / ቀዳሚ ምዕራፍ (የመጽሐፍ ወሰንን ያልፋል) | — |
| `Left Shift + →` / `←` | ቀጣይ / ቀዳሚ መጽሐፍ | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | የምዕራፍ ጽሑፍን አንሸራት | `j` / `k`, `Space`, የመዳፊት ጎማ |
| `Ctrl + Shift + C` | በአሁኑ መጽሐፍ ውስጥ ወደ ምዕራፍ ቁጥር ሂድ | `c` |
| `Ctrl + Shift + B` | በቁጥር (`1..66`) ወይም በቀጥታ ስም ማጣሪያ ወደ መጽሐፍ ሂድ | `b` |
| `Ctrl + Shift + F` | በመላው መጽሐፍ ቅዱስ ውስጥ ሙሉ ጽሑፍ ፍለጋ ክፈት | `f` ወይም `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | የፊደል መጠን አሳድግ / አሳንስ / መልስ | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (በፍለጋ ውጤቶች ውስጥ) | ወደ ተመረጠው ቁጥር ከድምቀት ጋር ሂድ | — |
| `n` / `N` | ቀጣይ / ቀዳሚ የፍለጋ ውጤት | `r` (ወደ ውጤቶች ተመለስ) |
| `Esc` | የግቤት መስመርን ዝጋ / ድምቀትን አጽዳ | — |
| `q` / `Ctrl + Q` | ውጣ እና የንባብ ቦታን አስቀምጥ | — |

> **የፊደል መጠን ማስተካከያ እና የተርሚናል ድጋፍ**:
> - **በአካባቢያዊ macOS (`Terminal.app`)**: ለስላሳ የነጥብ መጠን ማስተካከያ (`8..48 pt`፣ በ`2 pt` እርምጃ) የመስኮት ልኬትን ሳይቀይር።
> - **በSSH ወደ Linux በ`Ghostty`**: በ`Cmd++` / `Cmd+-` / `Cmd+0` ለስላሳ ማጉላት ከፈጣን `SIGWINCH` የመስመር ማስተካከያ ጋር።
> - **በSSH ወደ Linux በ`Kitty 0.40+`**: 6 ለስላሳ ደረጃዎች (`1.25x` .. `3x`) በራስ-ሰር በሚታወቅ `OSC 66` ያለ ምንም ድልድይ።
> - **በአካባቢያዊ Ubuntu Desktop**: ቀጥተኛ `pt` ማስተካከያ በ`GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) እና `XTerm` (`OSC 50`)።
> - **በመደበኛ TTY / SSH**: ሃርድዌር VT100 `DECDHL` (`1x` / `2x` / `2x bold`)።

## ዝግጁ ስሪት መጫን (ያለ ማጠናቀር)

ለ**Ubuntu / Linux (x86_64)** እና ለ**macOS (Apple Silicon arm64)** የተለያዩ ዝግጁ ፕሮግራሞች በ[Releases](https://github.com/mkoldaev/BibleFullSearch/releases) ገጽ ላይ ይገኛሉ።

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-am-v1.0.1/bible_search-am-linux-x86_64 -o bible_search-am
chmod +x bible_search-am
./bible_search-am
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-am-v1.0.1/bible_search-am-macos-arm64 -o bible_search-am
chmod +x bible_search-am
xattr -d com.apple.quarantine bible_search-am 2>/dev/null || true
./bible_search-am
```

## ከምንጭ ኮድ መገንባት (Linux & macOS)

የሚያስፈልገው የ**C++20** አጠናቃሪ (`g++` ወይም `clang++`) እና `make` ወይም `cmake` (3.16+) ብቻ ነው።

በ`make`:
```bash
git clone -b lang/am https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

ወይም በ`cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## ያለ መስተጋብር የትዕዛዝ መስመር (CLI) ፍለጋ

```bash
./build/bible_search --search "እግዚአብሔር ዓለሙን ሕይወት"
./build/bible_search --search '"ብርሃን ይሁን"'
./build/bible_search --lang-info
./build/bible_search --help
```

## ሙከራዎችን ማስኬድ

```bash
make test
```

## ሌሎች የቋንቋ ቅርንጫፎች (50 ቋንቋዎች)

ይህ `lang/am` ቅርንጫፍ የአማርኛ እትምና በይነገጽን ይዟል። ዋናው ቅርንጫፍ `main` ሩሲያኛ (`ru`) ሲሆን ከ`bible50cpp` የተወሰዱ ሌሎች ቋንቋዎች በየራሳቸው `lang/<code>` ቅርንጫፎች ከተተረጎመ TUI፣ `README.md` እና ለLinux እና macOS በተለዩ `lang-<code>-v*` ስሪቶች ይገኛሉ።

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.1)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.1)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.1)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.1)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.1)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.1)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
