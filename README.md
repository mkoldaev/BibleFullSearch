# BibleFullSearch — ქართული (ბიბლია)

ავტონომიური ინტერაქტიული **C++20** ტერმინალური პროგრამა ბიბლიის წასაკითხად და მყისიერი სრულტექსტოვანი ძებნისთვის (**ქართული თარგმანი**).

ბიბლიის სრული ტექსტი (**66 წიგნი, 1191 თავი, 31 319 მუხლი**) გენერირებულია [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/ka`) რეპოზიტორიიდან და **ჩაშენებულია პირდაპირ ერთ შესრულებად ფაილში** — გარე ტექსტური ფაილები ან დამატებითი ბიბლიოთეკები (`ncurses`, `sqlite`, `icu`) არ არის საჭირო. მუშაობს **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) და **macOS** (`Terminal.app`, `Ghostty`, `Kitty`) ტერმინალებში.

## შესაძლებლობები

- **სრულად ჩაშენებული ბიბლია**: 66 წიგნი სინოდალური თანმიმდევრობით და მყისიერი `O(1)` წვდომით ნებისმიერ თავსა და მუხლზე.
- **Unicode სიტყვების ზუსტი გადატანა**: ლოკალისგან დამოუკიდებელი UTF-8 სიგანის გამოთვლა (`LC_ALL=C` უსაფრთხო), მუხლების ნუმერაციის გასწორება და ტექსტის მყისიერი გადაწყობა ფანჯრის ზომის შეცვლისას (`SIGWINCH`).
- **მუდმივი ქვედა სტატუსის ზოლი**: ყოველთვის აჩვენებს მიმდინარე წიგნის ნომერსა და სახელს, თავს, ზედა ხილულ მუხლს და მასშტაბირების რეჟიმს.
- **კითხვის პოზიციის ავტომატური შენახვა**: პირველ გაშვებაზე ხსნის დაბადების 1-ელ თავს; გასვლისას ატომურად ინახავს წიგნს, თავს, პოზიციასა და შრიფტის ზომას ფაილში `~/.config/biblefullsearch/state_ka.conf`.
- **სწრაფი სრულტექსტოვანი ძებნა (BM25)**: ფონური ასინქრონული ინდექსაცია (~3 მწმ გაშვებისას), ზუსტი ფრაზები ბრჭყალებში (`"იყოს ნათელი"`), პრეფიქსული ძებნა (`საუკუნ*`) და ნაპოვნი სიტყვების გამოკვეთა როგორც შედეგების სიაში, ისე თავის ტექსტში.

## კლავიატურის მალსახმობები

| მალსახმობი | მოქმედება | ალტერნატიული კლავიში (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | შემდეგი / წინა თავი (გადადის წიგნებს შორის) | — |
| `Left Shift + →` / `←` | შემდეგი / წინა წიგნი | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | თავის ტექსტის გადახვევა | `j` / `k`, `Space`, მაუსის ბორბალი |
| `Ctrl + Shift + C` | მიმდინარე წიგნის თავის ნომერზე გადასვლა | `c` |
| `Ctrl + Shift + B` | წიგნზე გადასვლა ნომრით (`1..66`) ან ცოცხალი ფილტრით | `b` |
| `Ctrl + Shift + F` | სრულტექსტოვანი ძებნის გახსნა მთელ ბიბლიაში | `f` ან `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | შრიფტის გადიდება / შემცირება / აღდგენა | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (ძებნის შედეგებში) | არჩეულ მუხლზე გადასვლა გამოკვეთით | — |
| `n` / `N` | ძებნის შემდეგი / წინა შედეგი | `r` (შედეგებზე დაბრუნება) |
| `Esc` | შეყვანის ველის დახურვა / გამოკვეთის მოხსნა | — |
| `q` / `Ctrl + Q` | გასვლა და კითხვის პოზიციის შენახვა | — |

> **შრიფტის მასშტაბირება და ტერმინალების მხარდაჭერა**:
> - **ლოკალური macOS (`Terminal.app`)**: გლუვი ნატიური ზომის ცვლილება (`8..48 pt`, ბიჯი `2 pt`) ფანჯრის საზღვრების შენარჩუნებით.
> - **SSH-ით Linux-ზე `Ghostty`-ში**: გლუვი ნატიური მასშტაბირება `Cmd++` / `Cmd+-` / `Cmd+0`-ით და მყისიერი `SIGWINCH` გადაწყობით.
> - **SSH-ით Linux-ზე `Kitty 0.40+`-ში**: 6 გლუვი საფეხური (`1.25x` .. `3x`) ავტომატურად აღმოჩენილი `OSC 66`-ით დამატებითი ხიდის გარეშე.
> - **ლოკალური Ubuntu Desktop**: ნატიური `pt` მასშტაბირება `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) და `XTerm` (`OSC 50`) ტერმინალებში.
> - **ჩვეულებრივი TTY / SSH**: აპარატურული VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## მზა რელიზის დაყენება (კომპილაციის გარეშე)

ცალკეული ნატიური ფაილები **Ubuntu / Linux (x86_64)** და **macOS (Apple Silicon arm64)** სისტემებისთვის გამოქვეყნებულია [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) განყოფილებაში.

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-ka-v1.0.0/bible_search-ka-linux-x86_64 -o bible_search-ka
chmod +x bible_search-ka
./bible_search-ka
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-ka-v1.0.0/bible_search-ka-macos-arm64 -o bible_search-ka
chmod +x bible_search-ka
xattr -d com.apple.quarantine bible_search-ka 2>/dev/null || true
./bible_search-ka
```

## აწყობა საწყისი კოდიდან (Linux და macOS)

საჭიროა მხოლოდ **C++20** კომპილატორი (`g++` ან `clang++`) და `make` ან `cmake` (3.16+).

`make`-ის გამოყენებით:
```bash
git clone -b lang/ka https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

ან `cmake`-ის გამოყენებით:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## არაინტერაქტიული CLI ძებნა

```bash
./build/bible_search --search "შეიყვარა ღმერთმა ქვეყანა"
./build/bible_search --search '"იყოს ნათელი"'
./build/bible_search --lang-info
./build/bible_search --help
```

## ტესტების გაშვება

```bash
make test
```

## სხვა ენოვანი შტოები (50 ენა)

ეს `lang/ka` შტო შეიცავს ქართულ ნატიურ აწყობასა და ინტერფეისს. ძირითადი შტო `main` რუსულია (`ru`), ხოლო `bible50cpp`-ის დანარჩენი ენები განთავსებულია ცალკეულ `lang/<code>` შტოებში ლოკალიზებული TUI-ით, ლოკალიზებული `README.md`-ით და ცალკეული `lang-<code>-v*` რელიზებით Linux-ისა და macOS-ისთვის.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
