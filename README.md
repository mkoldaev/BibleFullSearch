# BibleFullSearch — 日本語（口語訳聖書）

高速な全文検索を備えた **C++20** 製の独立型対話ターミナル聖書リーダー（**日本語・口語訳聖書 1955**）です。

聖書全巻の本文（**全 66 巻、1189 章、31 387 節**）は [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/jap`) から生成され、**単一の実行ファイルに直接埋め込まれています**。外部テキストファイルや追加ライブラリ（`ncurses`、`sqlite`、`icu`）は一切不要で、**Ubuntu / Linux**（TTY、SSH、tmux、GNOME Terminal、Alacritty、Kitty、Konsole、XTerm）および **macOS**（`Terminal.app`、`Ghostty`、`Kitty`）でそのまま動作します。

## 主な機能

- **完全内蔵の聖書本文**: 標準正典順の全 66 巻を収録し、任意の章・節へ `O(1)` で即座にアクセス可能。
- **日本語全角文字対応の折り返し**: ロケールに依存しない UTF-8 表示幅計算（`LC_ALL=C` 環境でも安全）により、空白のない日本語文章も美しく折り返し、ウィンドウリサイズ（`SIGWINCH`）時に即座に再描画。
- **常時表示の下部ステータスバー**: 現在の書巻番号・書名、章番号、先頭表示節、フォント拡大率を常に表示。
- **読書位置の自動保存**: 初回起動時は創世記第 1 章を開き、終了時に書巻・章・スクロール位置・文字サイズを `~/.config/biblefullsearch/state_jap.conf` へ安全に保存。
- **高速な日本語全文検索（BM25）**: 起動直後にバックグラウンドで非同期インデックス構築（画面表示まで約 3 ms）。複数キーワード検索、引用符による完全一致フレーズ検索（`"光あれ"`）、結果一覧と本文内でのハイライト表示に対応。

## キーボードショートカット

| ショートカット | 操作 | 代替キー（TTY / SSH / tmux） |
|---|---|---|
| `→` / `←` | 次の章 / 前の章（書巻をまたいで移動） | — |
| `Left Shift + →` / `←` | 次の巻 / 前の巻 | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | 章の本文をスクロール | `j` / `k`, `Space`, マウスホイール |
| `Ctrl + Shift + C` | 現在の書巻内で章番号を指定して移動 | `c` |
| `Ctrl + Shift + B` | 番号（`1..66`）または書名インクリメンタル検索で移動 | `b` |
| `Ctrl + Shift + F` | 聖書全体の全文検索を開く | `f` または `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | 文字サイズを拡大 / 縮小 / リセット | `+` (`=`) / `-` (`_`) / `0` |
| `Enter`（検索結果画面） | 選択した節へハイライト付きで移動 | — |
| `n` / `N` | 次の検索結果 / 前の検索結果 | `r`（結果一覧へ戻る） |
| `Esc` | 入力欄を閉じる / ハイライトを解除 | — |
| `q` / `Ctrl + Q` | 読書位置を保存して終了 | — |

> **フォント拡大と端末対応**:
> - **ローカル macOS (`Terminal.app`)**: ウィンドウ枠を保ったままネイティブにポイントサイズを滑らか調整（`8..48 pt`、刻み `2 pt`）。
> - **SSH 経由 Linux (`Ghostty`)**: `Cmd++` / `Cmd+-` / `Cmd+0` で滑らかにズームし、`SIGWINCH` で日本語折り返しを即時再計算。
> - **SSH 経由 Linux (`Kitty 0.40+`)**: 自動検出される `OSC 66` によりブリッジ不要で 6 段階ズーム（`1.25x` .. `3x`）。
> - **ローカル Ubuntu デスクトップ**: `GNOME Terminal`（`gsettings`）、`Alacritty`（`alacritty msg`）、`Kitty`（`kitty @ set-font-size`）、`Konsole`（D-Bus）、`XTerm`（`OSC 50`）でネイティブ `pt` 調整。
> - **基本 TTY / SSH**: ハードウェア VT100 `DECDHL`（`1x` / `2x` / `2x bold`）。

## ビルド済みリリースの導入（コンパイル不要）

**Ubuntu / Linux (x86_64)** および **macOS (Apple Silicon arm64)** 向けのネイティブ実行ファイルが [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) で公開されています。

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-jap-v1.0.4/bible_search-jap-linux-x86_64 -o bible_search-jap
chmod +x bible_search-jap
./bible_search-jap
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-jap-v1.0.4/bible_search-jap-macos-arm64 -o bible_search-jap
chmod +x bible_search-jap
xattr -d com.apple.quarantine bible_search-jap 2>/dev/null || true
./bible_search-jap
```

## ソースコードからビルド（Linux / macOS）

**C++20** 対応コンパイラ（`g++` または `clang++`）と `make` もしくは `cmake`（3.16+）のみが必要です。

`make` を使う場合:
```bash
git clone -b lang/jap https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

または `cmake` を使う場合:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## 非対話型 CLI 検索

```bash
./build/bible_search --search "永遠の命"
./build/bible_search --search '"光あれ"'
./build/bible_search --lang-info
./build/bible_search --help
```

## テストの実行

```bash
make test
```

## その他の言語ブランチ（全 50 言語）

この `lang/jap` ブランチは日本語の本文と UI を収録した専用ビルドです。デフォルトブランチ `main` はロシア語（`ru`）であり、`bible50cpp` の他言語はそれぞれの `lang/<code>` ブランチに現地語 TUI、現地語 `README.md`、および Linux/macOS 向け `lang-<code>-v*` リリースとして提供されています。

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.4)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
