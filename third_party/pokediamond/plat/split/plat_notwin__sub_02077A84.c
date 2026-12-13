/* sub_02077A84: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "string_gf.h"

#include "../notwin/sub_02077A84.h"

void *sub_02077A84(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 sp0;
    UnkStruct_sub_02077A84 *temp_r0;

    sp0 = arg0;
    temp_r0 = Heap_Alloc(arg0, 0x50U);
    temp_r0->unk_00 = arg1;
    temp_r0->unk_04 = arg2;
    temp_r0->unk_0C = arg3;
    temp_r0->unk_14 = 0;
    temp_r0->unk_1C = 0xFFFF;
    temp_r0->unk_18 = String_Init(arg3 + 1, sp0);
    temp_r0->unk_44 = 0;
    temp_r0->unk_48 = 0;
    temp_r0->unk_10 = 0;
    temp_r0->unk_4C = arg4;
    temp_r0->unk_08 = 0;
    return temp_r0;
}
