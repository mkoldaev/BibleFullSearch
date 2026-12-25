# BibleFullSearch — العربية (الكتاب المقدس)

برنامج طرفية تفاعلي مستقل مكتوب بلغة **C++20** لقراءة الكتاب المقدس والبحث النصي الكامل فيه (**اللغة العربية**).

تم توليد نص الكتاب المقدس بالكامل (**66 سفراً، 1189 أصحاحاً، 31 102 آية**) من [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/ara`) و**دمجه مباشرة داخل الملف التنفيذي** — لا حاجة لملفات نصية خارجية أو مكتبات إضافية (`ncurses`, `sqlite`, `icu`). يعمل مباشرة على **Ubuntu / Linux** و**macOS**.

## المميزات

- **نص مدمج بالكامل**: 66 سفراً مع وصول فوري `O(1)` لأي أصحاح وآية.
- **التفاف نصي دقيق لـ Unicode**: حساب عرض محارف UTF-8 وعلامات التشكيل العربية دون الاعتماد على إعدادات اللغة (`LC_ALL=C`) مع إعادة ترتيب فورية عند تغيير حجم النافذة (`SIGWINCH`).
- **شريط حالة سفلي دائم**: يعرض دائماً رقم واسم السفر والأصحاح والآية الظاهرة ومستوى التكبير.
- **حفظ تلقائي لموضع القراءة**: يفتح سفر التكوين الأصحاح 1 عند أول تشغيل ويحفظ الموضع وحجم الخط تلقائياً في `~/.config/biblefullsearch/state_ara.conf` عند الخروج.
- **بحث نصي كامل وسريع (BM25)**: فهرسة في الخلفية (~3 مللي ثانية عند التشغيل)، دعم العبارات الدقيقة بين علامتي تنصيص (`"ليكن نور"`) والبحث بالبادئة (`الله*`) مع تمييز الكلمات المطابقة داخل النتائج ونص الأصحاح.

## اختصارات لوحة المفاتيح

| الاختصار | الوظيفة | مفتاح بديل (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | الأصحاح التالي / السابق | — |
| `Left Shift + →` / `←` | السفر التالي / السابق | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | تمرير نص الأصحاح | `j` / `k`, `Space`, عجلة الفأرة |
| `Ctrl + Shift + C` | إدخال رقم الأصحاح في السفر الحالي | `c` |
| `Ctrl + Shift + B` | اختيار السفر بالرقم (`1..66`) أو تصفية فورية بالاسم | `b` |
| `Ctrl + Shift + F` | فتح البحث النصي الكامل في كل الأسفار | `f` أو `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | تكبير / تصغير / إعادة ضبط حجم الخط | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (في نتائج البحث) | الانتقال إلى الآية المختارة مع التمييز | — |
| `n` / `N` | نتيجة البحث التالية / السابقة | `r` (العودة إلى القائمة) |
| `Esc` | إغلاق نافذة الإدخال / إزالة التمييز | — |
| `q` / `Ctrl + Q` | الخروج مع حفظ موضع القراءة | — |

> **تكبير الخط ودعم الطرفيات**:
> - **على macOS محلياً (`Terminal.app`)**: تغيير سلس لحجم الخط (`8..48 pt` بخطوة `2 pt`) مع الحفاظ على أبعاد النافذة.
> - **عبر SSH إلى Linux باستخدام `Ghostty`**: تكبير سلس عبر `Cmd++` / `Cmd+-` / `Cmd+0` مع إعادة التفاف فوري للنص.
> - **عبر SSH إلى Linux باستخدام `Kitty 0.40+`**: 6 درجات تكبير (`1.25x` .. `3x`) تلقائياً عبر `OSC 66`.
> - **على Ubuntu Desktop محلياً**: تحكم أصلي بحجم الخط في `GNOME Terminal` و`Alacritty` و`Kitty` و`Konsole` و`XTerm`.
> - **الطرفيات البسيطة TTY / SSH**: دعم VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## تثبيت الإصدار الجاهز (بدون ترجمة)

تتوفر ملفات تنفيذية منفصلة لنظامي **Ubuntu / Linux (x86_64)** و**macOS (Apple Silicon arm64)** في صفحة [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-ara-v1.0.0/bible_search-ara-linux-x86_64 -o bible_search-ara
chmod +x bible_search-ara
./bible_search-ara
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-ara-v1.0.0/bible_search-ara-macos-arm64 -o bible_search-ara
chmod +x bible_search-ara
xattr -d com.apple.quarantine bible_search-ara 2>/dev/null || true
./bible_search-ara
```

## البناء من الشيفرة المصدرية (Linux و macOS)

يتطلب فقط مترجم **C++20** (`g++` أو `clang++`) مع `make` أو `cmake` (3.16+).

باستخدام `make`:
```bash
git clone -b lang/ara https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

أو باستخدام `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## البحث من سطر الأوامر (CLI)

```bash
./build/bible_search --search "احب الله العالم"
./build/bible_search --search '"ليكن نور"'
./build/bible_search --lang-info
./build/bible_search --help
```

## تشغيل الاختبارات

```bash
make test
```

## فروع اللغات الأخرى (50 لغة)

هذا الفرع `lang/ara` مخصص للنسخة العربية بواجهة عربية كاملة. الفرع الافتراضي `main` هو الروسية (`ru`)، وتتوفر بقية اللغات من `bible50cpp` في فروع `lang/<code>` منفصلة مع إصدارات `lang-<code>-v*` لكل من Linux و macOS.
