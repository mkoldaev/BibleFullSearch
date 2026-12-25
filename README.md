# BibleFullSearch — اردو (کتابِ مُقدّس / اردو بائبل)

فوری مکمل متن کی تلاش کے ساتھ ایک خودمختار انٹرایکٹو **C++20** ٹرمینل بائبل ریڈر (**اردو — کتابِ مُقدّس**).

بائبل کا مکمل متن (**66 کتابیں، 1189 ابواب، 30 642 آیات**) [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/ur`) سے تیار کر کے **براہِ راست ایک ہی ایگزیکیوٹیبل فائل میں شامل کیا گیا ہے** — کسی بیرونی ٹیکسٹ فائل یا اضافی لائبریری (`ncurses`, `sqlite`, `icu`) کی ضرورت نہیں۔ **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) اور **macOS** (`Terminal.app`, `Ghostty`, `Kitty`) پر براہِ راست چلتا ہے۔

## خصوصیات

- **مکمل شامل شدہ بائبل**: معیاری ترتیب میں 66 کتابیں اور کسی بھی باب اور آیت تک فوری `O(1)` رسائی۔
- **درست Unicode لائن ریپنگ**: سسٹم لوکیل سے آزاد UTF-8 چوڑائی کا حساب (`LC_ALL=C` محفوظ)، اردو اعراب (حرکات) کی سپورٹ، آیت نمبروں کی صاف انڈینٹیشن اور ونڈو کا سائز بدلنے (`SIGWINCH`) پر فوری ترتیبِ نو۔
- **مستقل نچلی اسٹیٹس بار**: موجودہ کتاب کا نمبر اور نام، باب، اوپری نظر آنے والی آیت اور فونٹ زوم کی سطح ہمیشہ دکھاتی ہے۔
- **مطالعہ کے مقام کی خودکار محفوظ کاری**: پہلی بار چلانے پر پیدائش باب 1 کھلتا ہے؛ بند کرتے وقت کتاب، باب، آیت اور فونٹ سائز خودکار طور پر `~/.config/biblefullsearch/state_ur.conf` میں محفوظ ہو جاتے ہیں۔
- **تیز رفتار مکمل متن کی تلاش (BM25)**: پس منظر میں تیز انڈیکسنگ (~3 ملی سیکنڈ آغاز)، واوین میں عین جملے کی تلاش (`"روشنی ہو جا"`)، سابقہ تلاش (`روشنی*`) اور نتائج کی فہرست نیز باب کے متن میں الفاظ کی نمایاں نشاندہی۔

## کی بورڈ شارٹ کٹس

| شارٹ کٹ | عمل | متبادل کلید (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | اگلا / پچھلا باب (کتاب کی سرحد پار کرتے ہوئے) | — |
| `Left Shift + →` / `←` | اگلی / پچھلی کتاب | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | باب کا متن اسکرول کریں | `j` / `k`, `Space`, ماؤس وہیل |
| `Ctrl + Shift + C` | موجودہ کتاب میں باب کے نمبر پر جائیں | `c` |
| `Ctrl + Shift + B` | نمبر (`1..66`) یا نام کے فلٹر سے کتاب منتخب کریں | `b` |
| `Ctrl + Shift + F` | پوری بائبل میں مکمل متن کی تلاش کھولیں | `f` یا `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | فونٹ سائز بڑا / چھوٹا / ری سیٹ کریں | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (تلاش کے نتائج میں) | منتخب آیت پر نمایاں الفاظ کے ساتھ جائیں | — |
| `n` / `N` | تلاش کا اگلا / پچھلا نتیجہ | `r` (نتائج کی فہرست پر واپس) |
| `Esc` | ان پٹ بار بند کریں / ہائی لائٹ ہٹائیں | — |
| `q` / `Ctrl + Q` | مطالعہ کا مقام محفوظ کر کے باہر نکلیں | — |

> **فونٹ اسکیلنگ اور ٹرمینل سپورٹ**:
> - **مقامی macOS (`Terminal.app`)**: ونڈو کا حجم برقرار رکھتے ہوئے ہموار پوائنٹ سائز تبدیلی (`8..48 pt`، مرحلہ `2 pt`)۔
> - **`Ghostty` کے ذریعے Linux پر SSH**: `Cmd++` / `Cmd+-` / `Cmd+0` سے ہموار فونٹ زوم اور فوری `SIGWINCH` ری فلو۔
> - **`Kitty 0.40+` کے ذریعے Linux پر SSH**: بغیر کسی برج کے خودکار `OSC 66` کے ذریعے 6 ہموار مراحل (`1.25x` .. `3x`)۔
> - **مقامی Ubuntu Desktop**: `GNOME Terminal` (`gsettings`)، `Alacritty` (`alacritty msg`)، `Kitty` (`kitty @ set-font-size`)، `Konsole` (D-Bus) اور `XTerm` (`OSC 50`) میں اصل `pt` اسکیلنگ۔
> - **سادہ TTY / SSH**: ہارڈویئر VT100 `DECDHL` (`1x` / `2x` / `2x bold`)۔

## تیار ریلیز انسٹال کریں (بغیر کمپائلیشن)

**Ubuntu / Linux (x86_64)** اور **macOS (Apple Silicon arm64)** کے لیے الگ الگ نیٹیو بائنریز [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) صفحہ پر دستیاب ہیں۔

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-ur-v1.0.0/bible_search-ur-linux-x86_64 -o bible_search-ur
chmod +x bible_search-ur
./bible_search-ur
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-ur-v1.0.0/bible_search-ur-macos-arm64 -o bible_search-ur
chmod +x bible_search-ur
xattr -d com.apple.quarantine bible_search-ur 2>/dev/null || true
./bible_search-ur
```

## سورس کوڈ سے بلڈ کریں (Linux اور macOS)

صرف **C++20** کمپائلر (`g++` یا `clang++`) اور `make` یا `cmake` (3.16+) درکار ہے۔

`make` کے ذریعے:
```bash
git clone -b lang/ur https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

یا `cmake` کے ذریعے:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## کمانڈ لائن تلاش (CLI)

```bash
./build/bible_search --search "خُدا دُنیا محبّت"
./build/bible_search --search '"روشنی ہو جا"'
./build/bible_search --lang-info
./build/bible_search --help
```

## ٹیسٹ چلانا

```bash
make test
```

## دیگر زبانوں کی شاخیں (50 زبانیں)

یہ `lang/ur` شاخ مکمل اردو انٹرفیس کے ساتھ اردو ورژن فراہم کرتی ہے۔ بنیادی شاخ `main` روسی زبان (`ru`) کے لیے ہے، جبکہ `bible50cpp` کی دیگر زبانیں اپنی الگ `lang/<code>` شاخوں میں مقامی TUI، مقامی `README.md` اور Linux و macOS کے لیے الگ `lang-<code>-v*` ریلیزز کے ساتھ دستیاب ہیں۔

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
