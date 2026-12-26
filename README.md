# BibleFullSearch — 한국어 (개역한글 성경)

초고속 전체 텍스트 검색 기능을 갖춘 **C++20** 기반 독립 실행형 대화식 터미널 성경 리더(**한국어 — 개역한글 성경**)입니다.

성경 전체 본문(**66권, 1189장, 31 287절**)이 [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/ko`)에서 생성되어 **단일 실행 파일에 직접 내장**되어 있으며, 외부 텍스트 파일이나 런타임 라이브러리(`ncurses`, `sqlite`, `icu`)가 전혀 필요하지 않습니다. **Ubuntu / Linux**(TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm)와 **macOS**(`Terminal.app`, `Ghostty`, `Kitty`)에서 네이티브로 동작합니다.

## 주요 기능

- **성경 전권 완전 내장**: 표준 정경 순서의 66권을 수록하며 모든 장과 절에 `O(1)`으로 즉시 접근합니다.
- **유니코드 한글 줄바꿈**: 시스템 로케일에 무관한 UTF-8 폭 계산(`LC_ALL=C` 안전), 절 번호 내어쓰기 정렬 및 터미널 크기 변경(`SIGWINCH`) 시 실시간 줄바꿈 재계산을 지원합니다.
- **고정 하단 상태 표시줄**: 현재 성경 권 번호와 이름, 장 번호, 상단 표시 절 및 글꼴 확대 상태를 항상 표시합니다.
- **읽기 위치 자동 저장**: 첫 실행 시 창세기 1장을 열며, 종료 시 권·장·스크롤 위치·글꼴 크기를 `~/.config/biblefullsearch/state_ko.conf`에 안전하게 저장합니다.
- **고속 전체 텍스트 검색(BM25)**: 시작 시 백그라운드 비동기 색인(~3 ms 내 화면 표시), 따옴표 정확 구문 검색(`"빛이 있으라"`), 접두사 와일드카드(`영생*`) 및 결과 목록과 본문 내 검색어 하이라이트를 지원합니다.

## 단축키 안내

| 단축키 | 동작 | 대체 키 (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | 다음 장 / 이전 장 (권 경계 자동 이동) | — |
| `Left Shift + →` / `←` | 다음 권 / 이전 권 | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | 장 본문 스크롤 | `j` / `k`, `Space`, 마우스 휠 |
| `Ctrl + Shift + C` | 현재 권의 특정 장 번호로 이동 | `c` |
| `Ctrl + Shift + B` | 권 번호(`1..66`) 또는 책 이름 실시간 필터로 이동 | `b` |
| `Ctrl + Shift + F` | 성경 전체 텍스트 검색 열기 | `f` 또는 `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | 글꼴 크기 확대 / 축소 / 초기화 | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (검색 결과에서) | 선택한 절로 하이라이트와 함께 이동 | — |
| `n` / `N` | 다음 / 이전 검색 일치 항목 | `r` (검색 결과로 돌아가기) |
| `Esc` | 입력창 닫기 / 하이라이트 해제 | — |
| `q` / `Ctrl + Q` | 읽기 위치 저장 후 종료 | — |

> **글꼴 확대 및 터미널 지원**:
> - **로컬 macOS (`Terminal.app`)**: 창 크기를 유지하면서 네이티브 포인트 크기를 부드럽게 조절(`8..48 pt`, `2 pt` 단위).
> - **SSH로 Linux 접속 (`Ghostty`)**: `Cmd++` / `Cmd+-` / `Cmd+0`으로 부드럽게 확대·축소하며 `SIGWINCH`로 즉시 줄바꿈 재계산.
> - **SSH로 Linux 접속 (`Kitty 0.40+`)**: 브리지 없이 자동 감지되는 `OSC 66`으로 6단계 부드러운 확대(`1.25x` .. `3x`).
> - **로컬 Ubuntu 데스크톱**: `GNOME Terminal`(`gsettings`), `Alacritty`(`alacritty msg`), `Kitty`(`kitty @ set-font-size`), `Konsole`(D-Bus), `XTerm`(`OSC 50`)에서 네이티브 `pt` 조절.
> - **기본 TTY / SSH**: 하드웨어 VT100 `DECDHL`(`1x` / `2x` / `2x bold`).

## 미리 빌드된 릴리스 설치 (컴파일 불필요)

**Ubuntu / Linux (x86_64)** 및 **macOS (Apple Silicon arm64)**용 개별 네이티브 실행 파일이 [Releases](https://github.com/mkoldaev/BibleFullSearch/releases)에 게시되어 있습니다.

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-ko-v1.0.4/bible_search-ko-linux-x86_64 -o bible_search-ko
chmod +x bible_search-ko
./bible_search-ko
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-ko-v1.0.4/bible_search-ko-macos-arm64 -o bible_search-ko
chmod +x bible_search-ko
xattr -d com.apple.quarantine bible_search-ko 2>/dev/null || true
./bible_search-ko
```

## 소스에서 직접 빌드 (Linux 및 macOS)

**C++20** 컴파일러(`g++` 또는 `clang++`)와 `make` 또는 `cmake`(3.16+)만 있으면 빌드할 수 있습니다.

`make` 사용:
```bash
git clone -b lang/ko https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

또는 `cmake` 사용:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## 비대화형 CLI 검색

```bash
./build/bible_search --search "하나님이 세상을 사랑하사"
./build/bible_search --search '"빛이 있으라"'
./build/bible_search --lang-info
./build/bible_search --help
```

## 테스트 실행

```bash
make test
```

## 다른 언어 브랜치 (50개 언어)

이 `lang/ko` 브랜치는 한국어 네이티브 빌드와 UI를 제공합니다. 기본 브랜치 `main`은 러시아어(`ru`)이며, `bible50cpp`의 다른 언어들은 현지화된 TUI, 현지화된 `README.md`, Linux 및 macOS용 개별 `lang-<code>-v*` 릴리스와 함께 전용 `lang/<code>` 브랜치에 배포됩니다.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.0)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.0)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.0)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.1)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.0)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.0)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.1)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.0)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.0)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.0)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.4)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.0)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.0))
