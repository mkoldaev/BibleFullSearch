# BibleFullSearch — עברית (תנ״ך והברית החדשה)

קורא מסוף אינטראקטיבי עצמאי הכתוב ב-**C++20** לקריאת התנ״ך והברית החדשה עם חיפוש טקסט מלא מיידי (**עברית**).

מלוא טקסט התנ״ך והברית החדשה (**66 ספרים, 1189 פרקים, 31 102 פסוקים**) נוצר מתוך [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/heb`) ו**מוטמע ישירות בקובץ בינארי יחיד** — ללא קובצי טקסט חיצוניים או ספריות זמן ריצה (`ncurses`, `sqlite`, `icu`). פועל באופן מקורי ב-**Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) וב-**macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## תכונות

- **טקסט מלא מוטמע**: 66 ספרים בסדר הקנוני עם גישה מיידית ב-`O(1)` לכל פרק ופסוק.
- **גלישת שורות Unicode מדויקת**: חישוב רוחב UTF-8 בלתי תלוי בלוקאל (בטוח תחת `LC_ALL=C`), הזחת מספרי פסוקים וסידור מחדש חי בעת שינוי גודל החלון (`SIGWINCH`).
- **שורת מצב תחתונה קבועה**: מציגה תמיד את מספר הספר ושמו, הפרק, הפסוק העליון הגלוי ורמת ההגדלה.
- **שמירה אוטומטית של מיקום הקריאה**: פותח את בראשית פרק א בהפעלה הראשונה; שומר ביציאה באופן אטומי את הספר, הפרק, הפסוק וגודל הגופן בקובץ `~/.config/biblefullsearch/state_heb.conf`.
- **חיפוש טקסט מלא מהיר (BM25)**: אינדוקס אסינכרוני ברקע (~3 מ״ש בעלייה), חיפוש ביטויים מדויקים במירכאות (`"יהי אור"`), חיפוש תחילית (`אלהי*`) והדגשת תוצאות ברשימה ובטקסט הפרק.

## קיצורי מקשים

| קיצור | פעולה | מקש חלופי (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | פרק הבא / קודם (חוצה גבולות ספרים) | — |
| `Left Shift + →` / `←` | ספר הבא / קודם | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | גלילת טקסט הפרק | `j` / `k`, `Space`, גלגלת עכבר |
| `Ctrl + Shift + C` | מעבר למספר פרק בספר הנוכחי | `c` |
| `Ctrl + Shift + B` | בחירת ספר לפי מספר (`1..66`) או סינון חי לפי שם | `b` |
| `Ctrl + Shift + F` | פתיחת חיפוש טקסט מלא בכל הספרים | `f` או `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | הגדלה / הקטנה / איפוס גודל הגופן | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (בתוצאות החיפוש) | מעבר לפסוק הנבחר עם הדגשה | — |
| `n` / `N` | תוצאת חיפוש הבאה / קודמת | `r` (חזרה לתוצאות) |
| `Esc` | סגירת שורת הקלט / ניקוי הדגשות | — |
| `q` / `Ctrl + Q` | יציאה ושמירת מיקום הקריאה | — |

> **שינוי גודל גופן ותמיכה במסופים**:
> - **macOS מקומי (`Terminal.app`)**: שינוי חלק של גודל הנקודות (`8..48 pt`, צעד `2 pt`) תוך שמירת ממדי החלון.
> - **דרך SSH ל-Linux ב-`Ghostty`**: זום מקורי חלק באמצעות `Cmd++` / `Cmd+-` / `Cmd+0` עם סידור שורות מיידי (`SIGWINCH`).
> - **דרך SSH ל-Linux ב-`Kitty 0.40+`**: 6 שלבים חלקים (`1.25x` .. `3x`) דרך זיהוי אוטומטי של `OSC 66`.
> - **Ubuntu Desktop מקומי**: שינוי גודל מקורי ב-`pt` ב-`GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) ו-`XTerm` (`OSC 50`).
> - **TTY / SSH רגיל**: תמיכת חומרה VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## התקנת גרסה מוכנה (ללא הידור)

קבצים בינאריים נפרדים עבור **Ubuntu / Linux (x86_64)** ו-**macOS (Apple Silicon arm64)** מתפרסמים בעמוד [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-heb-v1.0.0/bible_search-heb-linux-x86_64 -o bible_search-heb
chmod +x bible_search-heb
./bible_search-heb
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-heb-v1.0.0/bible_search-heb-macos-arm64 -o bible_search-heb
chmod +x bible_search-heb
xattr -d com.apple.quarantine bible_search-heb 2>/dev/null || true
./bible_search-heb
```

## בנייה מקוד המקור (Linux ו-macOS)

נדרש רק מהדר **C++20** (`g++` או `clang++`) ו-`make` או `cmake` (גרסה 3.16+).

באמצעות `make`:
```bash
git clone -b lang/heb https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

או באמצעות `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## חיפוש משורת הפקודה (CLI)

```bash
./build/bible_search --search "אהב האלהים העולם"
./build/bible_search --search '"יהי אור"'
./build/bible_search --lang-info
./build/bible_search --help
```

## הרצת בדיקות

```bash
make test
```

## ענפי שפות נוספים (50 שפות)

ענף זה `lang/heb` מספק את הגרסה העברית והממשק העברי. ענף ברירת המחדל `main` הוא רוסית (`ru`), ושאר השפות מ-`bible50cpp` נמצאות בענפי `lang/<code>` ייעודיים עם ממשק מסוף מתורגם, `README.md` מתורגם וגרסאות `lang-<code>-v*` נפרדות ל-Linux ול-macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
