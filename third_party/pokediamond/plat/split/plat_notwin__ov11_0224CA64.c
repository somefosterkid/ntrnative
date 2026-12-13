/* ov11_0224CA64: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "nitro/mi/memory.h"

#include "../notwin/ov11_0224CA64.h"

void *ov11_0224CA64(s32 arg0, UnkStruct_ov11_0224CA64_1 *arg1) {
    UnkStruct_ov11_0224CA64 *temp_r0;

    temp_r0 = Heap_Alloc(5U, 0x1A4U);
    MIi_CpuClearFast(0U, temp_r0, 0x1A4U);
    temp_r0->unk_194 = (u8) arg1->unk_00;
    temp_r0->unk_195 = (u8) arg1->unk_01;
    return temp_r0;
}
