# BibleFullSearch — हिन्दी (पवित्र बाइबिल)

**C++20** में लिखा गया एक स्वतंत्र इंटरैक्टिव टर्मिनल बाइबिल रीडर जिसमें त्वरित पूर्ण-पाठ खोज की सुविधा है (**हिन्दी — पवित्र बाइबिल**)।

पूरी बाइबिल का पाठ (**66 पुस्तकें, 1189 अध्याय, 31 066 पद**) [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/hin`) से तैयार किया गया है और **सीधे एकल बाइनरी फ़ाइल में एम्बेड किया गया है** — किसी बाहरी पाठ फ़ाइल या रनटाइम लाइब्रेरी (`ncurses`, `sqlite`, `icu`) की आवश्यकता नहीं है। यह **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) और **macOS** (`Terminal.app`, `Ghostty`, `Kitty`) पर सीधे काम करता है।

## विशेषताएँ

- **पूर्ण एम्बेडेड बाइबिल**: मानक क्रम में 66 पुस्तकें, किसी भी अध्याय और पद तक त्वरित `O(1)` पहुँच के साथ।
- **यूनिकोड वर्ड रैपिंग**: लोकेल-स्वतंत्र UTF-8 चौड़ाई गणना (`LC_ALL=C` सुरक्षित), पद संख्याओं का संरेखण, और विंडो का आकार बदलने (`SIGWINCH`) पर तत्काल पुनः संयोजन।
- **स्थायी निचली स्टेटस बार**: हमेशा वर्तमान पुस्तक संख्या और नाम, अध्याय, शीर्ष दृश्यमान पद और ज़ूम स्तर दिखाती है।
- **स्वचालित पठन स्थिति सहेजना**: पहली बार उत्पत्ति 1 खुलता है; बाहर निकलने पर पुस्तक, अध्याय, पद स्थिति और फ़ॉन्ट ज़ूम को सुरक्षित रूप से `~/.config/biblefullsearch/state_hin.conf` में सहेजता है।
- **तेज़ पूर्ण-पाठ खोज (BM25)**: असिंक्रोनस बैकग्राउंड इंडेक्सिंग (~3 ms स्टार्टअप), उद्धरण चिह्नों में सटीक वाक्यांश खोज (`"उजियाला हो"`), उपसर्ग खोज (`परमेश्व*`), तथा परिणाम सूची और अध्याय दृश्य में मिलान का हाइलाइट।

## कीबोर्ड शॉर्टकट

| शॉर्टकट | कार्य | वैकल्पिक कुंजी (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | अगला / पिछला अध्याय (पुस्तक की सीमा पार करते हुए) | — |
| `Left Shift + →` / `←` | अगली / पिछली पुस्तक | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | अध्याय का पाठ स्क्रॉल करें | `j` / `k`, `Space`, माउस व्हील |
| `Ctrl + Shift + C` | वर्तमान पुस्तक में अध्याय संख्या पर जाएँ | `c` |
| `Ctrl + Shift + B` | संख्या (`1..66`) या लाइव नाम फ़िल्टर से पुस्तक चुनें | `b` |
| `Ctrl + Shift + F` | पूरी बाइबिल में पूर्ण-पाठ खोज खोलें | `f` या `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | फ़ॉन्ट आकार बढ़ाएँ / घटाएँ / रीसेट करें | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (खोज परिणामों में) | हाइलाइट के साथ चयनित पद पर जाएँ | — |
| `n` / `N` | अगला / पिछला खोज मिलान | `r` (परिणामों पर वापस) |
| `Esc` | इनपुट प्रॉम्प्ट बंद करें / हाइलाइट हटाएँ | — |
| `q` / `Ctrl + Q` | पठन स्थिति सहेजकर बाहर निकलें | — |

> **फ़ॉन्ट स्केलिंग और टर्मिनल समर्थन**:
> - **स्थानीय macOS (`Terminal.app`)**: विंडो का आकार बनाए रखते हुए सहज नेटिव पॉइंट-साइज़ स्केलिंग (`8..48 pt`, चरण `2 pt`)।
> - **`Ghostty` में Linux पर SSH के माध्यम से**: `Cmd++` / `Cmd+-` / `Cmd+0` द्वारा सहज नेटिव ज़ूम और त्वरित `SIGWINCH` रिफ़्लो।
> - **`Kitty 0.40+` में Linux पर SSH के माध्यम से**: स्वचालित `OSC 66` के माध्यम से 6 सहज स्तर (`1.25x` .. `3x`)।
> - **स्थानीय Ubuntu Desktop**: `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus), और `XTerm` (`OSC 50`) में नेटिव `pt` स्केलिंग।
> - **साधारण TTY / SSH**: हार्डवेयर VT100 `DECDHL` (`1x` / `2x` / `2x bold`)।

## प्रीबिल्ट रिलीज़ इंस्टॉल करें (बिना कंपाइल किए)

**Ubuntu / Linux (x86_64)** और **macOS (Apple Silicon arm64)** के लिए अलग-अलग नेटिव बाइनरी [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) पर प्रकाशित हैं।

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-hin-v1.0.0/bible_search-hin-linux-x86_64 -o bible_search-hin
chmod +x bible_search-hin
./bible_search-hin
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-hin-v1.0.0/bible_search-hin-macos-arm64 -o bible_search-hin
chmod +x bible_search-hin
xattr -d com.apple.quarantine bible_search-hin 2>/dev/null || true
./bible_search-hin
```

## सोर्स कोड से बिल्ड करें (Linux और macOS)

केवल **C++20** कंपाइलर (`g++` या `clang++`) और `make` या `cmake` (3.16+) आवश्यक हैं।

`make` का उपयोग करके:
```bash
git clone -b lang/hin https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

या `cmake` का उपयोग करके:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## नॉन-इंटरैक्टिव CLI खोज

```bash
./build/bible_search --search "परमेश्वर जगत प्रेम"
./build/bible_search --search '"उजियाला हो"'
./build/bible_search --lang-info
./build/bible_search --help
```

## परीक्षण चलाना

```bash
make test
```

## अन्य भाषा शाखाएँ (50 भाषाएँ)

यह `lang/hin` शाखा नेटिव हिन्दी बिल्ड और यूज़र इंटरफ़ेस प्रदान करती है। डिफ़ॉल्ट शाखा `main` रूसी (`ru`) है, और `bible50cpp` की अन्य भाषाएँ समर्पित `lang/<code>` शाखाओं में स्थानीयकृत TUI, स्थानीयकृत `README.md` और Linux व macOS के लिए अलग `lang-<code>-v*` रिलीज़ के साथ उपलब्ध हैं।

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
