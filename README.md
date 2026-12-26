# BibleFullSearch — 中文（和合本圣经）

一款基于 **C++20** 的独立交互式终端圣经阅读与全文搜索程序（**简体中文和合本**）。

整本圣经文本（**66 卷书、1189 章、31 032 节经文**）由 [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/zh`) 生成并**直接编译进单个可执行文件**，无需任何外部文本文件或第三方运行库（无需 `ncurses`、`sqlite`、`icu`）。原生支持 **Ubuntu / Linux** 与 **macOS** 终端。

## 主要功能

- **内置完整圣经文本**：包含全部 66 卷书，任意章节与经文 `O(1)` 瞬时读取。
- **中文宽字符精准换行**：不依赖系统区域设置（`LC_ALL=C` 下同样准确计算中文双宽字符与标点），支持无空格中文自动换行以及终端缩放（`SIGWINCH`）实时重排。
- **固定底部状态栏**：始终显示当前书卷编号与名称、章号、顶部可见节号及字体缩放状态。
- **自动记忆阅读位置**：首次运行自动打开《创世记》第 1 章；退出时原子保存书卷、章号、滚动位置与字体设置到 `~/.config/biblefullsearch/state_zh.conf`。
- **极速中文全文检索（BM25）**：启动后后台异步构建汉字索引（约 3 毫秒即可显示界面），支持多词组合、精准短语引号搜索（`"要有光"`）以及搜索列表和经文正文的高亮定位。

## 快捷键说明

| 快捷键 | 功能 | 备用键（TTY / SSH / tmux） |
|---|---|---|
| `→` / `←` | 下一章 / 上一章（自动跨卷切换） | — |
| `Left Shift + →` / `←` | 下一卷 / 上一卷 | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | 滚动当前章经文 | `j` / `k`, `Space`, 鼠标滚轮 |
| `Ctrl + Shift + C` | 输入当前书卷的章号跳转 | `c` |
| `Ctrl + Shift + B` | 输入书卷编号（`1..66`）或书名实时筛选跳转 | `b` |
| `Ctrl + Shift + F` | 打开全本圣经全文搜索 | `f` 或 `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | 放大 / 缩小 / 重置字体 | `+` (`=`) / `-` (`_`) / `0` |
| `Enter`（搜索结果页） | 跳转到选中经文并高亮关键词 | — |
| `n` / `N` | 下一条 / 上一条搜索结果 | `r`（返回结果列表） |
| `Esc` | 关闭输入框 / 清除高亮 | — |
| `q` / `Ctrl + Q` | 退出并保存阅读进度 | — |

> **字体缩放与终端适配**：
> - **macOS 本地（`Terminal.app`）**：原生平滑调整字号（`8..48 pt`，步进 `2 pt`），保持窗口尺寸不变。
> - **通过 SSH 连接 Linux（`Ghostty`）**：使用 `Cmd++` / `Cmd+-` / `Cmd+0` 平滑缩放并实时重排中文换行。
> - **通过 SSH 连接 Linux（`Kitty 0.40+`）**：自动探测 `OSC 66`，无需桥接即可提供 6 档平滑放大（`1.25x` .. `3x`）。
> - **Ubuntu 桌面本地终端**：原生支持 `GNOME Terminal`（`gsettings`）、`Alacritty`（`alacritty msg`）、`Kitty`（`kitty @ set-font-size`）、`Konsole`（D-Bus）和 `XTerm`（`OSC 50`）。
> - **基础 TTY / SSH**：硬件 VT100 `DECDHL`（`1x` / `2x` / `2x bold`）。

## 直接下载预编译版本（免编译）

在 [Releases](https://github.com/mkoldaev/BibleFullSearch/releases) 页面提供 **Ubuntu / Linux (x86_64)** 与 **macOS (Apple Silicon arm64)** 各自的独立原生二进制文件。

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-zh-v1.0.5/bible_search-zh-linux-x86_64 -o bible_search-zh
chmod +x bible_search-zh
./bible_search-zh
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-zh-v1.0.5/bible_search-zh-macos-arm64 -o bible_search-zh
chmod +x bible_search-zh
xattr -d com.apple.quarantine bible_search-zh 2>/dev/null || true
./bible_search-zh
```

## 从源码编译（Linux 与 macOS）

仅需支持 **C++20** 的编译器（`g++` 或 `clang++`）以及 `make` 或 `cmake`（3.16+）。

使用 `make`：
```bash
git clone -b lang/zh https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

或使用 `cmake`：
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## 非交互式命令行搜索

```bash
./build/bible_search --search "神爱世人"
./build/bible_search --search '"要有光"'
./build/bible_search --lang-info
./build/bible_search --help
```

## 运行测试

```bash
make test
```

## 其他语言分支（共 50 种语言）

当前 `lang/zh` 分支为简体中文原生界面与经文版本。默认分支 `main` 为俄语（`ru`），其余来自 `bible50cpp` 的语言位于各自的 `lang/<code>` 分支，每个分支均附带母语界面、母语 `README.md` 以及独立的 Linux/macOS `lang-<code>-v*` 发布包。

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.5)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.5)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.5)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.5)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.5)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.5)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.5)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.5)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.5)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.5)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.5)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.5)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.5))
