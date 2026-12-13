/* AreaDataManager_Alloc: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov05_021F4978.h"

void *AreaDataManager_Alloc(s32 arg0, s32 arg1) {
    UnkStruct_ov05_021F4978 *temp_r4;

    temp_r4 = Heap_Alloc(4U, 0x8C0U);
    temp_r4->unk_8B8 = Heap_AllocAtEnd(4U, 0x10U);
    temp_r4->unk_8B8->unk_00 = arg0;
    temp_r4->unk_8B8->unk_04 = arg1;
    temp_r4->unk_8B8->unk_0C = 0;
    return temp_r4;
}
