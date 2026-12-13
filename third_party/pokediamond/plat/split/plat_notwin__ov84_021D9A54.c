/* ov84_021D9A54: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov84_021D93C8.h"

void ov84_021D9A54(s32 arg0, s32 arg1) {
    UnkStruct_ov84_021D9A54 *temp_r0;

    temp_r0 = Heap_Alloc(0x4BU, 0x10U);
    if (temp_r0 != NULL) {
        temp_r0->unk_00 = arg0;
        temp_r0->unk_04 = arg1;
        temp_r0->unk_08 = 0;
        temp_r0->unk_0C = 0;
    }
}
