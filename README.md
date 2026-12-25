# BibleFullSearch — தமிழ் (தமிழ் வேதாகமம்)

உடனடி முழு உரைத் தேடலுடன் கூடிய தனித்த ஊடாடும் **C++20** முனைய வேதாகம வாசிப்பான் (**தமிழ் — தமிழ் வேதாகமம்**).

முழு வேதாகம உரையும் (**66 புத்தகங்கள், 1189 அதிகாரங்கள், 31 030 வசனங்கள்**) [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/tam`) இலிருந்து உருவாக்கப்பட்டு **நேரடியாக ஒரே இயங்கக்கூடிய கோப்பில் உட்பொதிக்கப்பட்டுள்ளது** — வெளிப்புற உரைக் கோப்புகளோ கூடுதல் நூலகங்களோ (`ncurses`, `sqlite`, `icu`) தேவையில்லை. **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) மற்றும் **macOS** (`Terminal.app`, `Ghostty`, `Kitty`) ஆகியவற்றில் நேரடியாக இயங்கும்.

## சிறப்பம்சங்கள்

- **உட்பொதிக்கப்பட்ட முழு வேதாகமம்**: நிலையான திருமுறை வரிசையில் 66 புத்தகங்கள்; எந்த அதிகாரத்தையும் வசனத்தையும் உடனடியாக `O(1)` நேரத்தில் அணுகலாம்.
- **Unicode வரி மடக்குதல்**: கணினி மொழி அமைப்பைச் சாராத UTF-8 அகலக் கணக்கீடு (`LC_ALL=C` பாதுகாப்பானது), தமிழ் உயிர்மெய் மற்றும் இணைப்புக் குறியீடுகளுக்கான ஆதரவு, வசன எண் உள்தள்ளல், மற்றும் சாளர அளவு மாறும்போது (`SIGWINCH`) உடனடி மறுஅமைப்பு.
- **நிலையான கீழ் நிலைப் பட்டி**: தற்போதைய புத்தக எண், பெயர், அதிகாரம், மேல் தெரியும் வசனம் மற்றும் எழுத்துரு பெரிதாக்க நிலையை எப்போதும் காட்டும்.
- **வாசிப்பு நிலையைத் தானாகச் சேமித்தல்**: முதல் தொடக்கத்தில் ஆதியாகமம் 1 திறக்கும்; வெளியேறும்போது புத்தகம், அதிகாரம், வசன நிலை மற்றும் எழுத்துரு அளவை `~/.config/biblefullsearch/state_tam.conf` கோப்பில் பாதுகாப்பாகச் சேமிக்கும்.
- **வேகமான முழு உரைத் தேடல் (BM25)**: பின்னணி அட்டவணையிடல் (~3 ms தொடக்கம்), மேற்கோள் குறிகளுக்குள் துல்லியமான சொற்றொடர் தேடல் (`"வெளிச்சம் உண்டாகக்கடவது"`), முன்னொட்டுத் தேடல் (`நித்திய*`), மற்றும் முடிவுகள் பட்டியலிலும் அதிகாரக் காட்சியிலும் பொருத்தங்களை முன்னிலைப்படுத்துதல்.

## விசைப்பலகை குறுக்குவழிகள்

| குறுக்குவழி | செயல் | மாற்று விசை (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | அடுத்த / முந்தைய அதிகாரம் (புத்தக எல்லைகளைத் தாண்டிச் செல்லும்) | — |
| `Left Shift + →` / `←` | அடுத்த / முந்தைய புத்தகம் | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | அதிகார உரையை உருட்டுதல் | `j` / `k`, `Space`, சுட்டிச் சக்கரம் |
| `Ctrl + Shift + C` | தற்போதைய புத்தகத்தில் அதிகார எண்ணிற்குச் செல்லுதல் | `c` |
| `Ctrl + Shift + B` | எண் (`1..66`) அல்லது பெயர் வடிகட்டி மூலம் புத்தகத்திற்குச் செல்லுதல் | `b` |
| `Ctrl + Shift + F` | முழு வேதாகமத்திலும் உரைத் தேடலைத் திறத்தல் | `f` அல்லது `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | எழுத்துரு அளவை அதிகரித்தல் / குறைத்தல் / மீட்டமைத்தல் | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (தேடல் முடிவுகளில்) | தேர்ந்தெடுக்கப்பட்ட வசனத்திற்கு முன்னிலைப்படுத்தலுடன் செல்லுதல் | — |
| `n` / `N` | அடுத்த / முந்தைய தேடல் பொருத்தம் | `r` (முடிவுகளுக்குத் திரும்பு) |
| `Esc` | உள்ளீட்டுப் பெட்டியை மூடு / முன்னிலைப்படுத்தலை நீக்கு | — |
| `q` / `Ctrl + Q` | வாசிப்பு நிலையைச் சேமித்து வெளியேறு | — |

> **எழுத்துரு அளவு மாற்றம் & முனைய ஆதரவு**:
> - **உள்ளூர் macOS (`Terminal.app`)**: சாளர அளவை மாற்றாமல் மென்மையான புள்ளி அளவு மாற்றம் (`8..48 pt`, படி `2 pt`).
> - **`Ghostty` வழியாக Linux-க்கு SSH**: `Cmd++` / `Cmd+-` / `Cmd+0` மூலம் மென்மையான எழுத்துரு பெரிதாக்கம் மற்றும் உடனடி `SIGWINCH` வரி மறுஅமைப்பு.
> - **`Kitty 0.40+` வழியாக Linux-க்கு SSH**: எந்தப் பாலமும் இன்றி தானியங்கி `OSC 66` வழியாக 6 மென்மையான படிகள் (`1.25x` .. `3x`).
> - **உள்ளூர் Ubuntu Desktop**: `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus), மற்றும் `XTerm` (`OSC 50`) ஆகியவற்றில் நேரடி `pt` அளவு மாற்றம்.
> - **சாதாரண TTY / SSH**: வன்பொருள் VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## தயார்நிலை வெளியீட்டை நிறுவுதல் (தொகுப்பு தேவையில்லை)

**Ubuntu / Linux (x86_64)** மற்றும் **macOS (Apple Silicon arm64)** ஆகியவற்றிற்கான தனித்தனி இயங்கக்கூடிய கோப்புகள் [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) பக்கத்தில் வெளியிடப்பட்டுள்ளன.

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-tam-v1.0.0/bible_search-tam-linux-x86_64 -o bible_search-tam
chmod +x bible_search-tam
./bible_search-tam
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-tam-v1.0.0/bible_search-tam-macos-arm64 -o bible_search-tam
chmod +x bible_search-tam
xattr -d com.apple.quarantine bible_search-tam 2>/dev/null || true
./bible_search-tam
```

## மூலக் குறியீட்டிலிருந்து உருவாக்குதல் (Linux & macOS)

**C++20** தொகுப்பி (`g++` அல்லது `clang++`) மற்றும் `make` அல்லது `cmake` (3.16+) மட்டுமே தேவை.

`make` பயன்படுத்தி:
```bash
git clone -b lang/tam https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

அல்லது `cmake` பயன்படுத்தி:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## கட்டளை வரித் தேடல் (CLI)

```bash
./build/bible_search --search "தேவன் உலகத்தில் அன்புகூர்ந்தார்"
./build/bible_search --search '"வெளிச்சம் உண்டாகக்கடவது"'
./build/bible_search --lang-info
./build/bible_search --help
```

## சோதனைகளை இயக்குதல்

```bash
make test
```

## பிற மொழிக் கிளைகள் (50 மொழிகள்)

இந்த `lang/tam` கிளை முழு தமிழ் இடைமுகத்துடன் கூடிய தமிழ் பதிப்பை வழங்குகிறது. இயல்புநிலை `main` கிளை ரஷ்ய மொழிக்கானது (`ru`); `bible50cpp` இல் உள்ள பிற மொழிகள் தனித்தனி `lang/<code>` கிளைகளில் மொழிபெயர்க்கப்பட்ட TUI, `README.md` மற்றும் Linux/macOS-க்கான தனி `lang-<code>-v*` வெளியீடுகளுடன் உள்ளன.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
