#!/usr/bin/env python3
"""Tests for tools/hgss_repin.py's patch split, handover tags and landings (hg39), ninja deps, affected set and boot-run comparison, and tools/pokegen4.py's
snapshot / keep_mtimes (scratch trees; no git, no clang, no exe):

    python3 tools/hgss_repin_tests.py        # prints "ok" per test, exits 1 on a failure
"""
import os, subprocess, sys, tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import hgss_repin as R  # noqa: E402
import pokegen4 as G4  # noqa: E402

PATCH = """From: x
Subject: widen

diff --git a/src/a.c b/src/a.c
--- a/src/a.c
+++ b/src/a.c
@@ -1 +1 @@
-u32 p;
+uintptr_t p;
diff --git a/include/b.h b/include/b.h
--- a/include/b.h
+++ b/include/b.h
@@ -1 +1 @@
-int f();
+void *f();
"""

DEPS = """port/hg_src_a.c.o: #deps 3, deps mtime 1 (VALID)
    ../../pokeheartgold/src/a.c
    ../../pokeheartgold/include/b.h
    ../../../port/include/port.h

port/hg_src_c.c.o: #deps 2, deps mtime 1 (VALID)
    ../../pokeheartgold/src/c.c
    ../../pokeheartgold/gen/files/msg.h

port/own.c.o: #deps 1, deps mtime 1 (VALID)
    ../../../port/own.c
"""


def test_split_patch():
    head, files = R.split_patch(PATCH)
    assert head == 'From: x\nSubject: widen\n\n', head
    assert list(files) == ['src/a.c', 'include/b.h']
    assert files['include/b.h'].startswith('diff --git a/include/b.h') and files['include/b.h'].endswith('void *f();\n')
    assert head + ''.join(files.values()) == PATCH


def test_split_patch_bare_pieces():
    # hand-appended pieces (zhostfix's crash fixes): a prose line, then '--- a/' with no 'diff --git' (hg36)
    extra = 'B6 (prose: why)\n--- a/src/c.c\n+++ b/src/c.c\n@@ -2 +2 @@\n-int x;\n+long x;\n'
    head, files = R.split_patch(PATCH + extra)
    assert list(files) == ['src/a.c', 'include/b.h', 'src/c.c'], list(files)
    assert files['include/b.h'].endswith('void *f();\n') and files['src/c.c'] == extra
    assert head + ''.join(files.values()) == PATCH + extra


def test_failed_files():
    out = ('error: patch failed: src/a.c:12\nerror: src/a.c: patch does not apply\n'
           'error: include/new.h: already exists in working directory\n')
    assert set(R.FAILED_FILE.findall(out)) == {'src/a.c', 'include/new.h'}


def test_drop_retired():
    t, gone = R.drop_retired(PATCH, {'src/a.c'})
    assert gone == ['src/a.c'] and 'src/a.c' not in t and 'include/b.h' in t and t.startswith('From: x'), (gone, t)
    assert R.drop_retired(PATCH, {'src/zz.c'}) == (PATCH, [])
    assert R.drop_retired('prose only\n', {'a'}) == ('prose only\n', [])


def test_retired_step_covers_zhostfix():
    """tl2: the retired step drops the blocks of retired files from zhostfix too (all pieces of one path), keeps the rest."""
    import subprocess as sp
    z = PATCH + 'prose\n--- a/src/a.c\n+++ b/src/a.c\n@@ -5 +5 @@\n-x\n+y\n'
    with tempfile.TemporaryDirectory() as d:
        pp = lambda n: os.path.join(d, 'pokeheartgold-%s.patch' % n)  # noqa: E731
        open(pp(R.HAND), 'w').write(z)
        saved = (R.patch_path, sp.call, R.REGEN)
        R.patch_path = lambda n: pp(n)
        sp.call = lambda cmd, **k: 1 if cmd[-1] == 'new:src/a.c' else 0
        R.REGEN = set()
        try:
            fake = type('F', (), {'old': 'old', 'new': 'new', 'hdrop': {}, 'say': lambda s, m: None})()
            msg = R.Repin.retired(fake)
        finally:
            R.patch_path, sp.call, R.REGEN = saved
        t = open(pp(R.HAND)).read()
        assert 'src/a.c' not in t and 'include/b.h' in t, t
        assert 'zhostfix:src/a.c' in msg and msg.startswith("1 blocks dropped"), msg


def test_reach_why():
    deps = {'a.c': ['x.h', 'y.h'], 'b.c': ['x.h']}
    s = R.reach_why({'x.h', 'y.h'}, deps, ['a.c', 'b.c', 'c.c'])
    assert 'no deps for 1' in s and 'x.h 2' in s and 'y.h 1' in s, s
    assert 'no ninja deps' in R.reach_why({'x.h'}, {}, ['a.c'])


def test_parse_deps_prefix_first():
    # the forced prefix header is the first path of every entry: the source is the one the caller lists
    txt = ('port/hg_src_a.c.o: #deps 4, deps mtime 1 (VALID)\n    ../../../port/pch/gen4_prefix.h\n'
           '    ../../pokeheartgold/src/a.c\n    ../../pokeheartgold/include/b.h\n    ../../../port/include/port.h\n')
    d = R.parse_deps(txt, '/r/build/port/linux-hgss', '/r/build/pokeheartgold', {'src/a.c', 'src/c.c'})
    assert d == {'src/a.c': ['include/b.h']}, d
    assert R.affected({'include/b.h'}, d, ['src/a.c', 'src/c.c']) == ['src/a.c', 'src/c.c']   # c.c: no deps known
    assert R.affected({'include/z.h'}, d, ['src/a.c']) == []


