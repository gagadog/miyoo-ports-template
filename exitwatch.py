#!/usr/bin/env python3
"""Start+Select hard-exit fallback for Ports / Unity Android hosts.

Reads the real gamepad directly (/dev/input/eventN), so it keeps working when
the game or the Android host is stuck. This is only the emergency exit; normal
quits should still use the game's own menu.

Environment:
  PAD_NAME    gamepad name substring in /sys/class/input/*/device/name
              (default: "MIYOO Player1")
  PAD_EVENT   force a specific node, e.g. /dev/input/event5
  GAME_MATCH  kill processes whose /proc/<pid>/comm starts with this
              (default: "ua_host")
  HOLD_MS     how long Start+Select must be held (default: 700)

Usage:
  python3 exitwatch.py
"""
import glob
import os
import signal
import struct
import time

PAD_NAME = os.environ.get("PAD_NAME", "MIYOO Player1")
GAME_MATCH = os.environ.get("GAME_MATCH", "ua_host")
HOLD_MS = int(os.environ.get("HOLD_MS", "700"))

BTN_SELECT = 314
BTN_START = 315


def find_pad():
    """Return the event node of the built-in pad, by name (the number can move)."""
    forced = os.environ.get("PAD_EVENT")
    if forced:
        return forced
    for dev in sorted(glob.glob("/sys/class/input/event*")):
        try:
            with open(os.path.join(dev, "device", "name"), "r") as f:
                name = f.read().strip()
        except OSError:
            continue
        if PAD_NAME in name:
            return "/dev/input/" + os.path.basename(dev)
    return "/dev/input/event5"


def game_pids():
    pids = []
    for d in os.listdir("/proc"):
        if not d.isdigit():
            continue
        try:
            with open("/proc/%s/comm" % d, "r") as f:
                if f.read().strip().startswith(GAME_MATCH):
                    pids.append(int(d))
        except OSError:
            pass
    return pids


def kill_game():
    for pid in game_pids():
        try:
            os.kill(pid, signal.SIGKILL)
        except OSError:
            pass


def main():
    while True:
        path = find_pad()
        try:
            fd = os.open(path, os.O_RDONLY)
        except OSError:
            time.sleep(1.0)          # pad not there yet
            continue
        pressed = set()
        start = time.time()
        try:
            while True:
                data = os.read(fd, 24)
                if len(data) < 24:
                    continue
                _sec, _usec, typ, code, val = struct.unpack("<qqHHI", data)
                if typ != 1:
                    continue
                if time.time() - start < 1.5:   # ignore what the pad held at launch
                    continue
                if val:
                    pressed.add(code)
                else:
                    pressed.discard(code)
                if BTN_START in pressed and BTN_SELECT in pressed:
                    time.sleep(HOLD_MS / 1000.0)
                    kill_game()
                    pressed.clear()
        except OSError:
            time.sleep(0.5)          # pad re-enumerated
        finally:
            try:
                os.close(fd)
            except OSError:
                pass


if __name__ == "__main__":
    main()
