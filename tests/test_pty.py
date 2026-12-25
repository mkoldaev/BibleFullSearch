#!/usr/bin/env python3
"""
Интеграционный PTY-тест для интерактивного headless-режима BibleFullSearch.
Проверяет:
1. Автозагрузку Книги 1, Главы 1 при первом запуске и нижнюю строку статуса.
2. Навигацию стрелками (глава вперёд/назад), Shift+стрелка (книга вперёд/назад).
3. Ввод номера главы (Ctrl+Shift+C) и номера книги (Ctrl+Shift+B).
4. Сохранение позиции прокрутки/книги/главы при выходе и восстановление при перезапуске.
5. Полнотекстовый поиск (Ctrl+Shift+F) с русским запросом и переход к найденному стиху.
6. Многошаговое изменение размера шрифта (12pt -> 14pt -> 16pt -> 18pt -> 16pt -> 14pt)
   через RemoteBridge с проверкой статус-бара, реакции на SIGWINCH (пересчёт переноса слов)
   и сохранения/восстановления font_size после выхода по q.
7. На Linux — устойчивость RemoteBridge к задержке/фрагментации и нативные бэкенды
   Ubuntu Desktop (GNOME Terminal, Alacritty, Kitty, Konsole).
8. При активном 127.0.0.1:47831 — живой тест GET/SET с обязательным возвратом
   исходного размера шрифта терминала.
"""

import fcntl
import os
import pty
import re
import select
import socket
import stat
import struct
import subprocess
import sys
import tempfile
import termios
import threading
import time


ANSI_RE = re.compile(r"\x1b(?:\[[0-9;?]*[A-Za-z]|\][^\x07\x1b]*(?:\x07|\x1b\\)|#[0-9])")


def strip_ansi(text: str) -> str:
    return ANSI_RE.sub("", text)


def set_winsize(fd, rows, cols):
    fcntl.ioctl(fd, termios.TIOCSWINSZ, struct.pack("HHHH", rows, cols, 0, 0))


def read_until(fd, expected=None, timeout=3.0):
    chunks = []
    deadline = time.monotonic() + timeout
    idle_deadline = None
    while time.monotonic() < deadline:
        now = time.monotonic()
        rem = deadline - now
        if expected is None and idle_deadline is not None:
            rem = min(rem, max(0.0, idle_deadline - now))
            if rem <= 0:
                break
        r, _, _ = select.select([fd], [], [], min(0.05, max(0.005, rem)))
        if not r:
            if expected is None and idle_deadline is not None and time.monotonic() >= idle_deadline:
                break
            continue
        try:
            data = os.read(fd, 65536)
            if not data:
                break
            chunks.append(data)
            text = b"".join(chunks).decode("utf-8", errors="replace")
            if expected is not None and expected in text:
                return text
            idle_deadline = time.monotonic() + 0.08
        except OSError:
            break
    return b"".join(chunks).decode("utf-8", errors="replace")


def _setup_ctty():
    os.setsid()
    if hasattr(termios, "TIOCSCTTY"):
        fcntl.ioctl(0, termios.TIOCSCTTY, 0)


def run_session(binary, state_file, initial_expect, steps, extra_env=None,
                unset_env=None, init_size=(24, 90)):
    master, slave = pty.openpty()
    set_winsize(slave, init_size[0], init_size[1])
    env = os.environ.copy()
    env["BIBLE_SEARCH_NO_NATIVE_FONT"] = "1"
    if unset_env:
        for k in unset_env:
            env.pop(k, None)
    if extra_env:
        for k, v in extra_env.items():
            if v is None:
                env.pop(k, None)
            else:
                env[k] = v
    proc = subprocess.Popen(
        [binary, "--state", state_file],
        stdin=slave,
        stdout=slave,
        stderr=slave,
        env=env,
        close_fds=True,
        preexec_fn=_setup_ctty,
    )
    os.close(slave)
    outputs = []
    try:
        out0 = read_until(master, expected=initial_expect, timeout=4.0)
        outputs.append(out0)
        assert initial_expect in out0, (
            f"Expected {initial_expect!r} on startup, got: {strip_ansi(out0)[-300:]!r}"
        )
        for step in steps:
            action = step[0]
            expect = step[1]
            timeout = step[2]
            if isinstance(action, tuple) and action[0] == "RESIZE":
                _, rows, cols = action
                set_winsize(master, rows, cols)
            else:
                os.write(master, action)
            out = read_until(master, expected=expect, timeout=timeout)
            outputs.append(out)
            if expect is not None:
                assert expect in out, (
                    f"Expected {expect!r} after action {action!r}, "
                    f"got: {strip_ansi(out)[-300:]!r}"
                )
        proc.wait(timeout=4.0)
    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait(timeout=2.0)
        os.close(master)
    return proc.returncode, outputs


