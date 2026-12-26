# BibleFullSearch — Português (João Ferreira de Almeida)

Um leitor bíblico de terminal interativo e autônomo em **C++20** com busca instantânea de texto completo (**Português — João Ferreira de Almeida**).

Todo o texto bíblico (**66 livros, 1189 capítulos, 31 100 versículos**) é gerado a partir de [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/pt`) e **incorporado diretamente em um único binário** — sem arquivos de texto externos ou bibliotecas de tempo de execução (`ncurses`, `sqlite`, `icu`). Funciona nativamente em **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) e **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Recursos

- **Bíblia completa incorporada**: 66 livros na ordem canônica padrão com acesso instantâneo `O(1)` a qualquer capítulo e versículo.
- **Quebra de linha Unicode**: cálculo de largura UTF-8 independente de localidade (seguro com `LC_ALL=C`), recuo deslocado nos números dos versículos e reajuste automático ao redimensionar a janela (`SIGWINCH`).
- **Barra de status inferior fixa**: exibe sempre o número e o nome do livro atual, o capítulo, o versículo superior visível e o indicador de zoom.
- **Persistência automática da posição de leitura**: abre Gênesis 1 na primeira execução; salva livro, capítulo, versículo e zoom da fonte de forma atômica em `~/.config/biblefullsearch/state_pt.conf` ao sair.
- **Busca rápida de texto completo (BM25)**: indexação assíncrona em segundo plano (~3 ms de inicialização), busca sem distinção entre maiúsculas e minúsculas com acentuação, frases exatas entre aspas (`"haja luz"`), curingas de prefixo (`etern*`) e destaque das ocorrências tanto na lista de resultados quanto na leitura do capítulo.

## Atalhos de Teclado

| Atalho | Ação | Tecla alternativa (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Próximo capítulo / capítulo anterior (cruza limites de livros) | — |
| `Left Shift + →` / `←` | Próximo livro / livro anterior | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Rolar texto do capítulo | `j` / `k`, `Space`, roda do mouse |
| `Ctrl + Shift + C` | Ir para o número do capítulo no livro atual | `c` |
| `Ctrl + Shift + B` | Ir para livro por número (`1..66`) ou filtro dinâmico por nome | `b` |
| `Ctrl + Shift + F` | Abrir busca de texto completo em toda a Bíblia | `f` ou `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Aumentar / diminuir / redefinir tamanho da fonte | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (nos resultados da busca) | Ir para o versículo selecionado com destaque | — |
| `n` / `N` | Próxima / anterior ocorrência da busca | `r` (voltar aos resultados) |
| `Esc` | Fechar campo de entrada / limpar destaques | — |
| `q` / `Ctrl + Q` | Sair e salvar posição de leitura | — |

> **Zoom de Fonte e Suporte a Terminais**:
> - **Local no macOS (`Terminal.app`)**: ajuste nativo suave em pontos (`8..48 pt`, passo de `2 pt`) preservando as dimensões da janela.
> - **Via SSH para Linux no `Ghostty`**: zoom nativo suave com `Cmd++` / `Cmd+-` / `Cmd+0` e reajuste instantâneo via `SIGWINCH`.
> - **Via SSH para Linux no `Kitty 0.40+`**: 6 níveis suaves (`1.25x` .. `3x`) via `OSC 66` detectado automaticamente sem necessidade de ponte.
> - **Local no Ubuntu Desktop**: escala nativa em `pt` no `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) e `XTerm` (`OSC 50`).
> - **TTY / SSH simples**: VT100 `DECDHL` nativo (`1x` / `2x` / `2x bold`).

## Instalar Versão Pré-compilada (Sem Compilação)

Binários nativos separados para **Ubuntu / Linux (x86_64)** e **macOS (Apple Silicon arm64)** são publicados em [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-pt-v1.0.5/bible_search-pt-linux-x86_64 -o bible_search-pt
chmod +x bible_search-pt
./bible_search-pt
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-pt-v1.0.5/bible_search-pt-macos-arm64 -o bible_search-pt
chmod +x bible_search-pt
xattr -d com.apple.quarantine bible_search-pt 2>/dev/null || true
./bible_search-pt
```

## Compilar a partir do Código-fonte (Linux e macOS)

Apenas um compilador **C++20** (`g++` ou `clang++`) e `make` ou `cmake` (3.16+) são necessários.

Usando `make`:
```bash
git clone -b lang/pt https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Ou usando `cmake`:
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Busca CLI Não Interativa

```bash
./build/bible_search --search "deus amou mundo"
./build/bible_search --search '"haja luz"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Executar Testes

```bash
make test
```

## Outras Branches de Idiomas (50 Idiomas)

Esta branch `lang/pt` fornece a compilação e a interface nativas em português. A branch padrão `main` está em russo (`ru`), e os demais idiomas de `bible50cpp` vivem em branches dedicadas `lang/<code>` com TUI localizado, `README.md` localizado e releases separados `lang-<code>-v*` para Linux e macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.5)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.5)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.5)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.5)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.5)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.5)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.5)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.5)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.5)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.5)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.5)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.5)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.5))
