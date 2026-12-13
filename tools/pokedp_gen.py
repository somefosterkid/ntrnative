#!/usr/bin/env python3
"""tools/pokedp_gen.py: the working copy of Pokemon Diamond/Pearl's C for the port, in build/pokediamond. The pattern is
tools/pokehg_gen.py's vendored one (shared code: tools/pokegen4.py).

The files are third_party/pokediamond's (tools/dp_vendor.py's tree, PIN = its commit) when it exists, else those
tools/dp_vendor.py takes from a clone of the D/P fork ($DP_SRC or --src, at --rev; --gen / $DP_GEN: the checkout its
build ran in, for the generated headers). They become a git repo of one commit in build/pokediamond, the port's patches
applied (port/subprojects/pokediamond-*.patch, in name order), and generated headers written into gen/:
dp_overlay_ids.h (each overlay's number by its arm9.lsf name, for port_dp.h's FS_OVERLAY_ID), dp_plat_overlays.h (the
Platinum overlay names the pieces use, invalid unless a names header maps them) and, in gen/sdk, an empty
header for each SDK/NitroSystem/MW header name the D/P C includes that the tree does not have (pret's arm9/lib and
include-mw ones, left out: port_dp.h's nitro.h and nnsys.h have the SDK). Run again, it does nothing while the files
and the patches are the same (.bwport-stamp).

  python3 tools/pokedp_gen.py [--force] [--src DIR [--rev C] [--gen DIR2]]   # prints the working copy's path
"""
import argparse, glob, hashlib, os, re, shutil, subprocess, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokegen4 as G4  # noqa: E402
import dp_vendor  # noqa: E402
import pokedp_assets  # noqa: E402
import pokedp_allocs  # noqa: E402
import pokedp_asm  # noqa: E402
import pokedp_fwdargs  # noqa: E402
import pokedp_literals  # noqa: E402
import pokedp_statics  # noqa: E402

ROOT = G4.ROOT
SUB = dp_vendor.SUB
WORK = os.path.join(ROOT, 'build/pokediamond')
PATCHES = os.path.join(ROOT, 'port/subprojects/pokediamond-*.patch')
# the D/P C's own trees (an include that none of them, nor gen/, has is an SDK name: gen/sdk's empty header)
DP_TOPS = ['arm9/src', 'arm9/overlays', 'include']
SHIM = '// tools/pokedp_gen.py: a header of pret\'s arm9/lib or include-mw; on the PC port_dp.h has it (libntr, lib/nnsys)\n'


IO_REG = re.compile(r'(\(\s*(?:volatile |const )?(?:vu|vs|u|s)(?:8|16|32) ?\*\s*\)\s*)0x(0400[0-9A-Fa-f]{4})\b')
IO_SWAP = re.compile(r'\*\s*\(\s*(?:vu|u|s)32 ?\*\s*\)\s*0x04000540 = (\d+);')


# the DS's address -> libntr's name: on the host each register is a variable of its own
IO_NAMES = {'0000': 'DISPCNT', '0008': 'BG0CNT', '0050': 'BLDCNT', '0060': 'DISP3DCNT', '1000': 'DB_DISPCNT'}


def io_regs(text):
    """A drafted piece's register by its DS address, as libntr's variable for it (an address that is not in IO_NAMES stops the
    build); the write to the geometry engine's swap port (a command, not a register) as the SDK's call."""
    text = IO_SWAP.sub(lambda m: 'G3_SwapBuffers((GXSortMode)%d, (GXBufferMode)%d);' % (int(m[1]) & 1, int(m[1]) >> 1), text)
    return IO_REG.sub(lambda m: '%sREG_%s_ADDR' % (m[1], IO_NAMES[m[2][4:].lower()]), text)


def apply_io_regs(work):
    for f in glob.glob(os.path.join(work, 'plat/split/*.c')):
        t = open(f, encoding='latin-1').read()
        new = io_regs(t)
        if new != t:
            open(f, 'w', encoding='latin-1').write(new if '<nitro.h>' in new else '#include <nitro.h>\n' + new)