def test_parse_deps_affected():
    d = R.parse_deps(DEPS, '/r/build/port/linux-hgss', '/r/build/pokeheartgold')
    assert d == {'src/a.c': ['include/b.h'], 'src/c.c': ['gen/files/msg.h']}, d
    srcs = ['src/a.c', 'src/c.c', 'src/new.c']
    assert R.affected({'include/b.h'}, d, srcs) == ['src/a.c', 'src/new.c']   # new.c: no deps known
    assert R.affected({'gen/files/msg.h', 'src/a.c'}, d, srcs) == srcs
    assert R.affected(set(), d, srcs[:2]) == []


def test_compare():
    crash = 'crash SIGSEGV in f (x.c:25) <- g (y.c:12), frame 16396'
    tr = ['1 1 0 aa 0', '2 2 1 bb 0', '3 3 0 cc 0']
    worse, why = R.compare(crash, crash, tr, tr)
    assert not worse and why.startswith('same end') and 'traces the same' in why, why
    worse, why = R.compare(crash, 'crash SIGSEGV in h (z.c:1), frame 9000', tr, tr[:1] + ['2 2 1 XX 0'])
    assert worse and 'before 16396' in why and 'V-blank 2' in why, why
    worse, why = R.compare(crash, 'reached-frame 20000 in 300 s (66.7 fps)', tr, tr)
    assert not worse and 'NEW end' in why, why
    assert R.end_frame('reached-frame 120 in 3 s (40.0 fps)') == 120 and R.end_frame('no output') == 0


def test_compare_by_frames():
    """The boot runs end on a game frame (port_run --frames): the same end frame is the same result on a slow host or a
    fast one, the traces are compared to that frame, and the watchdog is no result"""
    ok = 'exit-frame 60000 in 190 s (330 fps)'
    tr = ['%d %d 0 aa 0' % (i, i) for i in range(1, 8)]
    assert R.end_frame(ok) == 60000 and R.end_frame('exit-frame 60000 in 600 s (100 fps)') == 60000
    worse, why = R.compare(ok, 'exit-frame 60000 in 640 s (94 fps)', tr, tr)   # a loaded host: slower, not worse
    assert not worse and why.startswith('same end') and 'traces the same to frame 60000' in why, why
    worse, why = R.compare(ok, 'crash SIGSEGV in h (z.c:1), frame 9000', tr, tr)
    assert worse and 'before 60000' in why, why
    # the baseline went on past the new run's last trace line: only the lines up to the shorter end are compared
    worse, why = R.compare('exit-frame 5 in 1 s (5 fps)', 'exit-frame 9 in 1 s (9 fps)', tr[:6], tr[:5] + ['6 6 0 XX 0'])
    assert not worse and 'traces the same to frame 5' in why, why
    assert R.slow('watchdog: frame 900 of 60000 in 903 s (1 fps)') and not R.slow(ok) and not R.slow('hang in f, frame 9')


def test_upto():
    tr = ['1 a', '2 b', '3 c', '4 d']
    assert R.upto(tr, 3) == tr[:3] and R.upto(tr, 0) == [] and R.upto(tr, 9) == tr and R.upto(['x y', '1 a'], 1) == ['x y', '1 a']


def test_snapshot_keep_mtimes():
    with tempfile.TemporaryDirectory() as t:
        for f, s in {'src/a.c': 'a', 'src/b.c': 'b', 'gen/m.h': 'm', 'files/x.bin': 'x', '.git/c.h': 'g'}.items():
            os.makedirs(os.path.dirname(os.path.join(t, f)), exist_ok=True)
            open(os.path.join(t, f), 'w').write(s)
            os.utime(os.path.join(t, f), ns=(10**18, 10**18))
        snap = G4.snapshot(t)
        assert sorted(snap) == ['gen/m.h', 'src/a.c', 'src/b.c'], sorted(snap)
        for f, s in {'src/a.c': 'a', 'src/b.c': 'B', 'gen/m.h': 'm'}.items():   # rewritten; b.c changed
            open(os.path.join(t, f), 'w').write(s)
        os.remove(os.path.join(t, 'gen/m.h'))
        assert G4.keep_mtimes(t, snap) == 1
        assert os.stat(os.path.join(t, 'src/a.c')).st_mtime_ns == 10**18
        assert os.stat(os.path.join(t, 'src/b.c')).st_mtime_ns != 10**18


def test_keep_mtimes_touches_a_reverted_file_older_than_its_object():
    # a patch changed src/a.c last time (object compiled after the snapshot's mtime); now no patch does and the vendored copy
    # brings the original back with its own old mtime: that must not stay older than the object
    with tempfile.TemporaryDirectory() as t:
        p = os.path.join(t, 'src/a.c')
        os.makedirs(os.path.dirname(p))
        open(p, 'w').write('patched')
        os.utime(p, ns=(10**18, 10**18))
        snap = G4.snapshot(t)
        open(p, 'w').write('original')
        os.utime(p, ns=(5 * 10**17, 5 * 10**17))
        assert G4.keep_mtimes(t, snap) == 0
        assert os.stat(p).st_mtime_ns > 10**18


TAGGED = """Prose head of a hand patch (no tag of its own).

Handover-ID: hg36-0001
diff --git a/src/a.c b/src/a.c
--- a/src/a.c
+++ b/src/a.c
@@ -1 +1 @@
-u32 p;
+uintptr_t p;
Handover-ID: hg37-0001-ov01_021F6614, hg37-item3-ov01_021F0614
diff --git a/src/b.c b/src/b.c
--- a/src/b.c
+++ b/src/b.c
@@ -1 +1 @@
-int f();
+void *f();
B6 (prose: a hand-appended piece)
Handover-ID: none (port-only)
--- a/src/c.c
+++ b/src/c.c
@@ -2 +2 @@
-int x;
+long x;
Handover-ID: hg38-0001
diff --git a/src/d.c b/src/d.c
--- a/src/d.c
+++ b/src/d.c
@@ -1 +1 @@
-int y;
+long y;
"""


