# BibleFullSearch — Ελληνικά (Αγία Γραφή — Βάμβα)

Ένας αυτόνομος διαδραστικός αναγνώστης της Αγίας Γραφής σε τερματικό, γραμμένος σε **C++20**, με άμεση αναζήτηση πλήρους κειμένου (**Ελληνικά — Μετάφραση Βάμβα**).

Ολόκληρο το κείμενο της Αγίας Γραφής (**66 βιβλία, 1191 κεφάλαια, 31 102 εδάφια**) παράγεται από το [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/gr`) και **ενσωματώνεται απευθείας σε ένα μόνο εκτελέσιμο αρχείο** — χωρίς εξωτερικά αρχεία κειμένου ή βιβλιοθήκες χρόνου εκτέλεσης (`ncurses`, `sqlite`, `icu`). Λειτουργεί εγγενώς σε **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) και **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Χαρακτηριστικά

- **Πλήρης ενσωματωμένη Αγία Γραφή**: 66 βιβλία σε κανονική σειρά με άμεση πρόσβαση `O(1)` σε κάθε κεφάλαιο και εδάφιο.
- **Αναδίπλωση κειμένου Unicode**: υπολογισμός πλάτους UTF-8 ανεξάρτητος από το locale (`LC_ALL=C`), εσοχές αριθμών εδαφίων και ζωντανή αναδιαμόρφωση κατά την αλλαγή μεγέθους παραθύρου (`SIGWINCH`).
- **Μόνιμη κάτω γραμμή κατάστασης**: εμφανίζει πάντα τον αριθμό και το όνομα του βιβλίου, το κεφάλαιο, το πρώτο ορατό εδάφιο και την ένδειξη ζουμ.
- **Αυτόματη αποθήκευση θέσης ανάγνωσης**: ανοίγει τη Γένεση 1 στην πρώτη εκκίνηση· αποθηκεύει ατομικά το βιβλίο, το κεφάλαιο, τη θέση εδαφίου και το μέγεθος γραμματοσειράς στο `~/.config/biblefullsearch/state_gr.conf` κατά την έξοδο.
- **Γρήγορη αναζήτηση πλήρους κειμένου (BM25)**: ασύγχρονη ευρετηρίαση στο παρασκήνιο (~3 ms εκκίνηση), αναζήτηση ανεξαρτήτως πεζών/κεφαλαίων, ακριβείς φράσεις σε εισαγωγικά (`"γενηθήτω φώς"`), αναζήτηση προθέματος (`αιώνι*`) και επισήμανση των αποτελεσμάτων.

## Συντομεύσεις πληκτρολογίου

| Συντόμευση | Ενέργεια | Εναλλακτικό πλήκτρο (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Επόμενο / προηγούμενο κεφάλαιο (μετάβαση και σε επόμενο βιβλίο) | — |
| `Left Shift + →` / `←` | Επόμενο / προηγούμενο βιβλίο | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Κύλιση κειμένου κεφαλαίου | `j` / `k`, `Space`, τροχός ποντικιού |
| `Ctrl + Shift + C` | Μετάβαση σε αριθμό κεφαλαίου στο τρέχον βιβλίο | `c` |
| `Ctrl + Shift + B` | Επιλογή βιβλίου με αριθμό (`1..66`) ή ζωντανό φιλτράρισμα ονόματος | `b` |
| `Ctrl + Shift + F` | Άνοιγμα αναζήτησης πλήρους κειμένου σε όλη την Αγία Γραφή | `f` ή `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Μεγέθυνση / σμίκρυνση / επαναφορά γραμματοσειράς | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (στα αποτελέσματα) | Μετάβαση στο επιλεγμένο εδάφιο με επισήμανση | — |
| `n` / `N` | Επόμενο / προηγούμενο αποτέλεσμα αναζήτησης | `r` (επιστροφή στα αποτελέσματα) |
| `Esc` | Κλείσιμο πεδίου εισαγωγής / εκκαθάριση επισημάνσεων | — |
| `q` / `Ctrl + Q` | Έξοδος και αποθήκευση θέσης ανάγνωσης | — |

> **Κλιμάκωση γραμματοσειράς & υποστήριξη τερματικών**:
> - **Τοπικά σε macOS (`Terminal.app`)**: ομαλή εγγενής αλλαγή μεγέθους σε στιγμές (`8..48 pt`, βήμα `2 pt`) διατηρώντας τις διαστάσεις του παραθύρου.
> - **Μέσω SSH σε Linux με `Ghostty`**: ομαλό εγγενές ζουμ με `Cmd++` / `Cmd+-` / `Cmd+0` και άμεση αναδίπλωση `SIGWINCH`.
> - **Μέσω SSH σε Linux με `Kitty 0.40+`**: 6 ομαλά βήματα (`1.25x` .. `3x`) μέσω αυτόματης ανίχνευσης `OSC 66`.
> - **Τοπικά σε Ubuntu Desktop**: εγγενής κλιμάκωση `pt` σε `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) και `XTerm` (`OSC 50`).
> - **Απλό TTY / SSH**: υλικό VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Εγκατάσταση έτοιμης έκδοσης (χωρίς μεταγλώττιση)

Ξεχωριστά εγγενή εκτελέσιμα για **Ubuntu / Linux (x86_64)** και **macOS (Apple Silicon arm64)** δημοσιεύονται στη σελίδα [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-gr-v1.0.0/bible_search-gr-linux-x86_64 -o bible_search-gr
chmod +x bible_search-gr
./bible_search-gr
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-gr-v1.0.0/bible_search-gr-macos-arm64 -o bible_search-gr
chmod +x bible_search-gr
xattr -d com.apple.quarantine bible_search-gr 2>/dev/null || true
./bible_search-gr
```

## Μεταγλώττιση από πηγαίο κώδικα (Linux & macOS)

Απαιτείται μόνο ένας μεταγλωττιστής **C++20** (`g++` ή `clang++`) και `make` ή `cmake` (3.16+).

Με χρήση `make`:
```bash
git clone -b lang/gr https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Ή με χρήση `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Μη διαδραστική αναζήτηση CLI

```bash
./build/bible_search --search "θεός ηγάπησεν κόσμον"
./build/bible_search --search '"γενηθήτω φώς"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Εκτέλεση δοκιμών

```bash
make test
```

## Άλλοι γλωσσικοί κλάδοι (50 γλώσσες)

Αυτός ο κλάδος `lang/gr` παρέχει την ελληνική έκδοση και διεπαφή. Ο προεπιλεγμένος κλάδος `main` είναι στα ρωσικά (`ru`), ενώ οι υπόλοιπες γλώσσες από το `bible50cpp` βρίσκονται σε ξεχωριστούς κλάδους `lang/<code>` με εξελληνισμένο/τοπικοποιημένο TUI, τοπικοποιημένο `README.md` και ξεχωριστές εκδόσεις `lang-<code>-v*` για Linux και macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
