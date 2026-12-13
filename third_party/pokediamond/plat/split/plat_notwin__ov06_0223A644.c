/* ov06_0223A644: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov06_0223A644.h"

void *ov06_0223A644(u32 arg0) {
    UnkStruct_ov06_0223A644 *temp_r0;

    temp_r0 = Heap_Alloc(arg0, 0x24U);
    memset(temp_r0, 0, 0x24U);
    temp_r0->unk_1C = 3;
    return temp_r0;
}
