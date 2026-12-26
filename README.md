# BibleFullSearch — ภาษาไทย (พระคริสตธรรมคัมภีร์ Thai KJV)

โปรแกรมอ่านพระคัมภีร์ในเทอร์มินัลแบบโต้ตอบเขียนด้วย **C++20** ที่ทำงานได้ในตัวเอง พร้อมระบบค้นหาข้อความเต็มแบบทันที (**ภาษาไทย — พระคริสตธรรมคัมภีร์ Thai KJV**).

ข้อความพระคัมภีร์ทั้งเล่ม (**66 พระธรรม, 1189 บท, 31 375 ข้อ**) ถูกสร้างจาก [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/th`) และ**ฝังไว้โดยตรงในไฟล์ไบนารีเดียว** — ไม่ต้องใช้ไฟล์ข้อความภายนอกหรือไลบรารีรันไทม์เพิ่มเติม (`ncurses`, `sqlite`, `icu`) ทำงานได้โดยตรงบน **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) และ **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## ความสามารถหลัก

- **พระคัมภีร์ครบทั้งเล่มในตัว**: 66 พระธรรมตามลำดับสารบบมาตรฐาน เข้าถึงทุกบทและทุกข้อได้ทันทีในเวลา `O(1)`
- **การตัดบรรทัด Unicode แม่นยำ**: คำนวณความกว้างตัวอักษร UTF-8 รวมถึงสระบน-ล่างและวรรณยุกต์ภาษาไทยโดยไม่ขึ้นกับ locale ของระบบ (`LC_ALL=C` ปลอดภัย) พร้อมจัดย่อหน้าเลขข้อและจัดหน้าใหม่อัตโนมัติเมื่อปรับขนาดหน้าต่าง (`SIGWINCH`)
- **แถบสถานะด้านล่างตลอดเวลา**: แสดงหมายเลขและชื่อพระธรรม บทที่ ข้อแรกที่แสดงอยู่ และระดับการขยายตัวอักษร
- **บันทึกตำแหน่งการอ่านอัตโนมัติ**: เปิดปฐมกาล บทที่ 1 เมื่อใช้งานครั้งแรก และบันทึกพระธรรม บท ตำแหน่งข้อ และขนาดตัวอักษรแบบอะตอมมิกไว้ที่ `~/.config/biblefullsearch/state_th.conf` เมื่อออกจากโปรแกรม
- **ค้นหาข้อความเต็มความเร็วสูง (BM25)**: สร้างดัชนีเบื้องหลังแบบอะซิงโครนัส (~3 ms ตอนเริ่มต้น) รองรับการค้นหาวลีตรงตัวในเครื่องหมายคำพูด (`"จงให้มีความสว่าง"`), การค้นหาด้วยคำนำหน้า (`พระเจ้า*`) และการเน้นสีคำที่พบทั้งในรายการผลลัพธ์และหน้าอ่านบท

## ปุ่มลัดแป้นพิมพ์

| ปุ่มลัด | การทำงาน | ปุ่มสำรอง (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | บทถัดไป / บทก่อนหน้า (ข้ามระหว่างพระธรรมได้อัตโนมัติ) | — |
| `Left Shift + →` / `←` | พระธรรมเล่มถัดไป / ก่อนหน้า | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | เลื่อนข้อความในบท | `j` / `k`, `Space`, ลูกกลิ้งเมาส์ |
| `Ctrl + Shift + C` | ข้ามไปยังหมายเลขบทในพระธรรมปัจจุบัน | `c` |
| `Ctrl + Shift + B` | เลือกพระธรรมด้วยตัวเลข (`1..66`) หรือพิมพ์กรองตามชื่อ | `b` |
| `Ctrl + Shift + F` | เปิดการค้นหาข้อความเต็มทั่วทั้งพระคัมภีร์ | `f` หรือ `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | ขยาย / ลด / รีเซ็ตขนาดตัวอักษร | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (ในรายการผลลัพธ์) | ข้ามไปยังข้อที่เลือกพร้อมเน้นคำค้น | — |
| `n` / `N` | ผลลัพธ์การค้นหาถัดไป / ก่อนหน้า | `r` (กลับไปหน้ารายการผลลัพธ์) |
| `Esc` | ปิดช่องกรอกข้อมูล / ล้างการเน้นคำ | — |
| `q` / `Ctrl + Q` | ออกและบันทึกตำแหน่งการอ่าน | — |

> **การปรับขนาดตัวอักษรและการรองรับเทอร์มินัล**:
> - **macOS ในเครื่อง (`Terminal.app`)**: ปรับขนาดพอยต์ได้อย่างนุ่มนวล (`8..48 pt` ทีละ `2 pt`) โดยคงขนาดหน้าต่างไว้
> - **ผ่าน SSH ไปยัง Linux ใน `Ghostty`**: ซูมตัวอักษรได้อย่างนุ่มนวลด้วย `Cmd++` / `Cmd+-` / `Cmd+0` พร้อมจัดบรรทัดใหม่ทันทีผ่าน `SIGWINCH`
> - **ผ่าน SSH ไปยัง Linux ใน `Kitty 0.40+`**: ปรับได้ 6 ระดับอย่างนุ่มนวล (`1.25x` .. `3x`) ผ่าน `OSC 66` อัตโนมัติโดยไม่ต้องใช้บริดจ์
> - **Ubuntu Desktop ในเครื่อง**: ปรับขนาด `pt` โดยตรงใน `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) และ `XTerm` (`OSC 50`)
> - **TTY / SSH ทั่วไป**: รองรับ VT100 `DECDHL` (`1x` / `2x` / `2x bold`)

## ติดตั้งรุ่นคอมไพล์สำเร็จ (ไม่ต้องคอมไพล์เอง)

ไบนารีสำเร็จรูปแยกสำหรับ **Ubuntu / Linux (x86_64)** และ **macOS (Apple Silicon arm64)** เผยแพร่อยู่ที่หน้า [Releases](https://github.com/mkoldaev/BibleFullSearch/releases)

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-th-v1.0.4/bible_search-th-linux-x86_64 -o bible_search-th
chmod +x bible_search-th
./bible_search-th
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-th-v1.0.4/bible_search-th-macos-arm64 -o bible_search-th
chmod +x bible_search-th
xattr -d com.apple.quarantine bible_search-th 2>/dev/null || true
./bible_search-th
```

## คอมไพล์จากซอร์สโค้ด (Linux และ macOS)

ต้องการเพียงคอมไพเลอร์ **C++20** (`g++` หรือ `clang++`) และ `make` หรือ `cmake` (3.16+) เท่านั้น

ใช้ `make`:
```bash
git clone -b lang/th https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

หรือใช้ `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## การค้นหาผ่านบรรทัดคำสั่ง (CLI)

```bash
./build/bible_search --search "เพราะว่าพระเจ้าทรงรักโลก แต่มีชีวิตนิรันดร์"
./build/bible_search --search '"จงให้มีความสว่าง"'
./build/bible_search --lang-info
./build/bible_search --help
```

## การรันชุดทดสอบ

```bash
make test
```

## สาขาภาษาอื่นๆ (50 ภาษา)

สาขา `lang/th` นี้ให้บริการเวอร์ชันภาษาไทยพร้อมส่วนติดต่อผู้ใช้ภาษาไทยครบถ้วน สาขาหลัก `main` เป็นภาษารัสเซีย (`ru`) ส่วนภาษาอื่นๆ จาก `bible50cpp` อยู่ในสาขา `lang/<code>` แยกกัน พร้อม TUI และ `README.md` ที่แปลเป็นภาษานั้นๆ รวมถึงรีลีส `lang-<code>-v*` สำหรับ Linux และ macOS

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.4)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
