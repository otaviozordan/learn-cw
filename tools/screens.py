#!/usr/bin/env python3
"""Makes the screenshots of docs/screens with the firmware's emulator.

The firmware's app_screenshot.py runs the built app (App/apps/learncw) on the
built firmware, with the radio's own fonts and drawing code. This script adds
the PTT, which the app reads straight from its GPIO pin, and plays one key
scenario a screenshot.

  python3 -m venv venv && venv/bin/pip install unicorn pyelftools
  venv/bin/python tools/screens.py <firmware>/App/apps

Build the app and the firmware first (see the README).
"""
import importlib.util
import os
import struct
import sys

from unicorn import UC_HOOK_MEM_READ

APP = "learncw"
GPIOB_IDR = 0x50000410          # the PTT is PB10, low when pressed
PTT = 16                        # app_screenshot's code of the PTT key

# name: (time of the shot in ms, key presses TIME:KEY[:DURATION])
SHOTS = {
    "home":           (500,  ""),
    "home-screens":   (900,  "400:DOWN"),
    "table":          (900,  "400:3"),
    "table-prosigns": (1600, "400:3,700:UP,1000:UP,1300:UP"),
    "tree":           (1100, "400:3,700:3"),
    "tree-keying":    (1900, "400:3,700:3,1200:PTT:100,1450:PTT:700"),
    "tree-path":      (3000, "400:3,700:3,1200:PTT:100,1420:PTT:350,1890:PTT:100"),
    "train":          (2500, "400:3,700:3,1000:3,1400:PTT:100,1650:PTT:350"),
    "quiz":           (900,  "400:1"),
    "quiz-correct":   (2150, "400:1,1208:PTT:330"),   # the first sign asked is T
    "quiz-wrong":     (3200, "400:1,1208:PTT:100"),   # E keyed for T
    "quiz-answer":    (1300, "400:1,900:0"),
    "quiz-new":       (4500, "400:1,1000:8,3000:8"),  # level 3: M is new
    "help":           (1300, "400:1,900:STAR"),
}


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    apps = os.path.abspath(sys.argv[1])
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "docs", "screens")
    os.makedirs(out, exist_ok=True)

    spec = importlib.util.spec_from_file_location("app_screenshot", os.path.join(apps, "app_screenshot.py"))
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)

    init = m.Emu.__init__

    def with_ptt(self, *a, **k):
        init(self, *a, **k)

        def gpio(u, access, addr, size, value, data):
            down = any(key == PTT and t <= self.T < t + d for t, key, d in self.keys)
            u.mem_write(GPIOB_IDR, struct.pack("<I", 0 if down else 1 << 10))

        self.u.hook_add(UC_HOOK_MEM_READ, gpio, begin=GPIOB_IDR, end=GPIOB_IDR + 3)

    m.Emu.__init__ = with_ptt

    os.chdir(apps)
    for name, (at, keys) in SHOTS.items():
        sys.argv = ["app_screenshot.py", APP, "--out", out, "--at", str(at)]
        if keys:
            sys.argv += ["--keys", keys]
        m.main()
        os.replace(os.path.join(out, "%s-%dms.png" % (APP, at)), os.path.join(out, name + ".png"))
        print(name)


if __name__ == "__main__":
    main()
