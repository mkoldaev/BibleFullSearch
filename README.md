# BibleFullSearch — বাংলা (বাংলা বাইবেল ERV)

তাৎক্ষণিক পূর্ণ-পাঠ্য অনুসন্ধানসহ একটি স্বয়ংসম্পূর্ণ ইন্টারেক্টিভ **C++20** টার্মিনাল বাইবেল পাঠক (**বাংলা — বাংলা বাইবেল ERV**)।

সম্পূর্ণ বাইবেল পাঠ্য (**66টি পুস্তক, 1189টি অধ্যায়, 30 333টি পদ**) [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/bn`) থেকে তৈরি এবং **সরাসরি একটি একক বাইনারিতে অন্তর্ভুক্ত** — কোনো বাহ্যিক টেক্সট ফাইল বা রানটাইম লাইব্রেরি (`ncurses`, `sqlite`, `icu`) প্রয়োজন নেই। **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) এবং **macOS** (`Terminal.app`, `Ghostty`, `Kitty`)-এ স্বাভাবিকভাবে কাজ করে।

## বৈশিষ্ট্যসমূহ

- **সম্পূর্ণ অন্তর্ভুক্ত বাইবেল**: প্রচলিত ক্রমে 66টি পুস্তক এবং যেকোনো অধ্যায় ও পদে তাৎক্ষণিক `O(1)` প্রবেশাধিকার।
- **ইউনিকোড শব্দ মোড়ানো**: লোকেল-নিরপেক্ষ UTF-8 প্রস্থ গণনা (`LC_ALL=C` নিরাপদ), পদ নম্বরের সুশৃঙ্খল ইন্ডেন্ট এবং উইন্ডোর আকার পরিবর্তনে তাৎক্ষণিক পুনর্বিন্যাস (`SIGWINCH`)।
- **স্থায়ী নিচের স্ট্যাটাস বার**: সর্বদা বর্তমান পুস্তকের নম্বর ও নাম, অধ্যায়, শীর্ষ দৃশ্যমান পদ এবং জুম সূচক প্রদর্শন করে।
- **স্বয়ংক্রিয় পাঠ অবস্থান সংরক্ষণ**: প্রথমবার চালুর সময় আদিপুস্তক ১ খোলে; প্রস্থানের সময় পুস্তক, অধ্যায়, পদের অবস্থান এবং ফন্ট জুম নিরাপদে `~/.config/biblefullsearch/state_bn.conf` ফাইলে সংরক্ষণ করে।
- **দ্রুত পূর্ণ-পাঠ্য অনুসন্ধান (BM25)**: ব্যাকগ্রাউন্ডে দ্রুত ইনডেক্সিং (~3 ms সূচনা), উদ্ধৃতিচিহ্নে সঠিক বাক্যাংশ অনুসন্ধান (`"আলো ফুটুক"`), উপসর্গ অনুসন্ধান (`অনন্ত*`) এবং ফলাফল তালিকা ও অধ্যায় দৃশ্যে রঙিন হাইলাইট।

## কী-বোর্ড শর্টকাট

| শর্টকাট | কাজ | বিকল্প কী (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | পরবর্তী / পূর্ববর্তী অধ্যায় (পুস্তকের সীমা অতিক্রম করে) | — |
| `Left Shift + →` / `←` | পরবর্তী / পূর্ববর্তী পুস্তক | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | অধ্যায়ের পাঠ্য স্ক্রোল করুন | `j` / `k`, `Space`, মাউস হুইল |
| `Ctrl + Shift + C` | বর্তমান পুস্তকের নির্দিষ্ট অধ্যায় নম্বরে যান | `c` |
| `Ctrl + Shift + B` | নম্বর (`1..66`) বা লাইভ নাম ফিল্টার দিয়ে পুস্তকে যান | `b` |
| `Ctrl + Shift + F` | সম্পূর্ণ বাইবেলে পূর্ণ-পাঠ্য অনুসন্ধান খুলুন | `f` অথবা `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | ফন্টের আকার বড় / ছোট / রিসেট করুন | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (অনুসন্ধান ফলাফলে) | হাইলাইটসহ নির্বাচিত পদে যান | — |
| `n` / `N` | পরবর্তী / পূর্ববর্তী অনুসন্ধান ফলাফল | `r` (ফলাফলে ফিরে যান) |
| `Esc` | ইনপুট বক্স বন্ধ করুন / হাইলাইট মুছুন | — |
| `q` / `Ctrl + Q` | প্রস্থান করুন এবং পাঠের অবস্থান সংরক্ষণ করুন | — |

> **ফন্ট স্কেলিং ও টার্মিনাল সমর্থন**:
> - **স্থানীয় macOS (`Terminal.app`)**: উইন্ডোর মাপ অপরিবর্তিত রেখে মসৃণ পয়েন্ট-আকার স্কেলিং (`8..48 pt`, ধাপ `2 pt`)।
> - **`Ghostty`-তে SSH দিয়ে Linux**: তাৎক্ষণিক `SIGWINCH` পুনর্বিন্যাসসহ `Cmd++` / `Cmd+-` / `Cmd+0` দিয়ে মসৃণ ফন্ট জুম।
> - **`Kitty 0.40+`-এ SSH দিয়ে Linux**: কোনো ব্রিজ ছাড়াই স্বয়ংক্রিয় `OSC 66`-এর মাধ্যমে ৬টি মসৃণ ধাপ (`1.25x` .. `3x`)।
> - **স্থানীয় Ubuntu Desktop**: `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) এবং `XTerm` (`OSC 50`)-এ নেটিভ `pt` স্কেলিং।
> - **সাধারণ TTY / SSH**: হার্ডওয়্যার VT100 `DECDHL` (`1x` / `2x` / `2x bold`)।

## প্রস্তুত রিলিজ ইনস্টল করুন (কম্পাইল ছাড়াই)

**Ubuntu / Linux (x86_64)** এবং **macOS (Apple Silicon arm64)**-এর জন্য পৃথক নেটিভ বাইনারি [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) পাতায় প্রকাশিত হয়েছে।

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-bn-v1.0.0/bible_search-bn-linux-x86_64 -o bible_search-bn
chmod +x bible_search-bn
./bible_search-bn
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-bn-v1.0.0/bible_search-bn-macos-arm64 -o bible_search-bn
chmod +x bible_search-bn
xattr -d com.apple.quarantine bible_search-bn 2>/dev/null || true
./bible_search-bn
```

## সোর্স কোড থেকে বিল্ড করুন (Linux ও macOS)

শুধুমাত্র একটি **C++20** কম্পাইলার (`g++` বা `clang++`) এবং `make` বা `cmake` (3.16+) প্রয়োজন।

`make` ব্যবহার করে:
```bash
git clone -b lang/bn https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

অথবা `cmake` ব্যবহার করে:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## নন-ইন্টারেক্টিভ CLI অনুসন্ধান

```bash
./build/bible_search --search "ঈশ্বর জগতকে ভালবাসেন"
./build/bible_search --search '"আলো ফুটুক"'
./build/bible_search --lang-info
./build/bible_search --help
```

## পরীক্ষা চালানো

```bash
make test
```

## অন্যান্য ভাষার শাখা (৫০টি ভাষা)

এই `lang/bn` শাখাটি নেটিভ বাংলা বিল্ড ও ইউজার ইন্টারফেস প্রদান করে। মূল শাখা `main` হলো রুশ (`ru`), এবং `bible50cpp`-এর অন্যান্য ভাষাগুলো স্থানীয়কৃত TUI, স্থানীয়কৃত `README.md` এবং Linux ও macOS-এর জন্য পৃথক `lang-<code>-v*` রিলিজসহ নিজস্ব `lang/<code>` শাখায় রয়েছে।

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
