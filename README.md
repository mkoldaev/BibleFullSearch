# BibleFullSearch — Français (La Sainte Bible — Louis Segond 1910)

Un lecteur biblique interactif autonome en terminal écrit en **C++20** avec recherche plein texte instantanée (**Français — Louis Segond 1910**).

Le texte intégral de la Bible (**66 livres, 1189 chapitres, 31 102 versets**) est généré depuis [mkoldaev/bible50cpp](https://github.com/mkoldaev/bible50cpp) (`lang/fr`) et **intégré directement dans un binaire unique** — aucun fichier texte externe ni bibliothèque d'exécution (`ncurses`, `sqlite`, `icu`) n'est requis. Fonctionne nativement sur **Ubuntu / Linux** (TTY, SSH, tmux, GNOME Terminal, Alacritty, Kitty, Konsole, XTerm) et **macOS** (`Terminal.app`, `Ghostty`, `Kitty`).

## Fonctionnalités

- **Bible complète intégrée** : 66 livres dans l'ordre canonique avec un accès instantané en `O(1)` à n'importe quel chapitre et verset.
- **Retour à la ligne Unicode** : calcul de largeur UTF-8 indépendant de la locale (sûr avec `LC_ALL=C`), numéros de versets en retrait et réagencement en direct lors du redimensionnement (`SIGWINCH`).
- **Barre d'état inférieure permanente** : affiche en permanence le numéro et le nom du livre, le chapitre, le premier verset visible et le niveau de zoom.
- **Sauvegarde automatique de la position de lecture** : ouvre Genèse 1 au premier lancement ; sauvegarde atomiquement le livre, le chapitre, le verset et le zoom dans `~/.config/biblefullsearch/state_fr.conf` à la fermeture.
- **Recherche plein texte rapide (BM25)** : indexation asynchrone en arrière-plan (~3 ms au démarrage), insensible à la casse, phrases exactes entre guillemets (`"la lumière soit"`), recherche par préfixe (`éternel*`) et mise en surbrillance des correspondances.

## Raccourcis clavier

| Raccourci | Action | Touche alternative (TTY / SSH / tmux) |
|---|---|---|
| `→` / `←` | Chapitre suivant / précédent (traverse les limites de livres) | — |
| `Left Shift + →` / `←` | Livre suivant / précédent | `]` / `[` |
| `↑` / `↓`, `PgUp` / `PgDn`, `Home` / `End` | Faire défiler le texte du chapitre | `j` / `k`, `Space`, molette de la souris |
| `Ctrl + Shift + C` | Aller au numéro de chapitre du livre actuel | `c` |
| `Ctrl + Shift + B` | Choisir un livre par numéro (`1..66`) ou par filtre instantané sur le nom | `b` |
| `Ctrl + Shift + F` | Ouvrir la recherche plein texte dans toute la Bible | `f` ou `/` |
| `Ctrl + +` / `Ctrl + -` / `Ctrl + 0` | Agrandir / réduire / réinitialiser la taille de police | `+` (`=`) / `-` (`_`) / `0` |
| `Enter` (dans les résultats) | Aller au verset sélectionné avec surbrillance | — |
| `n` / `N` | Résultat suivant / précédent | `r` (retour aux résultats) |
| `Esc` | Fermer la saisie / effacer la surbrillance | — |
| `q` / `Ctrl + Q` | Quitter et enregistrer la position de lecture | — |

> **Mise à l'échelle de la police et prise en charge des terminaux** :
> - **macOS en local (`Terminal.app`)** : réglage fluide de la taille en points (`8..48 pt`, pas de `2 pt`) en conservant la taille de la fenêtre.
> - **Via SSH vers Linux dans `Ghostty`** : zoom natif fluide via `Cmd++` / `Cmd+-` / `Cmd+0` avec réagencement immédiat `SIGWINCH`.
> - **Via SSH vers Linux dans `Kitty 0.40+`** : 6 niveaux fluides (`1.25x` .. `3x`) via `OSC 66` détecté automatiquement.
> - **Ubuntu Desktop en local** : réglage natif en `pt` dans `GNOME Terminal` (`gsettings`), `Alacritty` (`alacritty msg`), `Kitty` (`kitty @ set-font-size`), `Konsole` (D-Bus) et `XTerm` (`OSC 50`).
> - **TTY / SSH standard** : mode matériel VT100 `DECDHL` (`1x` / `2x` / `2x bold`).

## Installer une version précompilée (sans compilation)

Des binaires natifs distincts pour **Ubuntu / Linux (x86_64)** et **macOS (Apple Silicon arm64)** sont publiés dans [Releases](https://github.com/mkoldaev/BibleFullSearch/releases).

### Ubuntu / Linux (x86_64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-fr-v1.0.5/bible_search-fr-linux-x86_64 -o bible_search-fr
chmod +x bible_search-fr
./bible_search-fr
```

### macOS (Apple Silicon arm64)
```bash
curl -fL https://github.com/mkoldaev/BibleFullSearch/releases/download/lang-fr-v1.0.5/bible_search-fr-macos-arm64 -o bible_search-fr
chmod +x bible_search-fr
xattr -d com.apple.quarantine bible_search-fr 2>/dev/null || true
./bible_search-fr
```

## Compiler depuis les sources (Linux & macOS)

Seuls un compilateur **C++20** (`g++` ou `clang++`) ainsi que `make` ou `cmake` (3.16+) sont nécessaires.

Avec `make` :
```bash
git clone -b lang/fr https://github.com/mkoldaev/BibleFullSearch.git
cd BibleFullSearch
make -j
./build/bible_search
```

Ou avec `cmake` :
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/bible_search
```

## Recherche en ligne de commande (CLI)

```bash
./build/bible_search --search "dieu aimé monde"
./build/bible_search --search '"la lumière soit"'
./build/bible_search --lang-info
./build/bible_search --help
```

## Exécuter les tests

```bash
make test
```

## Autres branches de langues (50 langues)

Cette branche `lang/fr` fournit la version française native et son interface. La branche par défaut `main` est en russe (`ru`), et les autres langues de `bible50cpp` sont maintenues dans des branches dédiées `lang/<code>` avec TUI localisée, `README.md` localisé et des versions `lang-<code>-v*` séparées pour Linux et macOS.

[`af` (Afrikaans)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/af) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-af-v1.0.0)) · [`am` (አማርኛ)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/am) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-am-v1.0.1)) · [`ara` (العربية)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ara) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ara-v1.0.0)) · [`be` (Беларуская)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/be) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-be-v1.0.5)) · [`bg` (Български)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bg) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bg-v1.0.0)) · [`bn` (বাংলা)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/bn) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-bn-v1.0.4)) · [`cs` (Čeština)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/cs) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-cs-v1.0.4)) · [`da` (Dansk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/da) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-da-v1.0.4)) · [`de` (Deutsch)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/de) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-de-v1.0.5)) · [`du` (Nederlands)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/du) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-du-v1.0.4)) · [`en` (English)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/en) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-en-v1.0.5)) · [`es` (Español)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/es) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-es-v1.0.5)) · [`et` (Eesti)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/et) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-et-v1.0.4)) · [`fa` (فارسی)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fa) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fa-v1.0.0)) · [`fi` (Suomi)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fi-v1.0.4)) · [`fr` (Français)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/fr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-fr-v1.0.5)) · [`gr` (Ελληνικά)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/gr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-gr-v1.0.5)) · [`heb` (עברית)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/heb) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-heb-v1.0.1)) · [`hin` (हिन्दी)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hin) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hin-v1.0.0)) · [`hr` (Hrvatski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hr-v1.0.4)) · [`hu` (Magyar)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hu) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hu-v1.0.4)) · [`hy` (Հայերեն)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/hy) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-hy-v1.0.5)) · [`is` (Íslenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/is) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-is-v1.0.4)) · [`it` (Italiano)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/it) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-it-v1.0.5)) · [`jap` (日本語)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/jap) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-jap-v1.0.4)) · [`ka` (ქართული)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ka) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ka-v1.0.5)) · [`kk` (Қазақша)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/kk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-kk-v1.0.0)) · [`ko` (한국어)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ko) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ko-v1.0.4)) · [`la` (Latina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/la) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-la-v1.0.1)) · [`lt` (Lietuvių)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lt-v1.0.4)) · [`lv` (Latviešu)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/lv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-lv-v1.0.0)) · [`mk` (Македонски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/mk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-mk-v1.0.4)) · [`no` (Norsk)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/no) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-no-v1.0.4)) · [`pl` (Polski)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pl-v1.0.4)) · [`pt` (Português)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/pt) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-pt-v1.0.5)) · [`ro` (Română)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ro) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ro-v1.0.4)) · [`ru` (Русский)](https://github.com/mkoldaev/BibleFullSearch/tree/main) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/v1.0.3)) · [`sk` (Slovenčina)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sk-v1.0.4)) · [`sq` (Shqip)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sq) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sq-v1.0.4)) · [`sr` (Српски)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sr-v1.0.4)) · [`sv` (Svenska)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sv) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sv-v1.0.4)) · [`sw` (Kiswahili)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/sw) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-sw-v1.0.5)) · [`tam` (தமிழ்)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tam) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tam-v1.0.4)) · [`th` (ไทย)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/th) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-th-v1.0.4)) · [`tl` (Tagalog)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tl) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tl-v1.0.0)) · [`tr` (Türkçe)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/tr) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-tr-v1.0.5)) · [`uk` (Українська)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/uk) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-uk-v1.0.1)) · [`ur` (اردو)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/ur) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-ur-v1.0.4)) · [`vi` (Tiếng Việt)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/vi) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-vi-v1.0.4)) · [`zh` (中文)](https://github.com/mkoldaev/BibleFullSearch/tree/lang/zh) ([release](https://github.com/mkoldaev/BibleFullSearch/releases/tag/lang-zh-v1.0.5))
