#!/usr/bin/env python3
"""vcs_digest.py FILE.vcs... [--chunks] [--tags]: a frame-state digest of each capture that ignores libntr's own picture and the INFO text.

One line per file: "<file name> <sha1>", where sha1 = SHA-1 over (the chunk's 4-byte name + the chunk's data bytes, no length, no
padding), for every chunk in file order EXCEPT LSHT and INFO. Two captures with the same digest hold the same game state (registers,
VRAM, palettes, OAM, the 3D commands, the 3D layer) whatever drew them.
GX3D is hashed without Smooth motion's tag records (op 0 = NOP, flags bit 3: libntr's simulator/sim_g3tag.h): a host records them
only while it runs Smooth motion (or BWPORT_VCAPTURE_TAGS=1), the geometry engine never sees them, and without them a Mac run with
Smooth motion on digests as a desktop run with it off (--chunks' GX3D line too). --tags keeps them (the chunk's raw bytes).
--chunks: after each file's line, one indented line per chunk (every chunk, LSHT and INFO too): "  <name> <size> <sha1 of the chunk's data>",
to see which chunk differs. Reads the file with tools/vcs_dump.py's Vcs.
"""
import hashlib
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from vcs_dump import Vcs

SKIP = ('LSHT', 'INFO')
TAG_FLAG = 8  # sim_vcapture.cpp: a tag is the entry op 0 | 3 << 8 | 8 << 16 and its 3 parameters


def untagged(gx3d):
    """The GX3D chunk's entries (header op | nparams << 8 | flags << 16, then the parameters) without the tag records"""
    w = struct.unpack('<%dI' % (len(gx3d) // 4), gx3d[:len(gx3d) // 4 * 4])
    out, i = [], 0
    while i < len(w):
        n = (w[i] >> 8) & 0xFF
        if (w[i] & 0xFF) != 0 or not ((w[i] >> 16) & TAG_FLAG):
            out.extend(w[i:i + 1 + n])
        i += 1 + n
    return struct.pack('<%dI' % len(out), *out) + gx3d[len(gx3d) // 4 * 4:]


def digest(path, chunks=False, keep_tags=False):
    v = Vcs(path)
    if not keep_tags and 'GX3D' in v.data:
        v.data['GX3D'] = untagged(v.data['GX3D'])
    tags = [t for t, _, _ in v.chunks]
    if len(set(tags)) != len(tags):
        raise ValueError('%s: a chunk name occurs twice' % path)
    h = hashlib.sha1()
    for tag in tags:
        if tag not in SKIP:
            h.update(tag.encode('latin1') + v.data[tag])
    lines = ['%s %s' % (os.path.basename(path), h.hexdigest())]
    if chunks:
        for tag in tags:
            lines.append('  %s %d %s' % (tag, len(v.data[tag]), hashlib.sha1(v.data[tag]).hexdigest()))
    return lines


def main(argv):
    chunks, keep_tags = '--chunks' in argv, '--tags' in argv
    files = [a for a in argv if a not in ('--chunks', '--tags')]
    if not files:
        print(__doc__.strip())
        return 2
    for f in files:
        print('\n'.join(digest(f, chunks, keep_tags)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
