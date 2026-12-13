#!/usr/bin/env python3
"""Diamond/Pearl: a drafted piece asks for its struct's memory by the DS size (`Heap_Alloc(4U, 0x8C0U)`, no struct to take
sizeof from). With 8-byte pointers the struct is up to twice as big, and what lies after it in the heap is overwritten.
Every heap has twice its DS size in the port (HEAP_HOST_SIZE), so the pieces without a Platinum twin get twice the literal
they ask for, and the clear of the same memory follows it. tools/pokedp_gen.py calls apply() on the generated tree.
A library's work memory inside a piece's struct (LIBRARY) gets the PC library's size.

    python3 tools/pokedp_allocs.py --check WORK      # what is doubled there, and the literal clears that are left (a look by hand)"""
import glob, os, re, sys

NUM = r'(0[xX][0-9A-Fa-f]+|\d+)([uU]?)'
ALLOC = re.compile(r'\b(Heap_Alloc|Heap_AllocAtEnd|AllocFromHeap|AllocFromHeapAtEnd|FieldEffectManager_HeapAllocInit|'
                   r'ApplicationManager_NewData|OverlayManager_CreateAndGetData|SysTask_StartAndAllocateParam)'
                   r'(\([\w>.-]+, )' + NUM + r'(?=[,)])')
CLEAR = re.compile(r'\b(?:(memset|MI_CpuFill\w+)\((\w+), 0[uU]?, |(MIi_CpuClear\w*)\(0[uU]?, (\w+), |(MI_CpuClear\w*)\((\w+), )'
                   + NUM + r'(?=\);)')
# the clears of a block that another piece allocates (piece, its literal)
ELSEWHERE = {('ov73_021D7640', 0x15E8), ('sub_02088A78', 0x24)}

# (a piece of wireless_manager.c has the struct in it: GetHeapSize made the memory too small for what WM_Initialize clears)
LIBRARY = {'nitroManagerBuffer[3840]': 'nitroManagerBuffer[WM_SYSTEM_BUF_SIZE]'}


def library(text):
    for ds, pc in LIBRARY.items():
        text = text.replace(ds, pc)
    return text


def double(text, piece=''):
    """(text, literals doubled, the clears left alone)"""
    sizes, n, left = set(), 0, []

    def alloc(m):
        nonlocal n
        n += 1
        sizes.add(int(m.group(3), 0))
        return '%s%s%s%s * 2' % m.groups()

    def clear(m):
        nonlocal n
        size = int(m.group(7), 0)
        if size in sizes or (piece, size) in ELSEWHERE:
            n += 1
            return m.group(0) + ' * 2'
        left.append(m.group(0))
        return m.group(0)
    text = ALLOC.sub(alloc, text)
    return CLEAR.sub(clear, text), n, left


def apply(work, write=True):
    total, left = 0, []
    for path in sorted(glob.glob(os.path.join(work, 'plat/split/*.c'))):
        text = open(path, encoding='latin-1').read()
        piece = os.path.basename(path)[:-2]
        new, n, rest = library(text), 0, []
        if 'notwin' in piece:
            new, n, rest = double(new, piece.split('__')[-1])
        left += [(piece, x) for x in rest]
        total += n
        if new != text and write:
            with open(path, 'w', encoding='latin-1') as f:
                f.write(new)
    return total, left


if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if not x.startswith('-')]
    if '--check' not in sys.argv or not a:
        sys.exit(__doc__)
    total, left = apply(a[0], write=False)
    for r in left:
        print('%s: %s)' % r)
    print('pokedp_allocs: %d literals to double, %d clears of something else' % (total, len(left)))