def test_handover_tags():
    head, files = R.split_patch(TAGGED)
    assert head == 'Prose head of a hand patch (no tag of its own).\n\n', repr(head)
    assert list(files) == ['src/a.c', 'src/b.c', 'src/c.c', 'src/d.c'], list(files)
    assert head + ''.join(files.values()) == TAGGED
    assert R.block_ids(files['src/a.c']) == ['hg36-0001']
    assert R.block_ids(files['src/b.c']) == ['hg37-0001-ov01_021F6614', 'hg37-item3-ov01_021F0614']
    assert R.block_ids(files['src/c.c']) == [] and R.block_ids(head) is None
    assert files['src/a.c'].endswith('+uintptr_t p;\n')       # the next block's tag went with the next block
    # a patch that is one handover says it in its head
    one = 'widepointers3: why\nHandover-ID: phs1-0002\n\n' + PATCH.split('\n\n', 1)[1]
    assert R.drop_landed(one, {'phs1-0002': 'full'}) == (None, {'src/a.c': 'full', 'include/b.h': 'full'})
    assert R.drop_landed(one, {'phs1-0001': 'full'}) == (one, {})


def test_handover_landed():
    log = ('hk488: heap.c HEAP_HOST_SIZE\n\nHandover: phs1-0002\nHandover: phs1-0001\n\n'
           'hk497: ov07 typed\n\nHandover: hg38-0001 partial\nHandover: hg38-0002\n\nhandover: hg36-0003 partial\n'
           'later\n\nHandover: hg36-0003\nnot a trailer: Handover: hg99-0001\n')
    tr = R.parse_trailers(log)
    assert tr == {'phs1-0002': 'full', 'phs1-0001': 'full', 'hg38-0001': 'partial', 'hg38-0002': 'full',
                  'hg36-0003': 'full'}, tr
    rows = R.parse_tsv('# id\tstatus\tcoverage\tlanding\nhg36-0005\tlanded\tfull\t66eb6c32f\tx\n'
                       'hg37-0001-ov01_021F6614-set-MapModelLoadTask.cancel-by-its-fie.patch\tpending\tfull\t-\tx\r\n')
    assert rows == [('hg36-0005', 'landed', 'full', '66eb6c32f'),
                    ('hg37-0001-ov01_021F6614-set-MapModelLoadTask.cancel-by-its-fie', 'pending', 'full', '-')], rows
    landed = {'hg36-0001': 'full', 'hg37-0001-ov01_021F6614-set-MapModelLoadTask.cancel-by-its-fie': 'full',
              'hg38-0001': 'partial'}
    assert R.landing(['hg36-0001'], landed) == 'full' and R.landing(['hg36-0002'], landed) is None
    assert R.landing(['hg37-0001-ov01_021F6614'], landed) == 'full'          # the backfill's long name
    assert R.landing(['hg37-0001-ov01'], {'hg37-0001-ov01_021F6614': 'full'}) is None    # no prefix inside a word
    assert R.landing(['hg37-0001-ov01_021F6614', 'hg37-item3-ov01_021F0614'], landed) == 'partial'   # one of two
    assert R.landing(['hg38-0001'], landed) == 'partial' and R.landing([], landed) is None
    assert R.landing(None, landed) is None
    text, got = R.drop_landed(TAGGED, landed)
    assert got == {'src/a.c': 'full', 'src/b.c': 'partial', 'src/d.c': 'partial'}, got
    head, files = R.split_patch(text)
    assert list(files) == ['src/b.c', 'src/c.c', 'src/d.c'] and head.startswith('Prose head'), list(files)
    text, got = R.drop_landed(TAGGED, {'hg36-0001': 'full', 'hg38-0001': 'full', 'hg37-0001-ov01_021F6614': 'full',
                                      'hg37-item3-ov01_021F0614': 'full'})
    assert list(R.split_patch(text)[1]) == ['src/c.c'], text       # the port-only block stays


# a toy zhostfix: 2 files x 2 IDs; src/b.c's two pieces are two handovers of one path (rpz1: ov12_0225B960's file held
# hg37's block and hgr4-0001's hunk)
ZTREE = {'src/a.c': ''.join('a%d\n' % i for i in range(1, 21)), 'src/b.c': ''.join('b%d\n' % i for i in range(1, 21))}
ZHOST = """zhostfix: host fixes

Handover-ID: hg37-0001
diff --git a/src/a.c b/src/a.c
--- a/src/a.c
+++ b/src/a.c
@@ -2,3 +2,3 @@
 a2
-a3
+A3
 a4
@@ -15,3 +15,3 @@
 a15
-a16
+A16
 a17
Handover-ID: hg37-0002
diff --git a/src/b.c b/src/b.c
--- a/src/b.c
+++ b/src/b.c
@@ -2,3 +2,3 @@
 b2
-b3
+B3
 b4
hgr4: the send-out's hunk, appended
Handover-ID: hgr4-0001
--- a/src/b.c
+++ b/src/b.c
@@ -15,3 +15,3 @@
 b15
-b16
+B16
 b17
"""