def overlay_ids(lsf):
    """gen/dp_overlay_ids.h: SDK_OVERLAY_<name>_ID as each overlay's number in arm9.lsf (its order: the ROM's table's).
    On the DS it is a linker symbol whose address is the number; port_dp.h's FS_OVERLAY_ID pastes the name onto it (a
    Platinum piece's name goes through its plat/names map, SDK_OVERLAY_bag_ID -> SDK_OVERLAY_OVERLAY_NN_ID, first)."""
    names = re.findall(r'(?m)^Overlay\s+(\S+)', lsf)
    return ('// Written by tools/pokedp_gen.py from arm9/arm9.lsf. Don\'t edit.\n#pragma once\n'
            + ''.join('#define SDK_OVERLAY_%s_ID %d\n' % (n, i) for i, n in enumerate(names)))


def plat_overlays(work, lsf):
    """gen/dp_plat_overlays.h: SDK_OVERLAY_<name>_ID as SDK_OVERLAY_INVALID_ID (-1) for every Platinum overlay name the pieces
    name. A piece is its whole Platinum TU's text with one function kept: a table of the TU's that names an overlay D/P
    lacks is dead data MWCC drops, but clang still evaluates it. A piece's names header defines the ones D/P has (after)."""
    have = set(re.findall(r'(?m)^Overlay\s+(\S+)', lsf))
    names = set()
    for f in glob.glob(os.path.join(work, 'plat/split/*.c')) + glob.glob(os.path.join(work, 'plat/src/**/*.c'),
                                                                       recursive=True):
        names |= set(re.findall(r'\bFS_(?:OVERLAY_ID|EXTERN_OVERLAY)\((\w+)\)', open(f, errors='replace').read()))
    return ('// Written by tools/pokedp_gen.py from the pieces. Don\'t edit.\n#pragma once\n'
            + ''.join('#define SDK_OVERLAY_%s_ID 0xFFFFFFFFu\n' % n for n in sorted(names - have)))


SDK_HEADER = re.compile(r'^(?:nitro|nnsys|nitroWiFi|base)/|^(?:nitro|nnsys|dwc|NNS|MSL|function_target|code)\w*\.h$')


def sdk_shims(work):
    """The SDK's header names the C includes that the working copy does not have (by name for the pieces; for pret's own C any
    header that is nowhere in the tree)."""
    dirs = ['include', 'files', 'arm9', '.', 'plat/build_dp', 'plat/nns_dp'] + \
        [os.path.relpath(d, work) for d in sorted(glob.glob(os.path.join(work, 'arm9/overlays/*/include')))]
    miss = set()
    for top in DP_TOPS + ['plat']:
        for dp, _, fn in os.walk(os.path.join(work, top)):
            for f in fn:
                if not f.endswith(('.c', '.h')):
                    continue
                for h in G4.INCLUDE.findall(open(os.path.join(dp, f), errors='replace').read()):
                    if h in miss or (top == 'plat' and not SDK_HEADER.match(h)) or h.startswith('..'):
                        continue
                    if not (os.path.exists(os.path.join(dp, h))
                            or any(os.path.exists(os.path.join(work, d, h)) for d in dirs)):
                        miss.add(h)
    return sorted(miss)


# what holds on the DS only, taken out of every file (before the port's patches, so those are cut against the result):
# the decomp's 32-bit struct size checks (a negative array on a 64-bit host), and an overlay's number read as a linker
# symbol's address (the number itself here: overlay_ids())
DS_ONLY = [(re.compile(rb'(?m)^typedef char (?:LAYER|DP)_CHK_\w+\[.*$'), b''),
           (re.compile(rb'(?m)^extern \w+ SDK_OVERLAY_\w+_ID(?:\[\])?;[ \t]*$'), b''),
           (re.compile(rb'&(SDK_OVERLAY_\w+_ID)\b'), rb'\1')]


def ds_only(files):
    for p, d in files.items():
        if p.endswith(('.c', '.h')) and (b'_CHK_' in d or b'SDK_OVERLAY_' in d):
            for rx, to in DS_ONLY:
                d = rx.sub(to, d)
            files[p] = d
    return files