class MockFontBridge:
    def __init__(self, initial_pt=12, delay_s=0.0, fragment_reply=False):
        self.pt = initial_pt
        self.delay_s = delay_s
        self.fragment_reply = fragment_reply
        self.history = []
        self.stop_event = threading.Event()
        self.lock = threading.Lock()
        self.srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        self.srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self.srv.bind(("127.0.0.1", 0))
        self.port = self.srv.getsockname()[1]
        self.srv.listen(16)
        self.srv.settimeout(0.2)
        self.thread = threading.Thread(target=self._serve, daemon=True)
        self.thread.start()

    def _serve(self):
        while not self.stop_event.is_set():
            try:
                conn, _ = self.srv.accept()
            except socket.timeout:
                continue
            except OSError:
                break
            threading.Thread(target=self._handle, args=(conn,), daemon=True).start()

    def _send_reply(self, conn, payload: bytes):
        if self.delay_s > 0:
            time.sleep(self.delay_s)
        if self.fragment_reply and len(payload) >= 3:
            mid = len(payload) // 2
            conn.sendall(payload[:mid])
            time.sleep(0.025)
            conn.sendall(payload[mid:])
        else:
            conn.sendall(payload)

    def _handle(self, conn):
        try:
            conn.settimeout(2.0)
            data = conn.recv(128).decode("utf-8", errors="ignore").strip()
            with self.lock:
                self.history.append(data)
                if data == "GET":
                    rep = f"{self.pt}\n".encode("utf-8")
                elif data.startswith("SET "):
                    val = int(data.split()[1])
                    self.pt = max(8, min(48, val))
                    rep = f"OK {self.pt}\n".encode("utf-8")
                else:
                    rep = b"PONG\n"
            self._send_reply(conn, rep)
        except Exception:
            pass
        finally:
            try:
                conn.close()
            except Exception:
                pass

    def close(self):
        self.stop_event.set()
        try:
            self.srv.close()
        except Exception:
            pass
        self.thread.join(timeout=1.0)


def query_live_bridge(port=47831, cmd="GET\n", timeout=1.2):
    try:
        with socket.create_connection(("127.0.0.1", port), timeout=timeout) as s:
            s.settimeout(timeout)
            s.sendall(cmd.encode("utf-8"))
            chunks = []
            while True:
                part = s.recv(128)
                if not part:
                    break
                chunks.append(part)
                if b"\n" in part:
                    break
            return b"".join(chunks).decode("utf-8", errors="ignore").strip()
    except OSError:
        return None


def make_executable(path, content):
    with open(path, "w", encoding="utf-8") as f:
        f.write(content)
    os.chmod(path, os.stat(path).st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)


def load_lang_info(binary):
    res = subprocess.run([binary, "--lang-info"], capture_output=True, text=True, check=True)
    info = {}
    for line in res.stdout.splitlines():
        if "=" in line:
            k, v = line.split("=", 1)
            info[k.strip()] = v.strip()
    return info


