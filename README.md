# BibleFullSearch — فارسی (کتاب مقدس)

یک برنامه ترمینال تعاملی مستقل نوشته شده با **C++20** برای مطالعه کتاب مقدس همراه با جستجوی تمام‌متن فوری (**فارسی — ترجمه قدیمی**).

کل متن کتاب مقدس (**66 کتاب، 1189 باب، 31 052 آیه**) از مخزن [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/fa`) تولید شده و **مستقیماً درون یک فایل اجرایی واحد تعبیه شده است** — بدون نیاز به فایل‌های متنی خارجی یا کتابخانه‌های زمان اجرا (`ncurses`, `sqlite`, `icu`). به‌صورت بومی روی **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) و **macOS** (`Terminal.app`, `Ghostty`, `Kitty`) اجرا می‌شود.

## ویژگی‌ها

- **متن کامل تعبیه‌شده کتاب مقدس**: 66 کتاب به ترتیب متعارف با دسترسی فوری `O(1)` به هر باب و آیه.
- **شکستن دقیق خطوط Unicode**: محاسبه عرض نویسه‌های UTF-8 مستقل از تنظیمات محلی (`LC_ALL=C`)، تورفتگی شماره آیات و چیدمان مجدد زنده هنگام تغییر اندازه پنجره (`SIGWINCH`).
- **نوار وضعیت دائمی پایین صفحه**: همیشه شماره و نام کتاب فعلی، شماره باب، اولین آیه قابل مشاهده و میزان بزرگ‌نمایی را نمایش می‌دهد.
- **ذخیره خودکار موقعیت مطالعه**: در اولین اجرا باب ۱ پیدایش را باز می‌کند؛ هنگام خروج کتاب، باب، موقعیت آیه و اندازه قلم را به‌صورت اتمی در `~/.config/biblefullsearch/state_fa.conf` ذخیره می‌کند.
- **جستجوی تمام‌متن سریع (BM25)**: نمایه‌سازی پس‌زمینه ناهمزمان (~۳ میلی‌ثانیه هنگام شروع)، جستجوی عبارات دقیق در گیومه (`"در ابتدا"`)، جستجوی پیشوندی (`جاودان*`) و برجسته‌سازی نتایج در فهرست و متن باب.

## کلیدهای میانبر

| میانبر | عملکرد | کلید جایگزین (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | باب بعدی / قبلی (عبور از مرز کتاب‌ها) | — |
| `Left Shift + →` / `←` | کتاب بعدی / قبلی | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | پیمایش متن باب | `j` / `k`, `Space`, چرخ ماوس |
| `Ctrl + Shift + C` | رفتن به شماره باب در کتاب فعلی | `c` |
| `Ctrl + Shift + B` | انتخاب کتاب با شماره (`1..66`) یا فیلتر زنده نام | `b` |
| `Ctrl + Shift + F` | باز کردن جستجوی تمام‌متن در کل کتاب مقدس | `f` یا `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | بزرگ‌نمایی / کوچک‌نمایی / بازنشانی اندازه قلم | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (در نتایج جستجو) | رفتن به آیه انتخاب‌شده با برجسته‌سازی | — |
| `n` / `N` | نتیجه بعدی / قبلی جستجو | `r` (بازگشت به نتایج) |
| `Esc` | بستن کادر ورودی / پاک کردن برجسته‌سازی‌ها | — |
| `q` / `Ctrl + Q` | خروج و ذخیره موقعیت مطالعه | — |

> **تغییر اندازه قلم و پشتیبانی ترمینال‌ها**:
> - **macOS محلی (`Terminal.app`)**: تغییر نرم اندازه قلم (`8..48 pt` با گام `2 pt`) با حفظ ابعاد پنجره.
> - **از طریق SSH به Linux در `Ghostty`**: بزرگ‌نمایی بومی با `Cmd++` / `Cmd+-` / `Cmd+0` و چیدمان فوری `SIGWINCH`.
> - **از طریق SSH به Linux در `Kitty 0.40+`**: ۶ مرحله نرم (`1.25x` .. `3x`) از طریق `OSC 66` به‌صورت خودکار.
> - **Ubuntu Desktop محلی**: تغییر اندازه بومی `pt` در `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) و `XTerm` (`OSC 50`).
> - **TTY / SSH ساده**: پشتیبانی سخت‌افزاری VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## نصب نسخه آماده (بدون نیاز به کامپایل)

فایل‌های اجرایی بومی جداگانه برای **Ubuntu / Linux (x86_64)** و **macOS (Apple Silicon arm64)** در صفحه [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) منتشر شده‌اند.

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-fa-v1.0.0/bible_search-fa-linux-x86_64 -o bible_search-fa
chmod +x bible_search-fa
./bible_search-fa
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-fa-v1.0.0/bible_search-fa-macos-arm64 -o bible_search-fa
chmod +x bible_search-fa
xattr -d com.apple.quarantine bible_search-fa 2>/dev/null || true
./bible_search-fa
```

## ساخت از کد منبع (Linux و macOS)

تنها یک کامپایلر **C++20** (`g++` یا `clang++`) و `make` یا `cmake` (نسخه 3.16+) مورد نیاز است.

با استفاده از `make`:
```bash
git clone -b lang/fa https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

یا با استفاده از `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## جستجوی غیرتعاملی در خط فرمان (CLI)

```bash
./build/bible_search --search "خدا جهان حیات"
./build/bible_search --search '"در ابتدا"'
./build/bible_search --lang-info
./build/bible_search --help
```

## اجرای آزمون‌ها

```bash
make test
```

## سایر شاخه‌های زبانی (۵۰ زبان)

این شاخه `lang/fa` نسخه بومی فارسی و رابط کاربری فارسی را ارائه می‌دهد. شاخه پیش‌فرض `main` به زبان روسی (`ru`) است و سایر زبان‌های `bible50cpp` در شاخه‌های جداگانه `lang/<code>` همراه با رابط ترمینال محلی‌سازی‌شده، `README.md` محلی و نسخه‌های جداگانه `lang-<code>-v*` برای Linux و macOS قرار دارند.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
