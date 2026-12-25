#!/usr/bin/env bash
# Нативная проверка изменения шрифта на Ubuntu БЕЗ моста 127.0.0.1:47831:
# реальный xterm под Xvfb, реальные нажатия клавиш через XTEST (xdotool),
# замер фактического размера окна xterm в пикселях после каждого шага.
#
# Режим 1: xterm с allowFontOps=true  -> окно обязано расти/уменьшаться на каждом шаге (+,+,+,-,-,0).
# Режим 2: штатный xterm (allowFontOps=false) -> шрифт менять нельзя, программа обязана
#          перейти на видимый фоллбэк DECDHL [2x] (zoom_level сохраняется в state.conf).
set -u
BIN="$(realpath "${1:-./build/bible_search}")"
XTERM="${XTERM_BIN:-$(command -v xterm || echo "$HOME/.local/opt/xterm-deb/root/usr/bin/xterm")}"
APPDEF="$(dirname "$(dirname "$(dirname "$XTERM")")")/etc/X11/app-defaults"
[ -d "$APPDEF" ] && export XAPPLRESDIR="$APPDEF"
for t in Xvfb xdotool xwininfo "$XTERM"; do
  command -v "$t" >/dev/null 2>&1 || { echo "SKIP: нет $t"; exit 0; }
done

DISP=":$((90 + RANDOM % 9))"
TMP="$(mktemp -d)"
XT_PID=""
Xvfb "$DISP" -screen 0 3000x2000x24 -nolisten tcp >/dev/null 2>&1 &
XV_PID=$!
trap 'kill $XT_PID $XV_PID 2>/dev/null; rm -rf "$TMP"' EXIT
sleep 0.8
export DISPLAY="$DISP"
unset SSH_CONNECTION SSH_TTY SSH_CLIENT BIBLE_SEARCH_NO_NATIVE_FONT BIBLE_SEARCH_BRIDGE_PORT TMUX \
      GNOME_TERMINAL_SCREEN GNOME_TERMINAL_SERVICE VTE_VERSION KITTY_WINDOW_ID ALACRITTY_SOCKET KONSOLE_DBUS_SERVICE

fail=0
run_mode() {
  local mode="$1" allow="$2" title="bibletest_$1"
  local state="$TMP/state_$mode.conf"
  "$XTERM" -fa "DejaVu Sans Mono" -fs 12 -geometry 90x28 -title "$title" \
    -xrm "XTerm*allowFontOps: $allow" \
    -e env LANG=C.UTF-8 "$BIN" --state "$state" 2>/dev/null &
  XT_PID=$!
  local wid=""
  for _ in $(seq 1 30); do
    wid=$(xdotool search --name "$title" 2>/dev/null | head -1); [ -n "$wid" ] && break; sleep 0.1
  done
  [ -n "$wid" ] || { echo "[$mode] FAIL: окно xterm не найдено"; fail=1; return; }
  sleep 1.2
  xdotool windowfocus --sync "$wid" 2>/dev/null
  sleep 0.3
  size() { xwininfo -id "$wid" | awk '/Width:/{w=$2}/Height:/{h=$2}END{print w"x"h}'; }
  local s0 prev cur
  s0=$(size); prev="$s0"; echo "[$mode] старт:          $s0"
  for key in plus plus plus minus minus 0; do
    xdotool key "$key" 2>/dev/null; sleep 0.7
    cur=$(size); echo "[$mode] после '$key':$( [ "$key" = 0 ] && echo '    ' || echo ' ') $cur"
    if [ "$allow" = true ]; then
      if [ "$key" = 0 ]; then
        [ "$cur" = "$s0" ] || { echo "  FAIL: сброс '0' не вернул исходный размер шрифта"; fail=1; }
      elif [ "$cur" = "$prev" ]; then
        echo "  FAIL: шрифт (размер окна) не изменился"; fail=1
      fi
    fi
    prev="$cur"
  done
  if [ "$allow" = true ]; then
    xdotool key plus 2>/dev/null; sleep 0.7   # оставить 14pt для проверки сохранения
  else
    xdotool key plus 2>/dev/null; sleep 0.5   # DECDHL [2x]
  fi
  xdotool key q 2>/dev/null
  for _ in $(seq 1 30); do kill -0 "$XT_PID" 2>/dev/null || break; sleep 0.1; done
  local st; st=$(grep -E 'font_size|zoom_level' "$state" 2>/dev/null | tr '\n' ' ')
  echo "[$mode] state.conf: $st"
  if [ "$allow" = true ]; then
    grep -q '^font_size=14$' "$state" 2>/dev/null || { echo "  FAIL: font_size=14 не сохранён"; fail=1; }
  else
    grep -q '^zoom_level=1$' "$state" 2>/dev/null || { echo "  FAIL: фоллбэк [2x] не сработал (клавиши не дошли?)"; fail=1; }
  fi
}

run_mode allowfontops true
run_mode stock false

[ $fail = 0 ] && echo "NATIVE_XTERM_FONT_ZOOM_OK" || { echo "NATIVE_XTERM_FONT_ZOOM_FAIL"; exit 1; }