def test_multistep_bridge_and_sigwinch(binary, tmpdir, lang_info):
    bridge = MockFontBridge(initial_pt=12)
    try:
        state_file = os.path.join(tmpdir, "bridge_state.conf")
        bridge_env = {
            "BIBLE_SEARCH_NO_NATIVE_FONT": None,
            "BIBLE_SEARCH_FORCE_OSC66": None,
            "BIBLE_SEARCH_BRIDGE_PORT": str(bridge.port),
            "SSH_CONNECTION": "127.0.0.1 55555 127.0.0.1 22",
            "SSH_TTY": "/dev/pts/0",
        }

        # Multi-step: 12pt -> 14pt -> 16pt -> 18pt -> 16pt -> 14pt + SIGWINCH reflow
        rc, outs = run_session(
            binary,
            state_file,
            "[12pt]",
            [
                (b"+", "[14pt]", 3.0),
                (("RESIZE", 21, 78), "[14pt]", 2.0),
                (b"=", "[16pt]", 3.0),
                (("RESIZE", 19, 66), "[16pt]", 2.0),
                (b"\x1b[43;5u", "[18pt]", 3.0),
                (("RESIZE", 16, 50), "[18pt]", 2.0),
                (b"-", "[16pt]", 3.0),
                (("RESIZE", 19, 66), "[16pt]", 2.0),
                (b"\x1b[45;5u", "[14pt]", 3.0),
                (("RESIZE", 21, 78), "[14pt]", 2.0),
                (b"q", None, 2.0),
            ],
            extra_env=bridge_env,
            init_size=(24, 90),
        )
        assert rc == 0, f"Bridge session 1 exited with {rc}"

        # Verify status bar row placement after each SIGWINCH
        assert "\x1b[21;1H" in outs[2], "Status bar did not move to row 21 on SIGWINCH"
        assert "\x1b[19;1H" in outs[4], "Status bar did not move to row 19 on SIGWINCH"
        assert "\x1b[16;1H" in outs[6], "Status bar did not move to row 16 on SIGWINCH"
        assert "\x1b[19;1H" in outs[8], "Status bar did not move back to row 19 on SIGWINCH"
        assert "\x1b[21;1H" in outs[10], "Status bar did not move back to row 21 on SIGWINCH"

        # Verify word-wrap reflow on narrow 50-col window
        narrow_frame = outs[6]  # output after RESIZE(16, 50) at 18pt
        assert "[18pt]" in narrow_frame, "Status bar lost [18pt] after SIGWINCH"
        narrow_plain = strip_ansi(narrow_frame)
        assert lang_info["book1_name"] in narrow_plain, "Book 1 header missing after narrow SIGWINCH"
        if lang_info.get("lang_code") == "ru":
            assert "Земля же была" in narrow_plain, "Verse 2 start missing after narrow SIGWINCH"
            assert "Дух Божий" in narrow_plain, "Verse 2 wrapped tail missing after narrow SIGWINCH"
            assert (
                "Земля же была безвидна и пуста, и тьма над бездною, и Дух Божий"
                not in narrow_plain
            ), "Word-wrap did not reflow to 50 cols on SIGWINCH"

        set_cmds = [h for h in bridge.history if h.startswith("SET ")]
        assert set_cmds == ["SET 14", "SET 16", "SET 18", "SET 16", "SET 14"], (
            f"Unexpected bridge SET sequence: {set_cmds}"
        )

        st = open(state_file, encoding="utf-8").read()
        assert "font_size=14\n" in st, f"Expected font_size=14 in state: {st}"
        assert "zoom_level=1\n" in st, f"Expected zoom_level=1 in state: {st}"

        # Restore saved font_size=14 on restart even when bridge reports 12, then reset with '0'
        bridge.pt = 12
        bridge.history.clear()
        rc2, _ = run_session(
            binary,
            state_file,
            "[14pt]",
            [
                (b"0", "[12pt]", 3.0),
                (b"q", None, 2.0),
            ],
            extra_env=bridge_env,
            init_size=(24, 90),
        )
        assert rc2 == 0, f"Bridge session 2 exited with {rc2}"
        set_cmds2 = [h for h in bridge.history if h.startswith("SET ")]
        assert set_cmds2 == ["SET 14", "SET 12"], f"Unexpected restore/reset SET sequence: {set_cmds2}"
        st2 = open(state_file, encoding="utf-8").read()
        assert "font_size=12\n" in st2, f"Expected font_size=12 after reset: {st2}"
    finally:
        bridge.close()

    print("  [OK] Multi-step RemoteBridge (12->14->16->18->16->14), SIGWINCH reflow & persistence")


