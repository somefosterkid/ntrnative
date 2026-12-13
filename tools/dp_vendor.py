#!/usr/bin/env python3
"""tools/dp_vendor.py: third_party/pokediamond, the Diamond/Pearl decompilation (pret/pokediamond plus our changes), as
plain files: the source of the decomp's working fork at a commit (PIN) and nothing else. Same idea as tools/hg_vendor.py
for HeartGold/SoulSilver, but no generators run: the C and headers (arm9, arm7, include, layer, plat/split|src|include|
lib|bw|hg|notwin), the asm the link needs (arm9, arm7, with the overlays), the link scripts (.lsf) and the few generated ID
headers under plat/{bw,hg}/build. Everything else of the fork stays out: its decompilation tools (tools/), the SDK
sources under plat/subprojects and plat/hg/subprojects, the game's text, graphics and files (files/, graphics/,
plat/build), the derived indexes with local paths (plat/names, plat/units.tsv, plat/*.mk). The port does not build
D/P yet (configure.py never reads third_party/pokediamond); this is the source, kept in the tree.

    python3 tools/dp_vendor.py SRC [--rev COMMIT]   # SRC: a clone of the fork (default rev: its HEAD)
    python3 tools/dp_vendor.py --package DIR        # DIR: the decomp's handover package (tools/dp_package.py): the C files its
                                                    # table says are the game's, with the headers they reach (package_files)
    (--dest DIR: another place than third_party/pokediamond.)  tools/dp_repin.py runs this, the blanking and the rest.

The game's text that the C quotes in comments (pokeplatinum's comments quote its messages) is cut from those comments,
as tools/hg_vendor.py does (its untext(): needs the ROMs in orig/). The game's data in the asm data sections and the C
tables is blanked by tools/dp_assets.py (zeros plus rows in port/assets_{d,p,other}.tsv; run it after each vendoring: it
needs the Diamond and Pearl ROMs). What tools/rom_leak_check.py still finds (code inside the disassembly, header
constants, SDK text) is accepted in tools/rom_leak_allow.txt, with the reason; text left in code is allowed per id in
tools/rom_text_allow.txt.
"""
import argparse, io, os, re, shutil, subprocess, sys, tarfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SUB = 'third_party/pokediamond'
DEST = os.path.join(ROOT, SUB)
TOPS = ['arm9', 'arm7', 'include', 'include-mw', 'layer', 'plat']
# plat's pieces: split (Platinum-derived C cut into units), notwin (headers the notwin_ units include), src, include, lib;
# bw (pokebw2's C and headers), hg (HGSS's)
KEEP = re.compile(r'^(?:'
                  r'(?:arm9|arm7)/(?:.+/)?[^/]+\.(?:c|h|s|inc|lsf)'
                  r'|(?:include|include-mw|layer)/.+\.h'
                  r'|plat/(?:split|src|include|lib|bw|hg|notwin)/.+\.(?:c|h|inc|naix)'
                  r')$')
# inside those: SDK sources (plat/hg/subprojects) and a generated copy of one (plat/hg/build/*/subprojects)
DROP = re.compile(r'^plat/hg/(?:subprojects|build/[^/]+/subprojects)/')


# the working fork's comments that name its own method (a round, a path of its machine): cut (tools/public_scrub.py)
FIXES = [(re.compile(r' \(round \d+\)'), ''), (re.compile(r'; round \d+:'), ';'), (re.compile(r' \(see /mnt/[a-z]/[^)]*\)'), ''),
         (re.compile(r"inside the own\w+' pal pad"), 'inside the pal pad')]


def fix_notes(files):
    """files with FIXES applied to every line of the C and headers; the number of lines changed."""
    n = 0
    for p, d in files.items():
        if not p.endswith(('.c', '.h')):
            continue
        out = []
        for ln in d.decode('utf-8', 'replace').splitlines(True):
            new = ln
            for rx, to in FIXES:
                new = rx.sub(to, new)
            n += new != ln
            out.append(new)
        files[p] = ''.join(out).encode()
    return n


def keep(path):
    """Whether the vendored tree gets this file of the fork."""
    return bool(KEEP.match(path)) and not DROP.match(path)


def members(src, rev):
    """{path: bytes} of the kept files of src at rev."""
    tar = subprocess.check_output(['git', '-C', src, 'archive', '--format=tar', rev, '--'] + TOPS)
    with tarfile.open(fileobj=io.BytesIO(tar)) as t:
        return {m.name: t.extractfile(m).read() for m in t if m.isfile() and keep(m.name)}


def collect(src, rev='HEAD', gen=None):
    """(commit, {path: bytes}) of a clone of the fork (pokedp_gen's --src mode; gen is the older API's, unused)."""
    commit = subprocess.check_output(['git', '-C', src, 'rev-parse', rev + '^{commit}'], text=True).strip()
    return commit, members(src, commit)


