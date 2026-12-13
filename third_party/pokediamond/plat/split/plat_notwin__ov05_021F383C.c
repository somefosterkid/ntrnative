/* ov05_021F383C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov05_021F37E0.h"

void ov05_021F383C(UnkStruct_ov05_021F383C *arg0) {
    Heap_Free(arg0->unk_5C);
    memset(arg0, 0, 0x60U);
}
