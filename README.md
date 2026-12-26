# BibleFullSearch — Հայերեն (Աստվածաշունչ)

Ինքնուրույն ինտերակտիվ **C++20** տերմինալային ծրագիր Աստվածաշունչ կարդալու և ակնթարթային ամբողջական տեքստային որոնման համար (**Հայերեն Աստվածաշունչ**):

Աստվածաշնչի ամբողջ տեքստը (**66 գիրք, 1195 գլուխ, 31 544 համար**) գեներացված է [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/hy`) նախագծից և **ներկառուցված է անմիջապես մեկ կատարվող ֆայլի մեջ** — արտաքին տեքստային ֆայլեր կամ լրացուցիչ գրադարաններ (`ncurses`, `sqlite`, `icu`) չեն պահանջվում։ Աշխատում է **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) և **macOS** (`Terminal.app`, `Ghostty`, `Kitty`) համակարգերում։

## Հնարավորություններ

- **Ամբողջական ներկառուցված Աստվածաշունչ**. 66 գիրք ստանդարտ կանոնական հերթականությամբ՝ ցանկացած գլխին և համարին ակնթարթային `O(1)` մուտքով։
- **Unicode բառերի ճշգրիտ տողադարձ**. լոկալից անկախ UTF-8 լայնության հաշվարկ (`LC_ALL=C` անվտանգ), համարների հավասարեցում և տեքստի ակնթարթային վերադասավորում պատուհանի չափը փոխելիս (`SIGWINCH`):
- **Մշտական ստորին կարգավիճակի տող**. միշտ ցուցադրում է ընթացիկ գրքի համարն ու անունը, գլուխը, վերին տեսանելի համարը և տառաչափի ռեժիմը։
- **Ընթերցման դիրքի ավտոմատ պահպանում**. առաջին գործարկման ժամանակ բացվում է Ծննդոց 1-ին գլուխը, իսկ ելքի ժամանակ գիրքը, գլուխը, դիրքը և տառաչափը պահպանվում են `~/.config/biblefullsearch/state_hy.conf` ֆայլում։
- **Արագ ամբողջական տեքստային որոնում (BM25)**. ֆոնային ինդեքսավորում մեկնարկի ժամանակ (~3 մվ), մեծատառ/փոքրատառ անկախ որոնում, ճշգրիտ արտահայտություններ չակերտներում (`"թող լոյս լինի"`), նախածանցային որոնում (`աշխարհ*`) և գտնված բառերի ընդգծում թե՛ արդյունքների ցանկում, թե՛ գլխի տեքստում։

## Ստեղնաշարի կարճ ստեղներ

| Ստեղն | Գործողություն | Այլընտրանքային ստեղն (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Հաջորդ / նախորդ գլուխ (անցում գրքերի միջև) | — |
| `Left Shift + →` / `←` | Հաջորդ / նախորդ գիրք | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Ոլորել գլխի տեքստը | `j` / `k`, `Space`, մկնիկի անիվ |
| `Ctrl + Shift + C` | Անցնել ընթացիկ գրքի նշված գլխին | `c` |
| `Ctrl + Shift + B` | Անցնել գրքին՝ համարով (`1..66`) կամ անվանման զտիչով | `b` |
| `Ctrl + Shift + F` | Բացել ամբողջական տեքստային որոնում Աստվածաշնչում | `f` կամ `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Մեծացնել / փոքրացնել / զրոյացնել տառաչափը | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (որոնման արդյունքներում) | Անցնել ընտրված համարին՝ ընդգծումով | — |
| `n` / `N` | Հաջորդ / նախորդ որոնման համընկնում | `r` (վերադառնալ ցանկին) |
| `Esc` | Փակել մուտքագրման դաշտը / մաքրել ընդգծումը | — |
| `q` / `Ctrl + Q` | Ելք և ընթերցման դիրքի պահպանում | — |

> **Տառաչափի մասշտաբավորում և տերմինալների աջակցություն**:
> - **Տեղական macOS (`Terminal.app`)**. սահուն բնիկ մասշտաբավորում (`8..48 pt`, քայլը՝ `2 pt`)՝ պահպանելով պատուհանի չափերը։
> - **SSH-ով Linux `Ghostty`-ում**. սահուն մասշտաբավորում `Cmd++` / `Cmd+-` / `Cmd+0`-ով՝ `SIGWINCH` ակնթարթային վերադասավորմամբ։
> - **SSH-ով Linux `Kitty 0.40+`-ում**. 6 սահուն քայլ (`1.25x` .. `3x`) ավտոմատ հայտնաբերվող `OSC 66`-ի միջոցով։
> - **Տեղական Ubuntu Desktop**. բնիկ `pt` մասշտաբավորում `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) և `XTerm` (`OSC 50`) տերմինալներում։
> - **Սովորական TTY / SSH**. ապարատային VT100 `DECDHL` (`1x` / `2x` / `2x bold`)։

## Պատրաստի թողարկման տեղադրում (առանց կոմպիլյացիայի)

[Releases](https://github.com/mkoldaev/BibleFullSearch/releases) բաժնում հրապարակված են առանձին բնիկ կատարվող ֆայլեր **Ubuntu / Linux (x86_64)** և **macOS (Apple Silicon arm64)** համակարգերի համար։

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-hy-v1.0.5/bible_search-hy-linux-x86_64 -o bible_search-hy
chmod +x bible_search-hy
./bible_search-hy
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-hy-v1.0.5/bible_search-hy-macos-arm64 -o bible_search-hy
chmod +x bible_search-hy
xattr -d com.apple.quarantine bible_search-hy 2>/dev/null || true
./bible_search-hy
```

## Հավաքում սկզբնաղբյուրից (Linux և macOS)

Պահանջվում է միայն **C++20** կոմպիլյատոր (`g++` կամ `clang++`) և `make` կամ `cmake` (3.16+):

`make`-ի միջոցով՝
```bash
git clone -b lang/hy https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Կամ `cmake`-ի միջոցով՝
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Ոչ ինտերակտիվ CLI որոնում

```bash
./build/bible_search --search "Աստուած սիրեց աշխարհը"
./build/bible_search --search '"թող լոյս լինի"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Թեստերի գործարկում

```bash
make test
```

## Այլ լեզվային ճյուղեր (50 լեզու)

Այս `lang/hy` ճյուղը տրամադրում է հայերեն բնիկ հավաքում և ինտերֆեյս։ Հիմնական `main` ճյուղը ռուսերեն է (`ru`), իսկ `bible50cpp`-ի մյուս լեզուները տեղադրված են առանձին `lang/<code>` ճյուղերում՝ տեղայնացված TUI-ով, տեղայնացված `README.md`-ով և առանձին `lang-<code>-v*` թողարկումներով Linux-ի և macOS-ի համար։

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.5)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.5)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.5)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.5)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.5)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.5)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.5)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.5)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.5)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.5)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.5)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.5)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.5))
