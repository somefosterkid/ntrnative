#!/usr/bin/env python3
"""Diamond and Pearl's script command table and global script ranges, read from the ROM's ARM9 code.

D/P keep the command table in assembly (a table of 721 handler addresses), not in a C table as Platinum does, and the
decompilation's handlers are partly C, partly assembly. So the argument layout of every command is derived from the
handler's machine code (Thumb): which reads of the script stream it makes, in order. A handler's reads are:
  ScriptReadHalfword / ScriptReadWord (calls to two fixed addresses), the inline ScriptReadByte (ctx->scriptPtr is the
  word at ctx + 8, a store of ptr + 1), and a halfword read followed by a call of FieldSystem_VarGet ('a': a variable or
  a value) or GetVarPointer ('v': a variable). A helper that is called with the context is followed (three levels).
The layout letters are story.py's: 1 2 4 a v. Diamond's and Pearl's handlers read the same (checked by the tests).

The global script ranges (ids 2000 and up: which scr_seq file and where its numbering starts) are the compare chain of
LoadScriptsAndMessagesByMapId, run for every id.

    python3 tools/story_arm.py dp|pe     # prints the command and range counts
"""
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from capstone import CS_ARCH_ARM, CS_MODE_THUMB, Cs  # noqa: E402
from capstone.arm import ARM_OP_IMM, ARM_OP_MEM, ARM_OP_REG, ARM_REG_PC  # noqa: E402
from rom_modules import arm9  # noqa: E402

BASE = 0x2000000
CMD_COUNT = 721
READ_HALF, READ_WORD, JUMP, VAR_GET, VAR_PTR = 0x2038C30, 0x2038C48, 0x2038C10, 0x20394F0, 0x20394B8
LOAD_SCRIPTS = 0x2038F18    # LoadScriptsAndMessagesByMapId
ROMS = {"dp": "baserom_d_us.nds", "pe": "baserom_p_us.nds"}
# the commands story.py models (pret's HG/Platinum names, story.ALIAS4 maps them on): the id in D/P's table -> the layout
# its handler must have. The handlers are matched C in the decompilation's scrcmd.c with the same meaning.
PROVEN = {2: ("End", ""), 22: ("GoTo", "4"), 26: ("Call", "4"), 27: ("Return", ""), 28: ("GoToIf", "14"),
          29: ("CallIf", "14"), 30: ("SetFlag", "2"), 31: ("ClearFlag", "2"), 32: ("CheckFlag", "2"),
          17: ("CompareVarToValue", "v2"), 18: ("CompareVarToVar", "vv"), 38: ("AddVar", "va"), 39: ("SubVar", "va"),
          40: ("SetVar", "v2"), 41: ("CopyVar", "vv"), 42: ("SetOrCopyVar", "va"), 190: ("Warp", "22aa2")}


# handlers that read their arguments in overlay code (not followed): the layout the scripts need (all uses decode with it)
OVERLAY_READS = {565: "2vv"}