def test_zdrop_text():
    head, blocks = R.split_blocks(ZHOST)
    assert [p for p, _ in blocks] == ['src/a.c', 'src/b.c', 'src/b.c'] and head + ''.join(b for _, b in blocks) == ZHOST
    assert R.block_ids(blocks[2][1]) == ['hgr4-0001'] and R.block_ids(blocks[1][1]) == ['hg37-0002']
    text, gone, unused = R.zdrop(ZHOST, ['src/b.c:2', 'src/x.c:1'])
    assert gone == ['src/b.c @@-2 (hg37-0002)'] and unused == ['src/x.c:1'], (gone, unused)
    assert 'B16' in text and 'B3' not in text and 'A3' in text and 'Handover-ID: hgr4-0001' in text
    text, gone, _ = R.zdrop(ZHOST, ['hg37-0002'])          # an ID: its block only, not the path's other piece
    assert gone == ['src/b.c block (hg37-0002)'] and 'B16' in text and 'B3' not in text, gone
    text, gone, _ = R.zdrop(ZHOST, ['src/a.c:15'])          # one hunk of a two-hunk block
    assert 'A3' in text and 'A16' not in text and gone == ['src/a.c @@-15 (hg37-0001)'], gone
    text, gone, _ = R.zdrop(ZHOST, ['src/b.c'])             # a path: all of its blocks (by hand only)
    assert len(gone) == 2 and 'src/b.c' not in text
    # a landed ID drops its piece, not the other piece of the same path
    text, got = R.drop_landed(ZHOST, {'hg37-0002': 'full'})
    assert 'B16' in text and 'B3' not in text and got == {'src/b.c': 'full'}, got


PARA = """Head of a hand patch: what it is.

A1 (why a.c): the paragraph of the first block.
Handover-ID: none yet (decomp bug: a)
diff --git a/src/a.c b/src/a.c
--- a/src/a.c
+++ b/src/a.c
@@ -1 +1 @@
-u32 p;
+uintptr_t p;
B1 (why b.c): two lines
of prose.
Handover-ID: hg36-0001
diff --git a/src/b.c b/src/b.c
--- a/src/b.c
+++ b/src/b.c
@@ -1 +1 @@
-int f();
+void *f();
"""


def test_paragraph_goes_with_block():
    # r2fx (rev2): a block's paragraph is its own, not the tail of the block above: dropping the block drops it
    head, ((_, a), (_, b)) = R.split_blocks(PARA)
    assert head == 'Head of a hand patch: what it is.\n\n', repr(head)
    assert a.startswith('A1 (why a.c)') and b.startswith('B1 (why b.c)') and a.endswith('+uintptr_t p;\n'), (a, b)
    assert head + a + b == PARA and R.block_ids(a) == [] and R.block_ids(b) == ['hg36-0001']
    text, gone, _ = R.zdrop(PARA, ['src/b.c'])
    assert gone == ['src/b.c block (hg36-0001)'] and text == head + a, text
    text, got = R.drop_landed(PARA, {'hg36-0001': 'full'})
    assert text == head + a and got == {'src/b.c': 'full'}, text
    text, gone, _ = R.zdrop(PARA, ['src/a.c:1'])            # the block's only hunk: its paragraph goes, the head stays
    assert text == head + b, text
    # a head written straight into its first block keeps its prose (only the tag moves, as before)
    head, ((_, a), _) = R.split_blocks(PARA.replace('what it is.\n\n', 'what it is.\n'))
    assert head.endswith('first block.\n') and a.startswith('Handover-ID: none yet'), head


def test_zdrop_failing_hunk():
    # upstream changed b3: only that hunk FAILS; the watcher's retry (--zdrop of the ZDROP specs) keeps the other three
    with tempfile.TemporaryDirectory() as t:
        w, out = os.path.join(t, 'w'), os.path.join(t, 'out')
        os.makedirs(os.path.join(w, 'src')), os.makedirs(out)
        for f, s in ZTREE.items():
            Path(w, f).write_text(s.replace('b3\n', 'b3 upstream\n'))
        old_w, old_out, R.W, R.OUT = R.W, R.OUT, w, out
        try:
            r = R.Repin.__new__(R.Repin)
            _, files = R.split_patch(ZHOST)
            hs = r.hunks(files['src/b.c'])
            assert [(s, ids, v) for s, ids, _, v in hs] == [('src/b.c:2', ['hg37-0002'], 'FAILS'),
                                                            ('src/b.c:15', ['hgr4-0001'], 'applies')], hs
            assert r.file_report('src/b.c', files['src/b.c']) == ['src/b.c: @@2 FAILS, @@15 applies']
            assert all(v == 'applies' for *_, v in r.hunks(files['src/a.c']))
            specs = [s for f in files for s, _, _, v in r.hunks(files[f]) if v != 'applies']
            text, gone, _ = R.zdrop(ZHOST, specs)
            assert gone == ['src/b.c @@-2 (hg37-0002)'], gone
            Path(out, 'z.patch').write_text(text)
            rc = r.sh(['git', 'apply', '--check', os.path.join(out, 'z.patch')], check=False, cwd=w).returncode
            assert rc == 0 and 'B16' in text and 'A3' in text and 'A16' in text
        finally:
            R.W, R.OUT = old_w, old_out


def test_protos_stale_widening():
    """hgsw5: a carried wideprotos hunk (header uintptr_t) whose definition upstream made an int is put back; a
    .c-local declaration and a real pointer conflict are left alone."""
    import pokehg_protos as PP
    with tempfile.TemporaryDirectory() as d:
        for rel, text in {
            'include/a.h': 'uintptr_t f_a(int x);\nvoid *g_a(int x);\nint h_a(int x);\n',
            'src/a.c': 'int f_a(int x) {\n    return x;\n}\nint g_a(int x) {\n    return x;\n}\n'
                       'int h_a(int x) {\n    return x;\n}\n',
            'src/b.c': 'extern uintptr_t f_a(int x);\n',
        }.items():
            p = Path(d, rel)
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(text)
        occ, nd = PP.scan(d)
        st = PP.stale(d, occ, nd)
        assert [(f, new.strip()) for f, _, new in st] == [('include/a.h', 'int')], st
        assert PP.unwiden(d, occ, nd) == 1
        assert Path(d, 'include/a.h').read_text().splitlines()[0] == 'int f_a(int x);'
        assert 'uintptr_t' in Path(d, 'src/b.c').read_text()