def test_linux_bridge_latency_and_fragmentation(binary, tmpdir):
    bridge = MockFontBridge(initial_pt=12, delay_s=0.12, fragment_reply=True)
    try:
        state_file = os.path.join(tmpdir, "bridge_slow_state.conf")
        env = {
            "BIBLE_SEARCH_NO_NATIVE_FONT": None,
            "BIBLE_SEARCH_FORCE_OSC66": None,
            "BIBLE_SEARCH_BRIDGE_PORT": str(bridge.port),
            "SSH_CONNECTION": "127.0.0.1 55555 127.0.0.1 22",
        }
        rc, _ = run_session(
            binary,
            state_file,
            "[12pt]",
            [
                (b"+", "[14pt]", 4.0),
                (b"+", "[16pt]", 4.0),
                (b"-", "[14pt]", 4.0),
                (b"q", None, 2.0),
            ],
            extra_env=env,
        )
        assert rc == 0, f"Slow bridge session exited with {rc}"
        set_cmds = [h for h in bridge.history if h.startswith("SET ")]
        assert set_cmds == ["SET 14", "SET 16", "SET 14"], f"Unexpected slow bridge cmds: {set_cmds}"
    finally:
        bridge.close()

    print("  [OK] Linux RemoteBridge WAN latency & TCP fragmentation resilience")