class Image:
    def __init__(self, game):
        rom = ROOT / "orig" / ROMS[game]
        self.img = arm9(rom.read_bytes())
        self.cs = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
        self.cs.detail = True
        self.cache = {}
        w = struct.unpack_from("<%dI" % (len(self.img) // 4), self.img)
        best, run = (0, 0), 0
        for k, x in enumerate(w + (0,)):
            if BASE <= x < 0x2200000 and x & 1:
                run += 1
            else:
                best, run = max(best, (run, k)), 0
        self.table = best[1] - CMD_COUNT    # the table is the end of the longest run of code addresses
        self.handlers = list(w[self.table:self.table + CMD_COUNT])

    def ins(self, a):
        if a not in self.cache:
            o = a - BASE
            self.cache[a] = next(self.cs.disasm(self.img[o:o + 4], a, 1), None) if 0 <= o < len(self.img) else None
        return self.cache[a]


def reg(i, op):
    n = i.reg_name(op.reg)
    return int(n[1:]) if n[0] == "r" and n[1:].isdigit() else None


def scan(im, entry, depth=0):
    """({the read sequences of the paths to a return}, writes the comparison result) of the code at entry, which gets the
    script context in r0."""
    paths, writes = set(), False
    stack, steps = [(entry, frozenset([0]), "", frozenset(), ())], 0
    while stack and steps < 4000:
        a, al, seq, vis, hist = stack.pop()
        steps += 1
        pend = -1
        while a not in vis:
            vis = vis | {a}
            i = im.ins(a)
            if i is None:
                break
            m, ops, nxt = i.mnemonic, i.operands, a + i.size
            hist = (hist + (i,))[-12:]
            if m == "bl":
                t = ops[0].imm
                if t in (VAR_GET, VAR_PTR) and pend == len(seq) - 1:
                    seq, pend = seq[:-1] + ("a" if t == VAR_GET else "v"), -1
                elif t in (READ_HALF, READ_WORD):
                    seq += "2" if t == READ_HALF else "4"
                    pend = len(seq) - 1 if t == READ_HALF else -1
                else:
                    pend = -1
                    if 0 in al and depth < 3 and BASE <= t < 0x2100000 and t != JUMP:
                        sub, w = scan(im, t, depth + 1)
                        writes |= w
                        seq += max(sub, key=len) if sub else ""
                al = al - {0, 1, 2, 3}
            elif m in ("adds", "add", "mov", "movs") and len(ops) >= 2 and ops[0].type == ARM_OP_REG and \
                    ops[1].type == ARM_OP_REG and (len(ops) == 2 or ops[2].type == ARM_OP_IMM and ops[2].imm == 0):
                d, s = reg(i, ops[0]), reg(i, ops[1])
                if d is not None and s is not None:
                    al = al | {d} if s in al else al - {d}
            elif ops and ops[0].type == ARM_OP_REG and m in (
                    "adds", "movs", "ldr", "ldrb", "ldrh", "mov", "add", "subs", "sub", "lsls", "lsrs", "asrs", "ands",
                    "orrs", "eors", "mvns", "negs", "muls", "sbcs", "adcs") and reg(i, ops[0]) is not None:
                al = al - {reg(i, ops[0])}
            if m in ("str", "strb") and len(ops) == 2 and ops[1].type == ARM_OP_MEM:
                bn = i.reg_name(ops[1].mem.base)
                b = int(bn[1:]) if bn[0] == "r" and bn[1:].isdigit() else None
                if b in al and m == "strb" and ops[1].mem.disp == 2:
                    writes = True
                if b in al and m == "str" and ops[1].mem.disp == 8 and any(
                        h.mnemonic == "adds" and h.operands[-1].type == ARM_OP_IMM and h.operands[-1].imm == 1 and
                        h.reg_name(h.operands[0].reg) == i.reg_name(ops[0].reg) for h in hist[:-1]):
                    seq += "1"
            if (m == "pop" and any(o.reg == ARM_REG_PC for o in ops)) or m == "bx":
                paths.add(seq)
                break
            if m == "b":
                a = ops[0].imm
                continue
            if m.startswith("b") and m not in ("bl", "blx", "bic", "bics", "bx") and ops and ops[0].type == ARM_OP_IMM:
                stack.append((ops[0].imm, al, seq, vis, hist))
            a = nxt
    return paths, writes


def layouts(game):
    """([layout string per command], [ids of the commands that write the comparison result])."""
    im = Image(game)
    lays, reg_ids = [], []
    for k, h in enumerate(im.handlers):
        paths, writes = scan(im, h & ~1) if h & 1 else (set(), False)
        lays.append(OVERLAY_READS.get(k) or (max(paths, key=len) if paths else ""))
        if writes:
            reg_ids.append(k)
    return lays, reg_ids


def global_ranges(game):
    """[(first id, last id, scr_seq file)] highest first: the ids from 2000 on, run through LoadScriptsAndMessagesByMapId
    (the id is the third argument; the file the script call's third argument)."""
    im = Image(game)
    m32 = 0xFFFFFFFF

    def run(id_):
        r, calls, a, fl, n = [0] * 16, [], LOAD_SCRIPTS, None, 0
        r[2] = id_
        while n < 400:
            n += 1
            i = im.ins(a)
            m, o, nx = i.mnemonic, i.operands, a + i.size

            def val(op):
                return r[reg(i, op)] if op.type == ARM_OP_REG else op.imm
            if m == "bl":
                calls.append(r[2])
            elif m == "ldr" and o[1].type == ARM_OP_MEM and o[1].mem.base == ARM_REG_PC:
                r[reg(i, o[0])] = struct.unpack_from("<I", im.img, ((a + 4) & ~3) + o[1].mem.disp - BASE)[0]
            elif m in ("movs", "mov"):
                r[reg(i, o[0])] = val(o[1]) & m32
            elif m in ("adds", "add"):
                r[reg(i, o[0])] = ((r[reg(i, o[0])] if len(o) == 2 else val(o[1])) + val(o[-1])) & m32
            elif m in ("subs", "sub"):
                r[reg(i, o[0])] = ((r[reg(i, o[0])] if len(o) == 2 else val(o[1])) - val(o[-1])) & m32
            elif m == "lsls":
                r[reg(i, o[0])] = (val(o[1]) << val(o[-1])) & m32 if len(o) == 3 else (r[reg(i, o[0])] << val(o[1])) & m32
            elif m == "lsrs":
                r[reg(i, o[0])] = val(o[1]) >> val(o[-1]) if len(o) == 3 else r[reg(i, o[0])] >> val(o[1])
            elif m == "cmp":
                fl = (val(o[0]), val(o[1]))
            elif m == "b":
                a = o[0].imm
                continue
            elif m in ("blo", "bhs", "bhi", "bls", "beq", "bne"):
                x, y = fl
                if {"blo": x < y, "bhs": x >= y, "bhi": x > y, "bls": x <= y, "beq": x == y, "bne": x != y}[m]:
                    a = o[0].imm
                    continue
            elif m in ("pop", "bx"):
                return calls, r[4]
            elif m not in ("push", "nop"):
                raise ValueError("unexpected %s at %x" % (m, a))
            a = nx
        raise ValueError("no end")
    rows, prev = [], None
    for x in range(2000, 0x10000):
        calls, r4 = run(x)
        key = (calls[-1], (x - r4) & 0xFFFF) if calls else None
        if key != prev:
            rows.append((x, key))
            prev = key
    # file and base of each range: the range starts where the key changes (the base is the start but for 3000-6999)
    out = [(s, k[1] if False else k[0]) for s, k in rows]
    return [(s, (out[i + 1][0] - 1) if i + 1 < len(out) else 0xFFFF, f) for i, (s, f) in enumerate(out)][::-1]


def load(game):
    """{layouts, reg, globals} of Diamond ('dp') or Pearl ('pe'), cached in build/story/."""
    cache = ROOT / "build" / "story" / ("arm_%s.json" % game)
    rom = ROOT / "orig" / ROMS[game]
    if cache.exists() and cache.stat().st_mtime > max(Path(__file__).stat().st_mtime, rom.stat().st_mtime):
        return json.loads(cache.read_text())
    lays, reg_ids = layouts(game)
    d = {"layouts": lays, "reg": reg_ids, "globals": global_ranges(game)}
    cache.parent.mkdir(parents=True, exist_ok=True)
    cache.write_text(json.dumps(d))
    return d


if __name__ == "__main__":
    d = load(sys.argv[1])
    print("%s: %d commands (%d write the comparison), %d global ranges" % (sys.argv[1], len(d["layouts"]), len(d["reg"]), len(d["globals"])))