def test_protos_follow_dropped():
    """rp48/rp49: a file whose wideprotos hunk the re-pin dropped has its local prototype (int slot) widened again
    where the rest of the tree carries uintptr_t and no pointer is left (the conflict scan sees nothing); files not
    dropped, and a slot with a plain int everywhere, are left alone."""
    import pokehg_protos as PP
    with tempfile.TemporaryDirectory() as d:
        for rel, text in {
            'include/a.h': 'void f_a(Sprite *s, uintptr_t draw);\nvoid g_a(int x);\n',
            'src/a.c': 'void f_a(Sprite *s, uintptr_t draw) {\n}\nvoid g_a(int x) {\n}\n',
            'src/b.c': 'void f_a(Sprite *sprite, BOOL draw);\nvoid g_a(int x);\n',
            'src/c.c': 'void f_a(Sprite *sprite, BOOL draw);\n',
        }.items():
            p = Path(d, rel)
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(text)
        occ, nd = PP.scan(d)
        assert PP.conflicts(occ, nd) == []
        assert PP.follow(d, occ, nd, ['src/b.c']) == 1
        assert Path(d, 'src/b.c').read_text().splitlines() == [
            'void f_a(Sprite *sprite, uintptr_t draw);', 'void g_a(int x);']
        assert 'BOOL' in Path(d, 'src/c.c').read_text()


def test_protos_pc_view_skips_ds_only():
    """rpt3: a declaration in a DS-only branch (#ifndef SDK_PORT, !defined(SDK_PORT), the #else of #ifdef SDK_PORT, nested)
    is not scanned (the PC build never sees it): no conflict from it; branches that do not depend on SDK_PORT stay."""
    import pokehg_protos as PP
    h = ('#ifdef SDK_PORT\nvoid f_a(Sprite *s);\n#else\nvoid f_a(int s);\n#endif\n'
         '#ifndef SDK_PORT\nvoid g_a(int s);\n#endif\n'
         '#if !defined(SDK_PORT) && defined(X)\nvoid h_a(int s);\n#elif defined(SDK_PORT)\nvoid h_a(Sprite *s);\n#endif\n'
         '#ifdef SDK_PORT\n#ifndef SDK_PORT\nvoid n_a(int s);\n#endif\nvoid n_a(Sprite *s);\n#endif\n'
         '#ifdef OTHER\nvoid k_a(int s);\n#else\nvoid k_a(Sprite *s);\n#endif\n'
         '#if defined(SDK_PORT) || defined(X)\nvoid m_a(Sprite *s);\n#else\nvoid m_a(int s);\n#endif\n'
         '#if FOO > 1 \\n  && 2\nvoid u_a(int s);\n#endif\n')
    v = PP.pc_view(h)
    assert len(v) == len(h) and v.count('\n') == h.count('\n')
    kept = [ln.strip() for ln in v.split('\n') if ln.strip() and not ln.startswith('#')]
    assert kept == ['void f_a(Sprite *s);', 'void h_a(Sprite *s);', 'void n_a(Sprite *s);', 'void k_a(int s);',
                    'void k_a(Sprite *s);', 'void m_a(Sprite *s);', 'void u_a(int s);'], kept
    with tempfile.TemporaryDirectory() as d:
        for rel, text in {'include/a.h': h, 'src/a.c': 'void f_a(Sprite *s) {\n}\nvoid g_a(Sprite *s) {\n}\n'}.items():
            p = Path(d, rel)
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(text)
        occ, nd = PP.scan(d)
        assert [r for r in PP.conflicts(occ, nd) if r[0] in ('f_a', 'g_a')] == [], PP.conflicts(occ, nd)


def test_rebase_rederives_wideprotos():
    """rpt2: the old wideprotos patch is not applied by rebase() (protos --write makes it again from the clean pin: a
    carried widening hides its own evidence and the ones upstream made right never went away); its files are listed
    for the chains pass, the other generated patches are still applied."""
    with tempfile.TemporaryDirectory() as t:
        pp = lambda n: os.path.join(t, 'pokeheartgold-%s.patch' % n)  # noqa: E731
        for n in ('widepointers', 'widepointers2'):
            Path(pp(n)).write_text('From: x\n\n' + HDR3.replace('h.h', n + '.h'))
        Path(pp('wideprotos')).write_text('From: x\n\n' + HDR3)
        w, out = os.path.join(t, 'w'), os.path.join(t, 'out')
        os.makedirs(w), os.makedirs(out)
        applied = []

        class Fake(R.Repin):
            def __init__(self):
                pass

            def say(self, m):
                pass

            def git(self, where, *a, check=True):
                return {'show': 'From: x\n\n' + HDR3, 'write-tree': 'T\n'}.get(a[0], '')

            def sh(self, cmd, log=None, check=True, env=None, cwd=None):
                applied.append(os.path.basename(cmd[-1]))
                return type('P', (), {'returncode': 0, 'stdout': ''})()

        saved = (R.W, R.OUT, R.DECOMP, R.patch_path, subprocess.call)
        R.W, R.OUT, R.DECOMP, R.patch_path = w, out, t, pp
        subprocess.call = lambda *a, **k: 0
        try:
            r = Fake()
            r.new = 'abc'
            r.rebase()
        finally:
            R.W, R.OUT, R.DECOMP, R.patch_path, subprocess.call = saved
        assert sorted(set(applied)) == ['widepointers.head.patch', 'widepointers2.head.patch'], applied
        assert r.trees['wideprotos'][0] == r.trees['wideprotos'][1]
        assert Path(out, 'rederived.txt').read_text().split() == ['include/h.h']
        assert r.rederived == ['include/h.h']