INCLUDE = re.compile(rb'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)[">]', re.M)
SDK_ASM = re.compile(r'^(?:OS|MI|CTRDG|CARD|FS|GX|G2|G2S|G3|G3X|GXS|SND|SNDEX|PXI|PM|SPI|RTC|WM|WVR|WBT|WCM|Wcm|DWC|DGT|CPS|CPSi|SOC|SOCL|'
                     r'SOCLi|SVC|PAD|TP|TS|MATH|MB|PRC|CP|EXI|FX|NNS|NNSi|NvRAM|ARM|SSL|CTRDGi|RUNTIME|MSL|STD)_')
SECTION = re.compile(r'^\s*(?:\.section\s+([.\w]+)|\.(text|data|rodata|bss)\b)')


def asm_data(text):
    """An assembly file without its code: the lines of .text are dropped (the port compiles the C), the rest stays. '' when
    nothing but directives is left."""
    out, sec, real = [], None, False
    for ln in text.splitlines(True):
        m = SECTION.match(ln)
        if m:
            sec = (m.group(1) or m.group(2)).lstrip('.')
        if sec == 'text' or ln.lstrip().startswith('.extern'):
            continue
        out.append(ln)
        real = real or (sec is not None and not m and ln.strip() != '')
    return ''.join(out) if real else ''


def at(tree, p):
    """Where the package has the tree's file p: a header its build generates is in port/headers/, the rest in the tree."""
    g = os.path.join(tree, 'port/headers', p)
    return g if os.path.isfile(g) else os.path.join(tree, p)


def header_closure(tree, units):
    """The headers the units include, directly or not, that are in the tree and are not a library's: each group of units
    with the same include dirs is walked once with those dirs (both sides of an #if are followed)."""
    import dp_package
    groups = {}
    for u in units:
        groups.setdefault(tuple(u['include']), []).append(u)
    want, text, isfile = set(), {}, {}

    def there(p):
        if p not in isfile:
            isfile[p] = os.path.isfile(at(tree, p))
        return isfile[p]
    for dirs, us in groups.items():
        todo = [f for u in us for f in (u['file'], u['names']) if f and there(f)]
        seen = set(todo)
        while todo:
            f = todo.pop()
            if f not in text:
                text[f] = [x.decode() for x in INCLUDE.findall(open(at(tree, f), 'rb').read())]
            for inc in text[f]:
                for d in (os.path.dirname(f),) + dirs:
                    p = os.path.normpath(os.path.join(d, inc))
                    if not p.startswith('..') and not dp_package.LIB_DIR.search(p) and there(p):
                        if p not in seen:
                            seen.add(p)
                            todo.append(p)
                        break
        want |= seen
    return want


MSG_HEADER = re.compile(rb'#include "msgdata/(msg/\w+)\.h"')
MSG_ROW = re.compile(r'<row id="(\w+)" index="(\d+)"')


def message_headers(tree, files):
    """{path: bytes} of the message-number headers the C includes (msgdata/msg/narc_NNNN.h: the decomp's build writes them
    from its message files): the numbers the C names, and nothing of the messages."""
    out, used = {}, set(re.findall(rb'\bnarc_\d{4}_\w+', b'\n'.join(d for p, d in files.items() if p.startswith('arm9/'))))
    for d in list(files.values()):
        for n in MSG_HEADER.findall(d):
            n = n.decode()
            gmm = os.path.join(tree, 'files/msgdata/%s.gmm' % n)
            if 'files/msgdata/%s.h' % n not in out and os.path.isfile(gmm):
                ids = MSG_ROW.findall(open(gmm, encoding='utf-8', errors='replace').read())
                out['files/msgdata/%s.h' % n] = ('#pragma once\n' + ''.join(
                    '#define %s %s\n' % (a, b) for a, b in ids if a.encode() in used)).encode()
    return out


BANK = re.compile(r'^plat/build/res/text/bank/\w+\.h$')


def prune_banks(files):
    """The message-ID headers msgenc generates (plat/build/res/text/bank/*.h, one #define per message, the name made of
    the message's words): only the #defines whose name some other vendored file uses stay, as message_headers() does for the
    narc_ numbers; the count of defines dropped."""
    names = set()
    for p in files:
        if BANK.match(p):
            names.update(re.findall(rb'(?m)^#define (\w+)\s', files[p]))
    used = set()
    for p, d in files.items():
        if not BANK.match(p) and p.endswith(('.c', '.h', '.inc')):
            used.update(w for w in set(re.findall(rb'\w+', d)) if w in names)
    n = 0
    for p in [p for p in files if BANK.match(p)]:
        keep = []
        for ln in files[p].splitlines(True):
            m = re.match(rb'#define (\w+)\s', ln)
            if m and m[1] not in used:
                n += 1
            else:
                keep.append(ln)
        files[p] = b''.join(keep)
    return n


