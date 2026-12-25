# BibleFullSearch — Türkçe (Kutsal Kitap Yeni Çeviri)

Anında tam metin aramalı, bağımsız ve etkileşimli **C++20** uçbirim Kutsal Kitap okuyucusu (**Türkçe — Kutsal Kitap Yeni Çeviri**).

Tüm Kutsal Kitap metni (**66 kitap, 1191 bölüm, 29 688 ayet**) [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/tr`) kaynağından üretilip **doğrudan tek bir çalıştırılabilir ikili dosyanın içine gömülmüştür** — harici metin dosyaları veya çalışma zamanı kütüphaneleri (`ncurses`, `sqlite`, `icu`) gerekmez. **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) ve **macOS** (`Terminal.app`, `Ghostty`, `Kitty`) üzerinde yerel olarak çalışır.

## Özellikler

- **Gömülü Tam Kutsal Kitap**: standart kanonik sırada 66 kitap ve herhangi bir bölüm ile ayete anında `O(1)` erişim.
- **Unicode Satır Kaydırma**: yerel ayar bağımsız UTF-8 genişlik hesaplaması (`LC_ALL=C` uyumlu), asılı ayet numarası girintisi ve pencere yeniden boyutlandırıldığında (`SIGWINCH`) anında yeniden akış.
- **Kalıcı Alt Durum Çubuğu**: geçerli kitap numarasını ve adını, bölümü, üstte görünen ayeti ve yakınlaştırma göstergesini her zaman gösterir.
- **Otomatik Okuma Konumu Kaydı**: ilk açılışta Yaratılış 1 ile başlar; çıkışta kitap, bölüm, ayet konumu ve yazı tipi boyutunu atomik olarak `~/.config/biblefullsearch/state_tr.conf` dosyasına kaydeder.
- **Hızlı Tam Metin Araması (BM25)**: arka planda eşzamansız dizinleme (~3 ms başlangıç), büyük/küçük harf duyarsız arama, tırnak içinde tam ifade araması (`"ve ışık oldu"`), önek araması (`kurtul*`) ve hem sonuç listesinde hem bölüm görünümünde eşleşme vurgulama.

## Klavye Kısayolları

| Kısayol | İşlem | Yedek Tuş (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Sonraki / önceki bölüm (kitap sınırlarını otomatik aşar) | — |
| `Left Shift + →` / `←` | Sonraki / önceki kitap | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Bölüm metnini kaydır | `j` / `k`, `Space`, fare tekerleği |
| `Ctrl + Shift + C` | Geçerli kitaptaki bölüm numarasına git | `c` |
| `Ctrl + Shift + B` | Numara (`1..66`) veya canlı ad filtresi ile kitaba git | `b` |
| `Ctrl + Shift + F` | Tüm Kutsal Kitap'ta tam metin aramasını aç | `f` veya `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Yazı tipi boyutunu büyüt / küçült / sıfırla | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (arama sonuçlarında) | Seçili ayete vurgulanmış olarak git | — |
| `n` / `N` | Sonraki / önceki arama eşleşmesi | `r` (sonuçlara dön) |
| `Esc` | Giriş satırını kapat / vurguları temizle | — |
| `q` / `Ctrl + Q` | Okuma konumunu kaydedip çık | — |

> **Yazı Tipi Ölçekleme ve Uçbirim Desteği**:
> - **Yerel macOS (`Terminal.app`)**: pencere boyutlarını koruyarak akıcı nokta boyutu ölçekleme (`8..48 pt`, `2 pt` adımlarla).
> - **`Ghostty` ile Linux'a SSH**: `Cmd++` / `Cmd+-` / `Cmd+0` ile akıcı yazı yakınlaştırma ve anında `SIGWINCH` yeniden satır kaydırma.
> - **`Kitty 0.40+` ile Linux'a SSH**: herhangi bir köprü gerektirmeden otomatik algılanan `OSC 66` ile 6 akıcı adım (`1.25x` .. `3x`).
> - **Yerel Ubuntu Desktop**: `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) ve `XTerm` (`OSC 50`) üzerinde yerel `pt` ölçekleme.
> - **Düz TTY / SSH**: donanımsal VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Hazır Sürümü Kur (Derleme Gerektirmez)

**Ubuntu / Linux (x86_64)** ve **macOS (Apple Silicon arm64)** için ayrı yerel ikili dosyalar [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) sayfasında yayınlanmaktadır.

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-tr-v1.0.0/bible_search-tr-linux-x86_64 -o bible_search-tr
chmod +x bible_search-tr
./bible_search-tr
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-tr-v1.0.0/bible_search-tr-macos-arm64 -o bible_search-tr
chmod +x bible_search-tr
xattr -d com.apple.quarantine bible_search-tr 2>/dev/null || true
./bible_search-tr
```

## Kaynak Koddan Derle (Linux ve macOS)

Yalnızca bir **C++20** derleyicisi (`g++` veya `clang++`) ve `make` veya `cmake` (3.16+) gerekir.

`make` kullanarak:
```bash
git clone -b lang/tr https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Veya `cmake` kullanarak:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Etkileşimsiz Komut Satırı Araması (CLI)

```bash
./build/bible_search --search "tanrı dünyayı sevdi"
./build/bible_search --search '"ve ışık oldu"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Testleri Çalıştırma

```bash
make test
```

## Diğer Dil Dalları (50 Dil)

Bu `lang/tr` dalı, tam Türkçe arayüzle yerel Türkçe sürümü sunar. Varsayılan `main` dalı Rusçadır (`ru`); `bible50cpp` içindeki diğer diller, yerelleştirilmiş TUI, yerelleştirilmiş `README.md` ve Linux ile macOS için ayrı `lang-<code>-v*` sürümleriyle kendi `lang/<code>` dallarında yer alır.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.0)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.0)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.0)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.0)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.0)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.0)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.0)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.0)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.0)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.0)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.0)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.0)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.0)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.0)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.0)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.0)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.0)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.0)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.0)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.0)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.0)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.0)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.0)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.0)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.0)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.0)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.0)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.0)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.0)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.0)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.0)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