def test_protos_clean_tree_no_ratchet():
    """rpt2: on a clean decomp tree the generator widens only a slot with a real pointer in it (def pointer, a declaration
    int); a slot every occurrence agrees is a BOOL / u32 is left, whatever an old pin's patch said about it."""
    import pokehg_protos as PP
    with tempfile.TemporaryDirectory() as d:
        for rel, text in {
            'include/a.h': 'void f_a(Sprite *s, BOOL draw);\nvoid g_a(void *p, int x);\nBOOL h_a(void);\n',
            'src/a.c': 'void f_a(Sprite *s, BOOL draw) {\n}\nvoid g_a(void *p, int x) {\n}\nBOOL h_a(void) {\n}\n',
            'src/b.c': 'void f_a(Sprite *s, BOOL draw);\nvoid g_a(int p, int x);\nBOOL h_a(void);\n',
        }.items():
            p = Path(d, rel)
            p.parent.mkdir(parents=True, exist_ok=True)
            p.write_text(text)
        occ, nd = PP.scan(d)
        assert PP.stale(d, occ, nd) == []
        cs = PP.conflicts(occ, nd, d)
        assert [(c[0], c[1]) for c in cs] == [('g_a', 1)], cs


def test_missing_patches():
    with tempfile.TemporaryDirectory() as t:
        p = Path(t, 'port/subprojects/pokeheartgold-zhostfix.patch')
        p.parent.mkdir(parents=True)
        p.write_text('x\n')
        git = lambda *a: R.subprocess.run(['git', '-C', t, '-c', 'user.name=t', '-c', 'user.email=t@t'] + list(a),
                                          check=True, capture_output=True)
        git('init', '-q')
        git('add', '.')
        git('commit', '-qm', 'x')
        assert R.missing_patches(t) == []
        p.unlink()          # what a run killed while the late patches were aside leaves
        assert R.missing_patches(t) == ['port/subprojects/pokeheartgold-zhostfix.patch']
    try:
        R.killed(15, None)
        assert False
    except R.Killed as e:
        assert str(e) == 'killed by signal 15'


def test_hgss_build():
    """rv1: the tools' build dir: $HGSS_BUILD, else linux-hgss when it has compile commands, else the all-games build."""
    old = os.environ.pop('HGSS_BUILD', None)
    try:
        assert G4.hgss_build() in ('build/port/linux-hgss', 'build/port/linux')
        os.environ['HGSS_BUILD'] = 'build/x'
        assert G4.hgss_build() == 'build/x'
    finally:
        os.environ.pop('HGSS_BUILD', None)
        if old is not None:
            os.environ['HGSS_BUILD'] = old


def test_asset_tables_guard():
    """tl4: a boot exe with 178 asset tables (stale configure) is an error, 2834 is not, no line is not."""
    assert R.asset_tables('x\nassets: IPKE: 178 tables, 5 bytes\n') == 178
    assert R.asset_tables('nothing') is None
    assert 'stale' in R.tables_error('assets: IPKE: 178 tables, 1 bytes, x\n')
    assert R.tables_error('assets: IPKE: 2834 tables, 1 bytes, x\n') == ''
    assert R.tables_error('no line') == ''
    assert 'no `assets: IPKE' in R.tables_error('no line', strict=True)      # rp35: a missing line fails the post-vendor boot
    assert R.tables_error('assets: IPKE: 2834 tables, 1 bytes, x\n', strict=True) == ''
    assert 'stale' in R.tables_error('assets: IPKE: 178 tables, 1 bytes, x\n', strict=True)


def test_boot_fails_on_few_tables():
    out = tempfile.mkdtemp()
    r = _repin_on(out, out)
    r.secs = 1
    class P:
        stdout = 'port_run: done\n'
    d = os.path.join(out, 'new', 'run')

    def sh(*a, **k):    # port_run writes the exe's log into run/
        os.makedirs(d, exist_ok=True)
        Path(d, 'log.txt').write_text(text[0])
        return P()
    text = ['assets: IPKE: 178 tables, 1 bytes\n']
    r.sh = sh
    old = R.OUT
    R.OUT = out
    try:
        try:
            r.boot('new', 10)
            assert False, 'no error'
        except RuntimeError as e:
            assert '178' in str(e)
        text[0] = 'assets: IPKE: 2834 tables, 1 bytes\n'
        assert r.boot('new', 10) == 'port_run: done'
    finally:
        R.OUT = old


def test_boot_strict_after_vendor():
    """rp35: the `post` boot (after the vendor step) fails on a missing tables line; `new` does too once the build tree
    has hg_rom_assets.c, and does not before it."""
    out = tempfile.mkdtemp()
    r = _repin_on(out, out)
    r.secs = 1
    class P:
        stdout = 'port_run: done\n'
    cur = ['post']

    def sh(*a, **k):    # port_run writes the exe's log into run/ (boot() cleared it first)
        os.makedirs(os.path.join(out, cur[0], 'run'), exist_ok=True)
        Path(out, cur[0], 'run', 'log.txt').write_text('no tables line here')
        return P()
    r.sh = sh
    old, oldw = R.OUT, R.W
    R.OUT, R.W = out, os.path.join(out, 'w')
    try:
        try:
            r.boot('post', 10)
            assert False, 'no error'
        except RuntimeError as e:
            assert 'no `assets: IPKE' in str(e)
        cur[0] = 'new'
        assert r.boot('new', 10) == 'port_run: done'         # no hg_rom_assets.c in the tree yet
        os.makedirs(os.path.join(R.W, 'port/asmdata'))
        Path(R.W, 'port/asmdata/hg_rom_assets.c').write_text('')
        try:
            r.boot('new', 10)
            assert False, 'no error'
        except RuntimeError as e:
            assert 'no `assets: IPKE' in str(e)
    finally:
        R.OUT, R.W = old, oldw


