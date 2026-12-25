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


def read_available(fd, timeout=0.4):
    chunks = []
    end = time.monotonic() + timeout
    while time.monotonic() < end:
        rem = max(0.01, end - time.monotonic())
        r, _, _ = select.select([fd], [], [], rem)
        if not r:
            break
        try:
            data = os.read(fd, 65536)
            if not data:
                break
            chunks.append(data)
            end = time.monotonic() + 0.08
        except OSError:
            break
    return b"".join(chunks).decode("utf-8", errors="replace")


def run_session(binary, state_file, actions):
    master, slave = pty.openpty()
    set_winsize(slave, 24, 90)
    proc = subprocess.Popen(
        [binary, "--state", state_file],
        stdin=slave,
        stdout=slave,
        stderr=slave,
        close_fds=True,
    )
    os.close(slave)
    outputs = []
    try:
        outputs.append(read_available(master, timeout=1.0))
        for seq, wait_s in actions:
            os.write(master, seq)
            outputs.append(read_available(master, timeout=wait_s))
        proc.wait(timeout=3.0)
    finally:
        if proc.poll() is None:
            proc.kill()
        os.close(master)
    return proc.returncode, outputs


def main():
    binary = sys.argv[1] if len(sys.argv) > 1 else "./build/bible_search"
    with tempfile.TemporaryDirectory() as tmpdir:
        state_file = os.path.join(tmpdir, "state.conf")

        # Session 1: first run -> navigation -> chapter prompt -> book prompt -> scroll -> quit
        rc, outs = run_session(
            binary,
            state_file,
            [
                (b"\x1b[C", 0.35),              # Right -> Gen 2
                (b"\x1b[1;2C", 0.35),           # Shift+Right -> Exodus 1
                (b"\x1b[67;6u", 0.25),          # Ctrl+Shift+C -> chapter prompt
                (b"15\r", 0.35),                # Chapter 15 -> Exodus 15
                (b"\x1b[66;6u", 0.25),          # Ctrl+Shift+B -> book prompt
                (b"43\r", 0.35),                # Book 43 -> John 1
                (b"\x1b[B\x1b[B\x1b[B\x1b[B\x1b[B", 0.35),  # Scroll down 5 lines
                (b"q", 0.35),                   # Quit and save state
            ],
        )
        assert rc == 0, f"Session 1 exited with {rc}"
        assert "Бытие — Глава 1/50" in outs[0], "Initial screen must open Genesis 1"
        assert "Бытие — Глава 2/50" in outs[1], "Right arrow must advance to Genesis 2"
        assert "Исход — Глава 1/40" in outs[2], "Shift+Right must advance to Exodus 1"
        assert "Исход — Глава 15/40" in outs[4], "Ctrl+Shift+C must jump to Exodus 15"
        assert "От Иоанна — Глава 1/21" in outs[6], "Ctrl+Shift+B must jump to John 1"

        assert os.path.isfile(state_file), "State file was not created"
        st_content = open(state_file, encoding="utf-8").read()
        assert "book=43\n" in st_content, f"Unexpected state: {st_content}"
        assert "chapter=1\n" in st_content, f"Unexpected state: {st_content}"
        assert "scroll_line=5\n" in st_content, f"Scroll position not saved: {st_content}"

        # Session 2: restore saved state -> full-text search -> jump to John 3:16 -> quit
        rc2, outs2 = run_session(
            binary,
            state_file,
            [
                (b"\x1b[70;6u", 0.25),                                # Ctrl+Shift+F
                ("возлюбил бог мир\r".encode("utf-8"), 2.0),          # Execute Russian search
                (b"\r", 0.4),                                         # Jump to top result (John 3:16)
                (b"q", 0.35),
            ],
        )
        assert rc2 == 0, f"Session 2 exited with {rc2}"
        assert "От Иоанна — Глава 1/21" in outs2[0], "Must restore saved book/chapter on restart"
        assert "От Иоанна 3:16" in outs2[2], "Search must find John 3:16"
        assert "От Иоанна — Глава 3/21" in outs2[3], "Enter on search result must jump to John 3"

        st_content2 = open(state_file, encoding="utf-8").read()
        assert "book=43\n" in st_content2 and "chapter=3\n" in st_content2

    print("All PTY integration tests passed!")


if __name__ == "__main__":
    main()