def package_files(pkg):
    """{path: bytes} the port takes from a handover package: the game's C files with their names headers, the headers those
    include, the data of the game's assembly files, the link script, and the tables cut to the same rows."""
    import dp_package
    tree, units, out = pkg.export, pkg.units(), {}
    for p in header_closure(tree, units):
        out[p] = open(at(tree, p), 'rb').read()
    out.update(message_headers(tree, out))
    prune_banks(out)
    out['arm9/arm9.lsf'] = open(os.path.join(tree, 'arm9/arm9.lsf'), 'rb').read()
    for top in ['arm9/asm'] + ['arm9/overlays/%s/asm' % d for d in sorted(
            os.listdir(os.path.join(tree, 'arm9/overlays')) if os.path.isdir(os.path.join(tree, 'arm9/overlays')) else [])]:
        n = dp_package.overlay_of(top + '/')
        if n in dp_package.ONLINE_OVERLAYS or not os.path.isdir(os.path.join(tree, top)):
            continue
        for f in sorted(os.listdir(os.path.join(tree, top))):
            p = top + '/' + f
            if f.endswith('.inc'):
                out[p] = open(os.path.join(tree, p), 'rb').read()
            elif f.endswith('.s') and not SDK_ASM.match(f):
                d = asm_data(open(os.path.join(tree, p), encoding='utf-8', errors='replace').read())
                if d:
                    out[p] = d.encode()
    sets = set()
    cols = ['stem', 'class', 'pergame', 'src', 'asm_unit', 'flagset', 'names_header', 'shadows']
    rows = ['\t'.join(cols)]
    for r in pkg.files:
        if dp_package.game_row(r):
            rows.append('\t'.join(r.get(c, '') for c in cols))
            sets.add(r['flagset'])
    out['port/files.tsv'] = ('\n'.join(rows) + '\n').encode()
    rows = ['id\tI\ti\tir\tD']
    for i in sorted(sets):
        inc, dfn = pkg.flagset(i)
        rows.append('%s\t%s\t\t\t%s' % (i, ' '.join(inc), ' '.join(dfn)))
    out['port/flagsets.tsv'] = ('\n'.join(rows) + '\n').encode()
    for t in ('stubs.tsv', 'store.tsv', 'wideprotos.tsv', 'overlay_loads.tsv', 'ifdefs.tsv'):
        p = os.path.join(pkg.tabdir, t)
        if os.path.exists(p):   # (the store's `how` names the decomp's own method and paths)
            rows = dp_package.read_tsv(p)
            cols = [c for c in rows[0] if c not in ('how', 'source')] if rows else []
            out['port/' + t] = '\n'.join('\t'.join(r) for r in [cols] + [[x[c] for c in cols] for x in rows]).encode() + b'\n'
    return out


def clean(files):
    """The game text cut from comments and the fork's notes fixed, in place; returns the lines to print."""
    import hg_vendor
    msgs = []
    before = dict(files)
    for _ in range(4):   # cutting a line can leave the rest of a quote as a new finding: until nothing changes
        prev = dict(files)
        left = hg_vendor.untext(files)
        if files == prev:
            break
    rest = []
    for f in left:   # a block comment's line whose earlier lines were cut already (untext finds no start): ` *` is all that stays
        path, a, b = f[:3]
        lines = files[path].decode('utf-8', 'replace').splitlines(True)
        if all(ln.lstrip().startswith('*') for ln in lines[a - 1:b]):
            lines[a - 1:b] = [' *\n'] * (b - a + 1)
            files[path] = ''.join(lines).encode()
        else:
            rest.append(f)
    left = rest
    msgs.append('dp_vendor: %d lines naming the fork\'s method fixed' % fix_notes(files))
    changed = [p for p in files if files[p] != before[p]]
    msgs.append('dp_vendor: game text cut from the comments of %d files (%d lines)' % (len(changed), sum(
        sum(x != y for x, y in zip(before[p].splitlines(), files[p].splitlines())) for p in changed)))
    for f in left:
        msgs.append('dp_vendor: still game text (code, not a comment: tools/rom_text_allow.txt): %s:%d-%d: %d words [%s]' % f)
    return msgs


def write(files, rev, dest=DEST):
    """dest made again from files, PIN = rev; returns the summary line."""
    if os.path.isdir(dest):
        shutil.rmtree(dest)
    for p, d in sorted(files.items()):
        out = os.path.join(dest, p)
        os.makedirs(os.path.dirname(out), exist_ok=True)
        with open(out, 'wb') as f:
            f.write(d)
    with open(os.path.join(dest, 'PIN'), 'w') as f:
        f.write(rev + '\n')
    return '%s: %d files, %.1f MB at %s' % (os.path.relpath(dest, ROOT), len(files), sum(map(len, files.values())) / 1e6, rev[:9])


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[1])
    ap.add_argument('src', nargs='?', help='a clone of the fork, or with --package the handover package directory')
    ap.add_argument('--rev', default='HEAD')
    ap.add_argument('--package', metavar='DIR', help="vendor a handover package: the game's files (tools/dp_package.py)")
    ap.add_argument('--dest', default=DEST, help='default third_party/pokediamond')
    a = ap.parse_args()
    if a.package:
        import dp_package
        pkg = dp_package.Package(a.package)
        rev, files = pkg.name, package_files(pkg)
    elif a.src:
        rev, files = collect(a.src, a.rev)
    else:
        ap.error('name a clone of the fork or --package DIR')
    for m in clean(files):
        print(m)
    print(write(files, rev, os.path.abspath(a.dest)))


if __name__ == '__main__':
    main()