def test_post_vendor_order():
    """rp35/rp36: commit() vendors, writes the asset rows, then post_vendor() (gen, ninja, post boot): the post build reads asset_rows_fnv.tsv, so a moved row fails it if the rows come after."""
    import types
    r = _repin_on(tempfile.mkdtemp(), tempfile.mkdtemp())
    calls = []
    r.git = lambda *a, **k: 'subject\n'
    r.post_vendor = lambda: calls.append('post')
    r.asset_rows = lambda: calls.append('rows')
    r.worker, r.new, r.lines = 'x', 'abc' * 13, []
    import hg_vendor
    old = hg_vendor.vendor
    hg_vendor.vendor = lambda *a, **k: calls.append('vendor')
    oldout = R.OUT
    R.OUT = tempfile.mkdtemp()
    try:
        r.commit('x')
    finally:
        hg_vendor.vendor, R.OUT = old, oldout
    assert calls == ['vendor', 'rows', 'post'], calls


def test_vendor_made_beside_boot():
    """rpf2 12-01: run() starts vendor_tree() beside the boot/battle runs; commit() then waits for it and puts its tree in
    place of the submodule dir (no second hg_vendor.vendor), before the asset rows and the post-vendor build."""
    import concurrent.futures as cf
    r = _repin_on(tempfile.mkdtemp(), tempfile.mkdtemp())
    calls = []
    r.git = lambda *a, **k: 'subject\n'
    r.post_vendor = lambda: calls.append('post')
    r.asset_rows = lambda: calls.append('rows')
    r.worker, r.new, r.lines = 'x', 'abc' * 13, []
    import hg_vendor
    old, oldout, oldroot = hg_vendor.vendor, R.OUT, R.ROOT
    hg_vendor.vendor = lambda *a, **k: calls.append('vendor')
    R.OUT, R.ROOT = tempfile.mkdtemp(), tempfile.mkdtemp()
    try:
        os.makedirs(os.path.join(R.OUT, 'vendor'))
        open(os.path.join(R.OUT, 'vendor', 'PIN'), 'w').write('new\n')
        os.makedirs(os.path.join(R.ROOT, R.SUB))
        open(os.path.join(R.ROOT, R.SUB, 'PIN'), 'w').write('old\n')
        r.vendor_fut = cf.ThreadPoolExecutor(1).submit(lambda: calls.append('made'))
        r.commit('x')
        assert open(os.path.join(R.ROOT, R.SUB, 'PIN')).read() == 'new\n'
        assert not os.path.exists(os.path.join(R.OUT, 'vendor'))
    finally:
        hg_vendor.vendor, R.OUT, R.ROOT = old, oldout, oldroot
    assert calls == ['made', 'rows', 'post'], calls


def test_vendor_tree_dest():
    """rpf2: vendor_tree() makes the tree under the run's out dir (never third_party/ while the runs read it)."""
    r = _repin_on(tempfile.mkdtemp(), tempfile.mkdtemp())
    r.new = 'abc' * 13
    import hg_vendor
    old, seen = hg_vendor.vendor, []
    hg_vendor.vendor = lambda src, rev, dest=None, **k: seen.append((rev, dest)) or ('c', 7)
    try:
        assert r.vendor_tree() == '7 files'
    finally:
        hg_vendor.vendor = old
    assert seen == [(r.new, os.path.join(R.OUT, 'vendor'))], seen


def test_post_vendor_without_hgss_src():
    """rp35: pokehg_gen.py (and meson's run of it) must not see HGSS_SRC after the vendor step, or it makes the tree from
    the decomp clone again and the hg_rom_assets.c never reaches it; the variables are back afterwards."""
    r = _repin_on(tempfile.mkdtemp(), tempfile.mkdtemp())
    seen = []
    os.environ['HGSS_SRC'], os.environ['HGSS_REV'] = '/x', 'abc'
    r.sh = lambda cmd, **k: seen.append(os.environ.get('HGSS_SRC'))
    r.say = lambda s: None
    r.errors = []
    r.step = lambda name, f, *a: f(*a)
    r.ninja = lambda: seen.append(os.environ.get('HGSS_SRC')) or 'ok'
    r.boot = lambda d, n: seen.append((d, n, os.environ.get('HGSS_REV')))
    try:
        r.post_vendor()
        assert seen == [None, None, ('post', R.POST_FRAMES, None)], seen
        assert os.environ['HGSS_SRC'] == '/x' and os.environ['HGSS_REV'] == 'abc'
    finally:
        del os.environ['HGSS_SRC'], os.environ['HGSS_REV']


def test_ninja_refreshes_when_pending():
    import port_wraps as PW
    r = _repin_on(tempfile.mkdtemp(), tempfile.mkdtemp())
    calls = []
    class P:
        returncode = 0
        stdout = '[1/1] x\n'
    r.sh = lambda cmd, **k: (calls.append(cmd[0]), P())[1]
    pend = [True, False]
    old = PW.hg_list_pending
    PW.hg_list_pending = lambda b: pend.pop(0) if pend else False
    try:
        r.ninja()
    finally:
        PW.hg_list_pending = old
    assert calls == ['meson', 'nice'], calls


def _repin_on(w, out):
    os.makedirs(w, exist_ok=True), os.makedirs(out, exist_ok=True)
    return R.Repin.__new__(R.Repin)


HDR3 = """diff --git a/include/h.h b/include/h.h
--- a/include/h.h
+++ b/include/h.h
@@ -1,2 +1,2 @@
-int f1(int);
+uintptr_t f1(int);
 l2
@@ -10,2 +10,2 @@
-int f2(int);
+uintptr_t f2(int);
 l11
@@ -20,2 +20,2 @@
-int f3(int);
+uintptr_t f3(int);
 l21
"""


