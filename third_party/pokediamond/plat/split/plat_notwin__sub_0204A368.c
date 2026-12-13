/* sub_0204A368: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/unk_0204A368.h"

s32 TerrainAttributes_Load(s32, void *, s32);

void sub_0204A368(UnkStruct_sub_0204A368 *arg0, s32 arg1) {
    if (arg0->unk_54 == NULL) {
        arg0->unk_54 = Heap_Alloc(0xBU, 0x80E2U);
        TerrainAttributes_Load(arg0->unk_28, arg0->unk_54, arg1);
    }
}
