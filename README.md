# BibleFullSearch — Tiếng Việt (Kinh Thánh Bản Truyền Thống 1926)

Trình đọc Kinh Thánh tương tác độc lập viết bằng **C++20** chạy trên terminal với khả năng tìm kiếm toàn văn tức thì (**Tiếng Việt — Kinh Thánh Bản Truyền Thống 1926**).

Toàn bộ văn bản Kinh Thánh (**66 sách, 1189 chương, 31 375 câu**) được sinh từ [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/vi`) và **nhúng trực tiếp vào duy nhất một tệp thực thi** — không cần tệp văn bản ngoài hay thư viện chạy thêm (`ncurses`, `sqlite`, `icu`). Hoạt động mượt mà trên **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) và **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Tính năng nổi bật

- **Nhúng trọn bộ Kinh Thánh**: 66 sách theo thứ tự quy điển chuẩn với tốc độ truy cập tức thì `O(1)` tới bất kỳ chương và câu nào.
- **Xuống dòng Unicode chính xác**: tính độ rộng UTF-8 độc lập với locale hệ thống (an toàn với `LC_ALL=C`), thụt lề số câu gọn gàng và tự động dàn trang lại ngay khi thay đổi kích thước cửa sổ (`SIGWINCH`).
- **Thanh trạng thái cố định phía dưới**: luôn hiển thị số thứ tự và tên sách hiện tại, số chương, câu đầu tiên đang xem và mức thu phóng phông chữ.
- **Tự động lưu vị trí đọc**: mở Sáng-thế Ký chương 1 trong lần chạy đầu tiên; tự động lưu sách, chương, vị trí câu và cỡ chữ vào `~/.config/biblefullsearch/state_vi.conf` khi thoát.
- **Tìm kiếm toàn văn siêu nhanh (BM25)**: lập chỉ mục bất đồng bộ ở nền (~3 ms khi khởi động), tìm kiếm không phân biệt hoa/thường đầy đủ dấu tiếng Việt, tìm cụm từ chính xác trong ngoặc kép (`"phải có sự sáng"`), tìm theo tiền tố (`thương*`) và tô sáng từ khớp cả ở danh sách kết quả lẫn trang đọc chương.

## Phím tắt bàn phím

| Phím tắt | Chức năng | Phím thay thế (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Chương tiếp theo / trước đó (tự động chuyển qua ranh giới sách) | — |
| `Left Shift + →` / `←` | Sách tiếp theo / trước đó | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Cuộn văn bản chương | `j` / `k`, `Space`, con lăn chuột |
| `Ctrl + Shift + C` | Chuyển đến số chương trong sách hiện tại | `c` |
| `Ctrl + Shift + B` | Chọn sách theo số (`1..66`) hoặc lọc trực tiếp theo tên | `b` |
| `Ctrl + Shift + F` | Mở tìm kiếm toàn văn trong toàn bộ Kinh Thánh | `f` hoặc `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Phóng to / thu nhỏ / đặt lại cỡ chữ | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (trong danh sách kết quả) | Nhảy tới câu đã chọn kèm tô sáng từ khớp | — |
| `n` / `N` | Kết quả tìm kiếm tiếp theo / trước đó | `r` (quay lại danh sách kết quả) |
| `Esc` | Đóng ô nhập liệu / xóa tô sáng | — |
| `q` / `Ctrl + Q` | Thoát và lưu vị trí đọc | — |

> **Thu phóng phông chữ và hỗ trợ Terminal**:
> - **macOS cục bộ (`Terminal.app`)**: thay đổi cỡ chữ mượt mà theo point (`8..48 pt`, bước `2 pt`) vẫn giữ nguyên kích thước cửa sổ.
> - **Qua SSH tới Linux trên `Ghostty`**: phóng to/thu nhỏ mượt mà bằng `Cmd++` / `Cmd+-` / `Cmd+0` kèm dàn dòng tức thì qua `SIGWINCH`.
> - **Qua SSH tới Linux trên `Kitty 0.40+`**: 6 mức mượt mà (`1.25x` .. `3x`) thông qua tự động nhận diện `OSC 66` không cần cầu nối.
> - **Ubuntu Desktop cục bộ**: điều chỉnh `pt` trực tiếp trên `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) và `XTerm` (`OSC 50`).
> - **TTY / SSH thuần**: hỗ trợ phần cứng VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Cài đặt bản phát hành sẵn (Không cần biên dịch)

Các tệp thực thi riêng cho **Ubuntu / Linux (x86_64)** và **macOS (Apple Silicon arm64)** được đăng tại trang [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-vi-v1.0.4/bible_search-vi-linux-x86_64 -o bible_search-vi
chmod +x bible_search-vi
./bible_search-vi
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-vi-v1.0.4/bible_search-vi-macos-arm64 -o bible_search-vi
chmod +x bible_search-vi
xattr -d com.apple.quarantine bible_search-vi 2>/dev/null || true
./bible_search-vi
```

## Biên dịch từ mã nguồn (Linux và macOS)

Chỉ cần trình biên dịch **C++20** (`g++` hoặc `clang++`) cùng `make` hoặc `cmake` (3.16+).

Dùng `make`:
```bash
git clone -b lang/vi https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Hoặc dùng `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Tìm kiếm dòng lệnh không tương tác (CLI)

```bash
./build/bible_search --search "yêu thương thế gian"
./build/bible_search --search '"phải có sự sáng"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Chạy kiểm thử

```bash
make test
```

## Các nhánh ngôn ngữ khác (50 ngôn ngữ)

Nhánh `lang/vi` này cung cấp bản tiếng Việt hoàn chỉnh cùng giao diện tiếng Việt. Nhánh mặc định `main` là tiếng Nga (`ru`), các ngôn ngữ khác từ `bible50cpp` nằm trên các nhánh `lang/<code>` riêng biệt với TUI bản địa hóa, `README.md` bản địa hóa và bản phát hành `lang-<code>-v*` riêng cho Linux và macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.4)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
