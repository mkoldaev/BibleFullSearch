#!/usr/bin/env python3
"""
Интеграционный PTY-тест для интерактивного headless-режима BibleFullSearch.
Проверяет:
1. Автозагрузку Книги 1, Главы 1 при первом запуске и нижнюю строку статуса.
2. Навигацию стрелками (глава вперёд/назад), Shift+стрелка (книга вперёд/назад).
3. Ввод номера главы (Ctrl+Shift+C) и номера книги (Ctrl+Shift+B).
4. Сохранение позиции прокрутки/книги/главы при выходе и восстановление при перезапуске.
5. Полнотекстовый поиск (Ctrl+Shift+F) с русским запросом и переход к найденному стиху.
"""

import fcntl
import os
import pty
import select
import struct
import subprocess
import sys
import tempfile
import termios
import time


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


def run_session(binary, state_file, initial_expect, steps, extra_env=None):
    master, slave = pty.openpty()
    set_winsize(slave, 24, 90)
    env = os.environ.copy()
    env["BIBLE_SEARCH_NO_NATIVE_FONT"] = "1"
    if extra_env:
        env.update(extra_env)
    proc = subprocess.Popen(
        [binary, "--state", state_file],
        stdin=slave,
        stdout=slave,
        stderr=slave,
        env=env,
        close_fds=True,
    )
    os.close(slave)
    try:
        out0 = read_until(master, expected=initial_expect, timeout=3.0)
        assert initial_expect in out0, f"Expected {initial_expect!r} on startup"
        for seq, expect, timeout in steps:
            os.write(master, seq)
            out = read_until(master, expected=expect, timeout=timeout)
            if expect is not None:
                assert expect in out, f"Expected {expect!r} after sending {seq!r}"
        proc.wait(timeout=3.0)
    finally:
        if proc.poll() is None:
            proc.kill()
        os.close(master)
    return proc.returncode


def main():
    binary = sys.argv[1] if len(sys.argv) > 1 else "./build/bible_search"
    with tempfile.TemporaryDirectory() as tmpdir:
        state_file = os.path.join(tmpdir, "state.conf")

        # Session 1: first run -> navigation -> chapter prompt -> book prompt -> scroll -> quit
        rc = run_session(
            binary,
            state_file,
            "Бытие — Глава 1/50",
            [
                (b"\x1b[C", "Бытие — Глава 2/50", 2.0),         # Right -> Gen 2
                (b"\x1b[1;2C", "Исход — Глава 1/40", 2.0),      # Shift+Right -> Exodus 1
                (b"\x1b[67;6u", "Номер главы", 2.0),            # Ctrl+Shift+C
                (b"15\r", "Исход — Глава 15/40", 2.0),          # Chapter 15 -> Exodus 15
                (b"\x1b[66;6u", "Номер книги", 2.0),            # Ctrl+Shift+B
                (b"43\r", "От Иоанна — Глава 1/21", 2.0),       # Book 43 -> John 1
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
        assert "top_verse=4\n" in st_content, f"Top verse not preserved across 2x relayout: {st_content}"
        assert "zoom_level=1\n" in st_content, f"Zoom level not saved: {st_content}"

        # Session 2: restore saved state (including 2x DECDHL zoom) -> full-text search -> jump to John 3:16 -> quit
        rc2 = run_session(
            binary,
            state_file,
            "[2x]",
            [
                (b"\x1b[70;6u", "Полнотекстовый поиск", 2.0),                  # Ctrl+Shift+F
                ("возлюбил бог мир\r".encode("utf-8"), "От Иоанна 3:16", 5.0), # Search & await index
                (b"\r", "От Иоанна — Глава 3/21", 2.0),                        # Jump to John 3:16
                (b"q", None, 1.0),
            ],
        )
        assert rc2 == 0, f"Session 2 exited with {rc2}"

        st_content2 = open(state_file, encoding="utf-8").read()
        assert "book=43\n" in st_content2 and "chapter=3\n" in st_content2

        # Session 3: OSC 66 gradual fractional scaling (1.25x -> 1.5x -> 1.75x -> 2x) + persistence
        osc_state = os.path.join(tmpdir, "osc_state.conf")
        osc_env = {"BIBLE_SEARCH_NO_NATIVE_FONT": "", "BIBLE_SEARCH_FORCE_OSC66": "1"}
        rc3 = run_session(
            binary,
            osc_state,
            "Бытие — Глава 1/50",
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
        rc4 = run_session(
            binary,
            osc_state,
            "[1.75x]",
            [(b"q", None, 1.0)],
            extra_env=osc_env,
        )
        assert rc4 == 0, f"Session 4 exited with {rc4}"

    print("All PTY integration tests passed!")


if __name__ == "__main__":
    main()
