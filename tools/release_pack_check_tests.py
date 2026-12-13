#!/usr/bin/env python3
"""Tests for release_pack_check.sh with made-up packages (shell-script "exes" that print a SCREEN line, no game data):

    python3 tools/release_pack_check_tests.py        # prints "ok" per test, exits 1 on a failure
"""
import os
import subprocess
import sys
import tarfile
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
SH = os.path.join(HERE, "release_pack_check.sh")
GAMES = {"IRBO": "b", "IRAO": "w", "IREO": "b2", "IRDO": "w2", "CPUE": "pt", "IPKE": "hg", "IPGE": "ss", "ADAE": "dp", "APAE": "pe"}
TAGS = ["b", "w", "b2", "w2", "plat", "hg", "ss", "d", "p"]


def run(*args):
    p = subprocess.run(["bash", SH, *args], capture_output=True, text=True)
    return p.returncode, p.stdout


def fails(r):
    return sorted(l.split()[1] for l in r[1].splitlines() if l.startswith("CHECK") and " FAIL" in l)


def main():
    # the version compare
    p = subprocess.run(["bash", "-c", 'RELEASE_PACK_CHECK_LIB=1 source "%s"; vle 2.39 2.39 && vle 2.5 2.39 && ! vle 2.43 2.39 && vle 3.4.9 3.4.32 && ! vle 3.4.33 3.4.32 && echo fine' % SH],
                       capture_output=True, text=True)
    assert p.stdout.strip() == "fine", p
    print("ok version compare")
    with tempfile.TemporaryDirectory() as t:
        roms = os.path.join(t, "roms")
        os.mkdir(roms)
        for g in TAGS:
            open(os.path.join(roms, "baserom_%s_us.nds" % g), "wb").write(b"x")
        for name, script, bad in (
                ("good", 'echo "SCREEN f=0 game=${BWPORT_GAME}" >&2\n', []),
                ("refusing", 'echo "bwport: this build has no game $BWPORT_GAME: Black runs" >&2\n', TAGS[1:])):
            pk = os.path.join(t, name, "ntrnative")
            os.makedirs(pk)
            # the stub names the game as the SCREEN line does (hg, ss ...) for its code
            stub = "#!/bin/bash\ncase $BWPORT_GAME in %s esac\n" % " ".join(
                "%s) g=%s;;" % (c, n) for c, n in GAMES.items())
            stub += script.replace("${BWPORT_GAME}", "$g")
            if name == "refusing":
                stub += 'echo "SCREEN f=0 game=b" >&2\n'
            open(os.path.join(pk, "bwport"), "w").write(stub)
            os.chmod(os.path.join(pk, "bwport"), 0o755)
            tgz = os.path.join(t, name + ".tar.gz")
            with tarfile.open(tgz, "w:gz") as tf:
                tf.add(pk, arcname="ntrnative")
            r = run("linux", tgz, roms, os.path.join(t, "w_" + name))
            f = fails(r)
            # a script is no ELF: the glibc checks fail in both packages, the starts only when the game is refused
            want = sorted(["linux-glibc-max"] + ["linux-start-" + g for g in bad])
            assert [x for x in f if x != "linux-glibcxx-max"] == want, (name, f, r[1])
            assert not os.path.exists(os.path.join(t, "w_" + name))
            print("ok", name, "package")
    print("all ok")


main()
