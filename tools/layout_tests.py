#!/usr/bin/env python3
"""Unit test of the screen layout math (libntr sim_layout.c): the rectangles of the two DS screens for several window sizes,
portrait / landscape, safe-area insets, the menu bar, the input panel, integer scale, swap, and the touch mapping.
Builds tools/layout_test.c with the host C compiler and runs it. Exit 0 = pass."""
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SIM = os.path.join(ROOT, "port/subprojects/libntr/libraries/sim")


def main():
    with tempfile.TemporaryDirectory() as d:
        exe = os.path.join(d, "layout_test")
        cc = os.environ.get("CC", "cc")
        cmd = [cc, "-O1", "-Wall", "-Wextra", "-Werror", "-I", os.path.join(SIM, "include"), "-o", exe,
               os.path.join(ROOT, "tools/layout_test.c"), os.path.join(SIM, "src/sim_layout.c"), "-lm"]
        r = subprocess.run(cmd)
        if r.returncode:
            print("layout_tests: build failed")
            return 1
        r = subprocess.run([exe])
        print("layout_tests: PASS" if r.returncode == 0 else "layout_tests: FAIL")
        return r.returncode


if __name__ == "__main__":
    sys.exit(main())