def test_linux_native_desktop_backends(binary, tmpdir):
    bin_dir = os.path.join(tmpdir, "mock_bin")
    os.makedirs(bin_dir, exist_ok=True)
    log_file = os.path.join(tmpdir, "mock_calls.log")
    orig_path = os.environ.get("PATH", "/usr/bin:/bin")
    clean_ssh = [
        "SSH_CONNECTION", "SSH_TTY", "SSH_CLIENT",
        "BIBLE_SEARCH_BRIDGE_PORT", "BIBLE_SEARCH_FORCE_OSC66",
        "GNOME_TERMINAL_SCREEN", "GNOME_TERMINAL_SERVICE", "VTE_VERSION",
        "ALACRITTY_SOCKET", "ALACRITTY_WINDOW_ID",
        "KITTY_WINDOW_ID", "KITTY_LISTEN_ON",
        "KONSOLE_DBUS_SERVICE", "KONSOLE_DBUS_WINDOW", "KONSOLE_VERSION",
        "XTERM_VERSION",
    ]

    # 1) GNOME Terminal mock via gsettings
    gsettings_state = os.path.join(tmpdir, "gsettings_font.txt")
    with open(gsettings_state, "w", encoding="utf-8") as f:
        f.write("Ubuntu Mono 12")
    make_executable(
        os.path.join(bin_dir, "gsettings"),
        f"""#!/usr/bin/env python3
import sys
args = sys.argv[1:]
with open({log_file!r}, "a", encoding="utf-8") as lf:
    lf.write("gsettings " + " ".join(args) + "\\n")
if args[:2] == ["get", "org.gnome.Terminal.ProfilesList"] and args[2] == "default":
    print("'b1dcc9dd-5262-4d8d-a863-c897e6d979b9'")
elif args[0] == "get" and args[-1] == "use-system-font":
    print("false")
elif args[0] == "get" and args[-1] == "font":
    cur = open({gsettings_state!r}, encoding="utf-8").read().strip()
    print("'" + cur + "'")
elif args[0] == "set" and args[-2] == "font":
    with open({gsettings_state!r}, "w", encoding="utf-8") as sf:
        sf.write(args[-1])
""",
    )
    gnome_state = os.path.join(tmpdir, "gnome_state.conf")
    rc, _ = run_session(
        binary,
        gnome_state,
        "[12pt]",
        [
            (b"+", "[14pt]", 3.0),
            (b"+", "[16pt]", 3.0),
            (b"-", "[14pt]", 3.0),
            (b"0", "[12pt]", 3.0),
            (b"q", None, 2.0),
        ],
        unset_env=clean_ssh,
        extra_env={
            "BIBLE_SEARCH_NO_NATIVE_FONT": None,
            "PATH": bin_dir + ":" + orig_path,
            "GNOME_TERMINAL_SCREEN": "/org/gnome/Terminal/screen/1",
            "DISPLAY": ":0",
        },
    )
    assert rc == 0, f"GNOME Terminal mock exited with {rc}"
    calls = open(log_file, encoding="utf-8").read()
    assert "font Ubuntu Mono 14" in calls, f"Missing gsettings 14pt call: {calls}"
    assert "font Ubuntu Mono 16" in calls, f"Missing gsettings 16pt call: {calls}"
    assert "font Ubuntu Mono 12" in calls, f"Missing gsettings 12pt reset call: {calls}"

    # 2) Alacritty mock via `alacritty msg config`
    open(log_file, "w", encoding="utf-8").close()
    make_executable(
        os.path.join(bin_dir, "alacritty"),
        f"""#!/usr/bin/env python3
import sys
with open({log_file!r}, "a", encoding="utf-8") as lf:
    lf.write("alacritty " + " ".join(sys.argv[1:]) + "\\n")
""",
    )
    alacritty_state = os.path.join(tmpdir, "alacritty_state.conf")
    rc, _ = run_session(
        binary,
        alacritty_state,
        "[12pt]",
        [
            (b"+", "[14pt]", 3.0),
            (b"+", "[16pt]", 3.0),
            (b"0", "[12pt]", 3.0),
            (b"q", None, 2.0),
        ],
        unset_env=clean_ssh,
        extra_env={
            "BIBLE_SEARCH_NO_NATIVE_FONT": None,
            "PATH": bin_dir + ":" + orig_path,
            "ALACRITTY_SOCKET": "/tmp/mock-alacritty.sock",
            "ALACRITTY_WINDOW_ID": "42",
        },
    )
    assert rc == 0, f"Alacritty mock exited with {rc}"
    calls = open(log_file, encoding="utf-8").read()
    assert "alacritty msg config -w 42 font.size=14" in calls, f"Missing alacritty 14pt: {calls}"
    assert "alacritty msg config -w 42 font.size=16" in calls, f"Missing alacritty 16pt: {calls}"
    assert "alacritty msg config -w 42 font.size=12" in calls, f"Missing alacritty 12pt: {calls}"

    # 3) Kitty mock via `kitty @ set-font-size`
    open(log_file, "w", encoding="utf-8").close()
    make_executable(
        os.path.join(bin_dir, "kitty"),
        f"""#!/usr/bin/env python3
import sys
with open({log_file!r}, "a", encoding="utf-8") as lf:
    lf.write("kitty " + " ".join(sys.argv[1:]) + "\\n")
if "ls" in sys.argv:
    print("[]")
""",
    )
    kitty_state = os.path.join(tmpdir, "kitty_state.conf")
    rc, _ = run_session(
        binary,
        kitty_state,
        "[12pt]",
        [
            (b"+", "[14pt]", 3.0),
            (b"+", "[16pt]", 3.0),
            (b"0", "[12pt]", 3.0),
            (b"q", None, 2.0),
        ],
        unset_env=clean_ssh,
        extra_env={
            "BIBLE_SEARCH_NO_NATIVE_FONT": None,
            "PATH": bin_dir + ":" + orig_path,
            "KITTY_WINDOW_ID": "1",
            "KITTY_LISTEN_ON": "unix:/tmp/mock-kitty",
        },
    )
    assert rc == 0, f"Kitty mock exited with {rc}"
    calls = open(log_file, encoding="utf-8").read()
    assert "kitty @ --to unix:/tmp/mock-kitty set-font-size 14" in calls, f"Missing kitty 14pt: {calls}"
    assert "kitty @ --to unix:/tmp/mock-kitty set-font-size 16" in calls, f"Missing kitty 16pt: {calls}"
    assert "kitty @ --to unix:/tmp/mock-kitty set-font-size 0" in calls, f"Missing kitty reset: {calls}"

    # 4) Konsole mock via gdbus/qdbus
    open(log_file, "w", encoding="utf-8").close()
    make_executable(
        os.path.join(bin_dir, "qdbus"),
        f"""#!/usr/bin/env python3
import sys
with open({log_file!r}, "a", encoding="utf-8") as lf:
    lf.write("qdbus " + " ".join(sys.argv[1:]) + "\\n")
""",
    )
    konsole_state = os.path.join(tmpdir, "konsole_state.conf")
    rc, _ = run_session(
        binary,
        konsole_state,
        "[12pt]",
        [
            (b"+", "[14pt]", 3.0),
            (b"-", "[12pt]", 3.0),
            (b"0", "[12pt]", 3.0),
            (b"q", None, 2.0),
        ],
        unset_env=clean_ssh,
        extra_env={
            "BIBLE_SEARCH_NO_NATIVE_FONT": None,
            "PATH": bin_dir + ":" + orig_path,
            "KONSOLE_DBUS_SERVICE": "org.kde.konsole-9999",
            "KONSOLE_DBUS_WINDOW": "/konsole/MainWindow_1",
        },
    )
    assert rc == 0, f"Konsole mock exited with {rc}"
    calls = open(log_file, encoding="utf-8").read()
    assert "activateAction enlarge-font" in calls, f"Missing konsole enlarge: {calls}"
    assert "activateAction shrink-font" in calls, f"Missing konsole shrink: {calls}"
    assert "activateAction reset-font" in calls, f"Missing konsole reset: {calls}"

    print("  [OK] Native Ubuntu Desktop backends (GNOME Terminal, Alacritty, Kitty, Konsole)")