def fill(work, files, patches):
    """work: a git repo of one commit holding files ({path: bytes}), patches applied; returns that commit."""
    git = ['git', '-C', work, '-c', 'user.name=pokedp_gen', '-c', 'user.email=pokedp_gen@localhost']
    if not os.path.isdir(os.path.join(work, '.git')):
        os.makedirs(work, exist_ok=True)
        subprocess.check_call(['git', 'init', '-q', work])
    subprocess.check_call(git + ['read-tree', '--empty'])
    subprocess.check_call(git + ['clean', '-ffdxq', '-e', '/.bwport-stamp'])
    for p, d in files.items():
        os.makedirs(os.path.dirname(os.path.join(work, p)), exist_ok=True)
        open(os.path.join(work, p), 'wb').write(d)
    subprocess.check_call(git + ['add', '-A', '.'])
    env = dict(os.environ, GIT_AUTHOR_DATE='2000-01-01T00:00:00Z', GIT_COMMITTER_DATE='2000-01-01T00:00:00Z')
    subprocess.check_call(git + ['commit', '-qm', 'the D/P tree', '--allow-empty'], env=env)
    for p in patches:
        r = subprocess.run(['git', '-C', work, 'apply', '--whitespace=nowarn', p], stdout=subprocess.PIPE,
                           stderr=subprocess.STDOUT, text=True)
        if r.returncode:
            raise PatchError(os.path.basename(p), sorted(set(re.findall(r'^error: (\S+?):', r.stdout, re.M))), r.stdout)
    return G4.head(work)


class PatchError(Exception):
    """A port patch that no longer applies to the clean tree: its name and the files whose hunks fail (never carried
    over by hand: fix or drop that patch, the tree and the generated headers are made again from the pin every run)."""
    def __init__(self, name, files, out=''):
        Exception.__init__(self, 'patch %s does not apply: %s' % (name, ' '.join(files) or out[:200]))
        self.name, self.files, self.out = name, files, out


def read_tree(d):
    out = {}
    for dp, _, fn in os.walk(d):
        for f in fn:
            out[os.path.relpath(os.path.join(dp, f), d)] = open(os.path.join(dp, f), 'rb').read()
    return out


