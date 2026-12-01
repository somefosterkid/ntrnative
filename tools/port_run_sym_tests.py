#!/usr/bin/env python3
"""Tests of port_run.Exe's cached vblank symbol address (nm of the 300 MB exe is 0.2 CPU-s a leg run): the cache file beside the exe is
used while the exe's mtime and size are the same, and nm runs again after the exe changes. Run: python3 tools/port_run_sym_tests.py"""
import os
import sys
import tempfile
import types

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import port_run

calls = []


def fake_sh(cmd, **kw):
    calls.append(cmd)
    return types.SimpleNamespace(stdout='0000000000000010 t other\n0000000000001234 B bwport_vblank_count\n', returncode=0)


def main():
    port_run.sh = fake_sh
    with tempfile.TemporaryDirectory() as d:
        port_run.EXE = os.path.join(d, 'bwport')
        open(port_run.EXE, 'w').write('exe v1')
        a = port_run.Exe(1)
        assert a.sym == 0x1234 and len(calls) == 1, (a.sym, calls)
        b = port_run.Exe(1)
        assert b.sym == 0x1234 and len(calls) == 1, 'second Exe must read the cache, not run nm'
        open(port_run.EXE, 'w').write('exe v2, longer')   # a rebuilt exe: another size (and mtime)
        c = port_run.Exe(1)
        assert c.sym == 0x1234 and len(calls) == 2, 'a changed exe must run nm again'
        open(port_run.EXE + '.vblank-sym', 'w').write('garbage')   # a damaged cache is no error
        calls.clear()
        e = port_run.Exe(1)
        assert e.sym == 0x1234 and len(calls) == 1
    print('port_run_sym_tests: ok')


if __name__ == '__main__':
    main()