def test_live_bridge_47831(binary, tmpdir):
    if os.environ.get("BIBLE_SEARCH_SKIP_LIVE_BRIDGE"):
        print("  [SKIP] Live bridge 127.0.0.1:47831 skipped by BIBLE_SEARCH_SKIP_LIVE_BRIDGE")
        return
    rep = query_live_bridge(47831, "GET\n", timeout=1.2)
    if rep is None:
        print("  [SKIP] Live bridge 127.0.0.1:47831 is not active in this environment")
        return
    try:
        orig_pt = int(rep)
    except ValueError:
        print(f"  [SKIP] Live bridge 127.0.0.1:47831 returned non-integer reply: {rep!r}")
        return
    if not (8 <= orig_pt <= 48):
        print(f"  [SKIP] Live bridge 127.0.0.1:47831 returned out-of-range pt: {orig_pt}")
        return

    step_up = orig_pt <= 46
    target_pt = orig_pt + 2 if step_up else orig_pt - 2
    key_first = b"+" if step_up else b"-"
    key_back = b"-" if step_up else b"+"
    live_state = os.path.join(tmpdir, "live_bridge_state.conf")
    live_env = {
        "BIBLE_SEARCH_NO_NATIVE_FONT": None,
        "BIBLE_SEARCH_FORCE_OSC66": None,
        "BIBLE_SEARCH_BRIDGE_PORT": "47831",
        "SSH_CONNECTION": os.environ.get("SSH_CONNECTION", "127.0.0.1 10000 127.0.0.1 22"),
        "SSH_TTY": os.environ.get("SSH_TTY", "/dev/pts/0"),
    }

    try:
        rc, _ = run_session(
            binary,
            live_state,
            f"[{orig_pt}pt]",
            [
                (key_first, f"[{target_pt}pt]", 4.0),
                (key_back, f"[{orig_pt}pt]", 4.0),
                (b"q", None, 2.0),
            ],
            extra_env=live_env,
        )
        assert rc == 0, f"Live bridge PTY session exited with {rc}"

        # Allow macOS Terminal.app async osascript worker to finish before direct probe
        time.sleep(0.5)

        # Also verify direct GET/SET round-trip against 127.0.0.1:47831
        set_rep = query_live_bridge(47831, f"SET {target_pt}\n", timeout=1.5)
        assert set_rep is not None and set_rep.startswith("OK"), (
            f"Live bridge SET {target_pt} failed: {set_rep!r}"
        )
        time.sleep(0.5)
        got_after_set = query_live_bridge(47831, "GET\n", timeout=1.5)
        assert got_after_set == str(target_pt), (
            f"Live bridge GET after SET {target_pt} returned {got_after_set!r}"
        )
    finally:
        # Mandatory restoration of original terminal font size (wait for any in-flight async refresh)
        time.sleep(0.5)
        restore_rep = query_live_bridge(47831, f"SET {orig_pt}\n", timeout=2.0)
        assert restore_rep is not None and restore_rep.startswith("OK"), (
            f"Failed to restore live bridge font size to {orig_pt}pt: {restore_rep!r}"
        )
        time.sleep(0.5)
        final_pt = query_live_bridge(47831, "GET\n", timeout=2.0)
        assert final_pt == str(orig_pt), (
            f"Live bridge did not restore to {orig_pt}pt (got {final_pt!r})"
        )

    print(f"  [OK] Live bridge 127.0.0.1:47831 GET/SET verified and restored to {orig_pt}pt")


