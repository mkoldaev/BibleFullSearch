#!/usr/bin/env python3
"""
macOS Terminal.app Font Bridge for BibleFullSearch over SSH.

Listens on 127.0.0.1:47831 on macOS and maintains a persistent background
reverse SSH tunnel (-R 127.0.0.1:47831:127.0.0.1:47831) to remote Linux hosts
(default: kolda), allowing `bible_search` running inside a normal `ssh kolda`
session in macOS Terminal.app to smoothly adjust real font point sizes (8..48pt)
without any wrapper commands.
"""

import argparse
import signal
import socket
import subprocess
import sys
import threading
import time

DEFAULT_PORT = 47831

TARGET_TAB_APPLESCRIPT = """
  set targetWin to missing value
  set targetTab to missing value
  if (count of windows) > 0 then
    set fw to front window
    set ft to selected tab of fw
    if (processes of ft) contains "ssh" then
      set targetWin to fw
      set targetTab to ft
    end if
    if targetTab is missing value then
      repeat with w in windows
        set selTab to selected tab of w
        if (processes of selTab) contains "ssh" then
          set targetWin to w
          set targetTab to selTab
          exit repeat
        end if
      end repeat
    end if
    if targetTab is missing value then
      repeat with w in windows
        repeat with t in tabs of w
          if (processes of t) contains "ssh" then
            set targetWin to w
            set targetTab to t
            exit repeat
          end if
        end repeat
        if targetTab is not missing value then exit repeat
      end repeat
    end if
    if targetTab is missing value then
      set targetWin to fw
      set targetTab to ft
    end if
  end if
"""


def get_terminal_font_size() -> int:
    script = (
        'tell application "Terminal"\n'
        + TARGET_TAB_APPLESCRIPT
        + "  if targetTab is not missing value then\n"
        + "    return font size of current settings of targetTab\n"
        + "  end if\n"
        + "  return 12\n"
        + "end tell"
    )
    try:
        res = subprocess.run(
            ["osascript", "-e", script],
            capture_output=True,
            text=True,
            timeout=3.0,
        )
        if res.returncode == 0:
            val = int(res.stdout.strip())
            if 8 <= val <= 48:
                return val
    except Exception:
        pass
    return 12


def set_terminal_font_size(pt: int) -> bool:
    pt = max(8, min(48, int(pt)))
    script = (
        'tell application "Terminal"\n'
        + TARGET_TAB_APPLESCRIPT
        + "  if targetTab is not missing value then\n"
        + "    set b0 to bounds of targetWin\n"
        + "    set c0 to number of columns of targetTab\n"
        + "    set r0 to number of rows of targetTab\n"
        + "    set f0 to font size of current settings of targetTab\n"
        + f"    set font size of current settings of targetTab to {pt}\n"
        + "    delay 0.06\n"
        + "    set bounds of targetWin to b0\n"
        + "    delay 0.04\n"
        + f"    if (f0 is not {pt}) and ((number of columns of targetTab) is c0) and ((number of rows of targetTab) is r0) then\n"
        + "      try\n"
        + "        if (id of targetWin) is (id of front window) then\n"
        + '          tell application "System Events" to tell process "Terminal" to keystroke "0" using command down\n'
        + "          delay 0.08\n"
        + f"          set font size of current settings of targetTab to {pt}\n"
        + "          delay 0.06\n"
        + "          set bounds of targetWin to b0\n"
        + "        end if\n"
        + "      end try\n"
        + "    end if\n"
        + '    return "ok"\n'
        + "  end if\n"
        + '  return "no_window"\n'
        + "end tell"
    )
    try:
        res = subprocess.run(
            ["osascript", "-e", script],
            capture_output=True,
            text=True,
            timeout=4.0,
        )
        return res.returncode == 0
    except Exception:
        return False


class BridgeServer:
    def __init__(self, port: int, hosts: list[str]):
        self.port = port
        self.hosts = hosts
        self.stop_event = threading.Event()
        self.tunnels: list[subprocess.Popen] = []
        self.lock = threading.Lock()

    def handle_client(self, conn: socket.socket):
        try:
            conn.settimeout(2.0)
            data = conn.recv(128).decode("utf-8", errors="ignore").strip()
            if data == "GET":
                cur = get_terminal_font_size()
                conn.sendall(f"{cur}\n".encode("utf-8"))
            elif data.startswith("SET "):
                try:
                    pt = int(data.split()[1])
                except (IndexError, ValueError):
                    conn.sendall(b"ERR\n")
                    return
                pt = max(8, min(48, pt))
                ok = set_terminal_font_size(pt)
                conn.sendall(f"{'OK' if ok else 'ERR'} {pt}\n".encode("utf-8"))
            else:
                conn.sendall(b"PONG\n")
        except Exception:
            pass
        finally:
            try:
                conn.close()
            except Exception:
                pass

    def tunnel_worker(self, host: str):
        forward_spec = f"127.0.0.1:{self.port}:127.0.0.1:{self.port}"
        while not self.stop_event.is_set():
            proc = None
            try:
                proc = subprocess.Popen(
                    [
                        "ssh",
                        "-N",
                        "-T",
                        "-o",
                        "BatchMode=yes",
                        "-o",
                        "ServerAliveInterval=20",
                        "-o",
                        "ServerAliveCountMax=3",
                        "-o",
                        "ExitOnForwardFailure=yes",
                        "-R",
                        forward_spec,
                        host,
                    ],
                    stdin=subprocess.DEVNULL,
                    stdout=subprocess.DEVNULL,
                    stderr=subprocess.DEVNULL,
                )
                with self.lock:
                    self.tunnels.append(proc)
                while not self.stop_event.is_set() and proc.poll() is None:
                    self.stop_event.wait(1.0)
            except Exception:
                pass
            finally:
                if proc is not None:
                    with self.lock:
                        if proc in self.tunnels:
                            self.tunnels.remove(proc)
                    if proc.poll() is None:
                        proc.terminate()
                        try:
                            proc.wait(timeout=2.0)
                        except Exception:
                            proc.kill()
            if not self.stop_event.is_set():
                self.stop_event.wait(3.0)

    def stop(self):
        self.stop_event.set()
        with self.lock:
            procs = list(self.tunnels)
        for p in procs:
            if p.poll() is None:
                p.terminate()

    def serve(self):
        srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        srv.bind(("127.0.0.1", self.port))
        srv.listen(16)
        srv.settimeout(1.0)

        for h in self.hosts:
            t = threading.Thread(target=self.tunnel_worker, args=(h,), daemon=True)
            t.start()

        try:
            while not self.stop_event.is_set():
                try:
                    conn, _ = srv.accept()
                except socket.timeout:
                    continue
                threading.Thread(target=self.handle_client, args=(conn,), daemon=True).start()
        finally:
            srv.close()
            self.stop()


def main():
    parser = argparse.ArgumentParser(description="macOS Terminal.app SSH font bridge")
    parser.add_argument("--port", type=int, default=DEFAULT_PORT)
    parser.add_argument("--host", action="append", default=[], help="SSH host to keep reverse tunnel to")
    args = parser.parse_args()

    hosts = args.host if args.host else ["kolda"]
    bridge = BridgeServer(args.port, hosts)

    def on_sig(_sig, _frame):
        bridge.stop()
        sys.exit(0)

    signal.signal(signal.SIGTERM, on_sig)
    signal.signal(signal.SIGINT, on_sig)
    bridge.serve()


if __name__ == "__main__":
    main()