def tree(force=False, src=None, rev='HEAD', gen=None, work=WORK, vendored=None, patches=None):
    """The working copy's path, made or brought up to date (a file whose content is what it was keeps its mtime)."""
    patches = sorted(glob.glob(PATCHES)) if patches is None else patches
    src = src or os.environ.get('DP_SRC')
    gen = gen or os.environ.get('DP_GEN')
    vendored = vendored or os.path.join(ROOT, SUB)   # (dp_repin.py --dest names another tree)
    vend = not src and os.path.isfile(os.path.join(vendored, 'PIN'))
    if vend and vendored != os.path.join(ROOT, SUB):
        ident = 'vendored-' + open(os.path.join(vendored, 'PIN')).read().strip() + ' ' + vendored   # (+ its file list)
        h = hashlib.sha1()
        for dp, dn, fn in sorted(os.walk(vendored)):
            dn.sort()
            for f in sorted(fn):
                s = os.stat(os.path.join(dp, f))
                h.update(('%s/%s %d %d\n' % (dp, f, s.st_size, s.st_mtime_ns)).encode())
        ident += ' ' + h.hexdigest()
    elif vend:
        h = hashlib.sha1(subprocess.check_output(['git', '-C', ROOT, 'ls-files', '-s', '--', SUB]))
        h.update(subprocess.check_output(['git', '-C', ROOT, 'diff', '--', SUB]))
        ident = 'vendored-' + h.hexdigest()
    elif src:
        ident = subprocess.check_output(['git', '-C', src, 'rev-parse', rev + '^{commit}'], text=True).strip()
        ident += ' ' + os.path.abspath(gen or src)
    else:
        raise SystemExit('pokedp_gen: no %s/PIN: name a clone of the D/P fork (--src or DP_SRC)' % SUB)
    # (and this file's own: its generated headers change with it)
    ident += ' ' + hashlib.sha1(open(os.path.abspath(__file__), 'rb').read()).hexdigest()
    ident += ' ' + hashlib.sha1(open(pokedp_assets.__file__, 'rb').read()).hexdigest()
    for f in (pokedp_allocs.__file__, pokedp_asm.__file__, pokedp_fwdargs.__file__, pokedp_fwdargs.TABLE, pokedp_literals.__file__, pokedp_literals.TABLE, pokedp_statics.__file__, pokedp_statics.TABLE):
        ident += ' ' + hashlib.sha1(open(f, 'rb').read()).hexdigest()
    pro = os.path.join(ROOT, 'port/dp_protos.tsv')   # (pokedp_cc.py's wrappers have these prototypes)
    ident += ' ' + hashlib.sha1(open(pro, 'rb').read() if os.path.exists(pro) else b'').hexdigest()
    ident += ' ' + hashlib.sha1(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'pokedp_cc.py'), 'rb').read()).hexdigest()
    for n in ('dp_symrens', 'dp_data_names'):   # (and its renames, the data names)
        sy = os.path.join(ROOT, 'port/%s.tsv' % n)
        ident += ' ' + hashlib.sha1(open(sy, 'rb').read() if os.path.exists(sy) else b'').hexdigest()
    st, sf = G4.stamp(ident, patches), os.path.join(work, '.bwport-stamp')
    old = open(sf).read().split('\n') if os.path.exists(sf) else []
    if not force and len(old) > 1 and old[0] == st and G4.head(work) == old[1]:
        return work
    snap = G4.snapshot(work)
    files = read_tree(vendored) if vend else dp_vendor.collect(src, rev, gen)[1]
    head = fill(work, ds_only(files), patches)
    pokedp_assets.c_apply(work)   # (the C tables that are blanks: writable, registered to be filled from the ROM)
    apply_io_regs(work)   # (a drafted piece's register by its DS address)
    pokedp_allocs.apply(work)   # (a draft's struct allocated by its DS size: twice that)
    pokedp_fwdargs.apply(work)   # (the arguments a call leaves out: the DS has them in their registers)
    pokedp_literals.apply(work)   # (the pieces' literals that are Platinum's: read from the D/P label)
    pokedp_statics.apply(work)   # (a file static is one variable in all its pieces, and the assembly's label)
    pokedp_asm.write_named(work)   # (the tables C reads: aligned as C takes them to be)
    lsf = open(os.path.join(work, 'arm9/arm9.lsf')).read()
    os.makedirs(os.path.join(work, 'gen/sdk'), exist_ok=True)
    open(os.path.join(work, 'gen/dp_overlay_ids.h'), 'w').write(overlay_ids(lsf))
    open(os.path.join(work, 'gen/dp_plat_overlays.h'), 'w').write(plat_overlays(work, lsf))
    for h in sdk_shims(work):
        p = os.path.join(work, 'gen/sdk', h)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w').write(SHIM)
    import pokedp_cc
    for p, text in pokedp_cc.wrappers(work).items():
        p = os.path.join(work, p)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w').write(text)
    open(sf, 'w').write(st + '\n' + head)
    G4.keep_mtimes(work, snap)
    return work


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--force', action='store_true', help='fill and patch again')
    ap.add_argument('--src', metavar='DIR', help='a clone of the D/P fork (default $DP_SRC; else third_party/pokediamond)')
    ap.add_argument('--rev', default='HEAD', help="--src's commit (default HEAD)")
    ap.add_argument('--gen', metavar='DIR', help="the checkout the fork's build ran in (default --src)")
    ap.add_argument('--work', metavar='DIR', default=WORK, help='the working copy (default build/pokediamond)')
    o = ap.parse_args()
    print(tree(o.force, o.src and os.path.abspath(o.src), o.rev, o.gen and os.path.abspath(o.gen), os.path.abspath(o.work)))


if __name__ == '__main__':
    main()