def main():
    binary = sys.argv[1] if len(sys.argv) > 1 else "./build/bible_search"
    lang_info = load_lang_info(binary)
    b1 = lang_info["book1_name"]
    b2 = lang_info["book2_name"]
    b43 = lang_info["book43_name"]
    b1_ch = lang_info["book1_chapters"]
    b2_ch = lang_info["book2_chapters"]
    b43_ch = lang_info["book43_chapters"]
    sample_query = lang_info["sample_query"]
    top_res = subprocess.run(
        [binary, "--search", sample_query, "--limit", "1"],
        capture_output=True, text=True, check=True,
    ).stdout
    m_top = re.search(r"^\[(.+?)\s+(\d+):(\d+)\]", top_res, re.MULTILINE)
    assert m_top, f"CLI search returned no hits for {sample_query!r}: {top_res!r}"
    top_book_name, top_ch, top_v = m_top.group(1), m_top.group(2), m_top.group(3)
    sample_ref = f"{top_book_name} {top_ch}:{top_v}"
    prompt_ch = lang_info["prompt_chapter"].strip()
    prompt_bk = lang_info["prompt_book"].strip()
    prompt_sr = lang_info["prompt_search"].strip()

    with tempfile.TemporaryDirectory() as tmpdir:
        state_file = os.path.join(tmpdir, "state.conf")

        # Session 1: first run -> navigation -> chapter prompt -> book prompt -> scroll -> quit
        rc, _ = run_session(
            binary,
            state_file,
            f"1/{b1_ch}",
            [
                (b"\x1b[C", f"2/{b1_ch}", 2.0),                 # Right -> Book 1 Ch 2
                (b"\x1b[1;2C", b2, 2.0),                        # Shift+Right -> Book 2 Ch 1
                (b"\x1b[67;6u", prompt_ch[:12], 2.0),           # Ctrl+Shift+C
                (b"15\r", f"15/{b2_ch}", 2.0),                  # Chapter 15 -> Book 2 Ch 15
                (b"\x1b[66;6u", prompt_bk[:12], 2.0),           # Ctrl+Shift+B
                (b"43\r", b43, 2.0),                            # Book 43 -> John 1
                (b"\x1b[B\x1b[B\x1b[B\x1b[B\x1b[B", None, 0.5), # Scroll down 5 lines
                (b"\x1b[43;5u", "[2x]", 2.0),                   # Ctrl++ -> 2x DECDHL zoom
                (b"\x1b[43;5u", "[2x bold]", 2.0),              # Ctrl++ -> 2x bold
                (b"\x1b[45;5u", "[2x]", 2.0),                   # Ctrl+- -> 2x
                (b"q", None, 1.0),                              # Quit and save state
            ],
        )
        assert rc == 0, f"Session 1 exited with {rc}"

        assert os.path.isfile(state_file), "State file was not created"
        st_content = open(state_file, encoding="utf-8").read()
        assert "book=43\n" in st_content, f"Unexpected state: {st_content}"
        assert "chapter=1\n" in st_content, f"Unexpected state: {st_content}"
        assert "zoom_level=1\n" in st_content, f"Zoom level not saved: {st_content}"

        # Session 2: restore saved state (including 2x DECDHL zoom) -> full-text search -> jump to top hit -> quit
        rc2, _ = run_session(
            binary,
            state_file,
            "[2x]",
            [
                (b"\x1b[70;6u", prompt_sr[:12], 2.0),                          # Ctrl+Shift+F
                ((sample_query + "\r").encode("utf-8"), sample_ref, 6.0),      # Search & await index
                (b"\r", top_book_name, 2.0),                                   # Jump to top hit
                (b"q", None, 1.0),
            ],
        )
        assert rc2 == 0, f"Session 2 exited with {rc2}"

        st_content2 = open(state_file, encoding="utf-8").read()
        assert f"chapter={top_ch}\n" in st_content2, f"Expected chapter={top_ch} in {st_content2}"

        # Session 3 & 4: OSC 66 gradual fractional scaling (1.25x -> 1.5x -> 1.75x -> 2x) + persistence
        osc_state = os.path.join(tmpdir, "osc_state.conf")
        osc_env = {"BIBLE_SEARCH_NO_NATIVE_FONT": "", "BIBLE_SEARCH_FORCE_OSC66": "1"}
        rc3, _ = run_session(
            binary,
            osc_state,
            b1,
            [
                (b"\x1b[43;5u", "[1.25x]", 2.0),
                (b"\x1b[43;5u", "[1.5x]", 2.0),
                (b"\x1b[43;5u", "[1.75x]", 2.0),
                (b"\x1b[43;5u", "[2x]", 2.0),
                (b"\x1b[45;5u", "[1.75x]", 2.0),
                (b"q", None, 1.0),
            ],
            extra_env=osc_env,
        )
        assert rc3 == 0, f"Session 3 exited with {rc3}"
        rc4, _ = run_session(
            binary,
            osc_state,
            "[1.75x]",
            [(b"q", None, 1.0)],
            extra_env=osc_env,
        )
        assert rc4 == 0, f"Session 4 exited with {rc4}"
        print(f"  [OK] Core TUI ({lang_info['lang_code']}), DECDHL 2x, search & OSC 66 sessions")

        # Session 5 & 6: Multi-step pt scaling via RemoteBridge + SIGWINCH reflow + persistence
        test_multistep_bridge_and_sigwinch(binary, tmpdir, lang_info)

        # Linux-specific resilience & native Ubuntu Desktop backends
        if sys.platform.startswith("linux"):
            test_linux_bridge_latency_and_fragmentation(binary, tmpdir)
            test_linux_native_desktop_backends(binary, tmpdir)
            # Real xterm under Xvfb, no bridge: pixel-measured font steps (skips if tools absent)
            if os.environ.get("BIBLE_SEARCH_SKIP_XTERM"):
                print("  [SKIP] Native xterm check skipped by BIBLE_SEARCH_SKIP_XTERM")
            else:
                script = os.path.join(os.path.dirname(os.path.abspath(__file__)), "native_xterm_check.sh")
                res = subprocess.run(["bash", script, binary], capture_output=True, text=True, timeout=120)
                out = res.stdout.strip()
                if "SKIP:" in out:
                    print("  [SKIP] Native xterm check: " + out.splitlines()[-1])
                else:
                    assert res.returncode == 0 and "NATIVE_XTERM_FONT_ZOOM_OK" in out, (
                        "Native xterm font zoom check failed:\n" + out
                    )
                    print("  [OK] Native Ubuntu xterm (no bridge): 12->14->16->18->16->14->12 pt, pixel-verified")

        # Live bridge test when 127.0.0.1:47831 is active (with mandatory font size restoration)
        test_live_bridge_47831(binary, tmpdir)

    print("All PTY integration tests passed!")


if __name__ == "__main__":
    main()