def _hfile(f1='int f1(int);', f2='int f2(int);', f3='int f3(int);'):
    ls = ['l%d' % i for i in range(1, 25)]
    ls[0], ls[9], ls[19] = f1, f2, f3
    return '\n'.join(ls) + '\n'


def test_empty_hand_patch():
    """tl3: a hand patch with no hunk left (zhostfix after --zdrop) is deleted and listed; patch_empty() skips it."""
    with tempfile.TemporaryDirectory() as d:
        pp = lambda n: os.path.join(d, 'pokeheartgold-%s.patch' % n)  # noqa: E731
        Path(pp('zhostfix')).write_text('hand patch prose\n\ndiff --git a/x.c b/x.c\n')
        Path(pp('compile')).write_text(PATCH)
        Path(pp('wideprotos')).write_text('From: x\n')       # generated: never deleted
        assert G4.patch_empty(pp('zhostfix')) and not G4.patch_empty(pp('compile')) and G4.patch_empty(pp('nope'))
        saved, R.patch_path = R.patch_path, pp
        try:
            fake = type('F', (), {'hdrop': {}, 'say': lambda s, m: None})()
            msg = R.Repin.empties(fake)
        finally:
            R.patch_path = saved
        assert msg == '1 deleted: zhostfix' and fake.hdrop == {'zhostfix': 'deleted'}, (msg, fake.hdrop)
        assert not os.path.exists(pp('zhostfix')) and os.path.exists(pp('compile')) and os.path.exists(pp('wideprotos'))
        # checkout() / vendored_checkout() skip such a patch (no clone needed: nothing to apply)
        assert G4.patch_empty(pp('zhostfix'))


def test_split_failing_hunk():
    """tl3: one stale hunk of a generated header block (rp29: sub_02037030) drops only itself, not the whole block."""
    with tempfile.TemporaryDirectory() as t:
        w, out = os.path.join(t, 'w'), os.path.join(t, 'out')
        r = _repin_on(w, out)
        os.makedirs(os.path.join(w, 'include'))
        Path(w, 'include/h.h').write_text(_hfile(f2='int f2(int, int);'))     # upstream changed f2's line
        ins = os.path.join(t, 'wideprotos.head.patch')
        Path(ins).write_text('From: x\n\n' + HDR3)
        old_w, old_out, R.W, R.OUT = R.W, R.OUT, w, out
        r.partdrop, r.say = set(), lambda m: None
        try:
            assert r.sh(['git', 'apply', '--check', ins], check=False, cwd=w).returncode != 0
            whole = r.split_failing(ins, {'include/h.h'})
            assert whole == [] and r.partdrop == {'include/h.h'}, (whole, r.partdrop)
            txt = Path(ins).read_text()
            assert 'f1' in txt and 'f3' in txt and 'f2' not in txt and txt.startswith('From: x'), txt
            assert r.sh(['git', 'apply', '--check', ins], check=False, cwd=w).returncode == 0
            # every hunk failing: the file is returned to be dropped whole as before
            Path(w, 'include/h.h').write_text(_hfile('a', 'b', 'c'))
            Path(ins).write_text('From: x\n\n' + HDR3)
            assert r.split_failing(ins, {'include/h.h'}) == ['include/h.h']
        finally:
            R.W, R.OUT = old_w, old_out


def test_prune_head_upstream_drops_block():
    """rp27: a partly landed block whose head hunk is upstream goes whole: the trailing hunk that still applies (an #endif)
    would survive alone and break the build. A block whose head still applies keeps it; a FAILS hunk is a person's."""
    body = ('diff --git a/include/h.h b/include/h.h\n--- a/include/h.h\n+++ b/include/h.h\n'
            '@@ -1,2 +1,2 @@\n-int f1(int);\n+uintptr_t f1(int);\n l2\n'
            '@@ -20,2 +20,2 @@\n-int f3(int);\n+uintptr_t f3(int);\n l21\n')
    with tempfile.TemporaryDirectory() as t:
        w, out = os.path.join(t, 'w'), os.path.join(t, 'out')
        r = _repin_on(w, out)
        os.makedirs(os.path.join(w, 'include'))
        old_w, old_out, R.W, R.OUT = R.W, R.OUT, w, out
        try:
            Path(w, 'include/h.h').write_text(_hfile(f1='uintptr_t f1(int);'))      # head upstream, tail still applies
            assert r.prune(body) == '', r.prune(body)
            Path(w, 'include/h.h').write_text(_hfile())                              # nothing upstream
            assert r.prune(body) == body
            Path(w, 'include/h.h').write_text(_hfile(f3='uintptr_t f3(int);'))      # only the tail upstream
            pr = r.prune(body)
            assert 'f1' in pr and 'f3' not in pr, pr
            Path(w, 'include/h.h').write_text(_hfile(f3='other'))                    # tail FAILS, head applies
            assert r.prune(body) is None
        finally:
            R.W, R.OUT = old_w, old_out


def test_dirty_generated():
    with tempfile.TemporaryDirectory() as t:
        p = Path(t, 'port/subprojects/pokeheartgold-wideprotos.patch')
        p.parent.mkdir(parents=True)
        p.write_text('x\n')
        git = lambda *a: R.subprocess.run(['git', '-C', t, '-c', 'user.name=t', '-c', 'user.email=t@t'] + list(a),
                                          check=True, capture_output=True)
        git('init', '-q'), git('add', '.'), git('commit', '-qm', 'x')
        assert R.dirty_generated(t) == []
        p.write_text('y\n')
        assert R.dirty_generated(t) == ['port/subprojects/pokeheartgold-wideprotos.patch']


def main():
    bad = 0
    for n, f in list(globals().items()):
        if n.startswith('test_'):
            try:
                f()
                print('ok', n)
            except AssertionError as e:
                bad += 1
                print('FAIL', n, e)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
