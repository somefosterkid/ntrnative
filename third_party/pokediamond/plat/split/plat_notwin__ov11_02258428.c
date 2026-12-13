/* BattleSubscreen_Alloc: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "nitro/mi/memory.h"

#include "../notwin/ov11_02258428.h"

void *BattleSubscreen_Alloc(void) {
    UnkStruct_ov11_02258428 *temp_r0;

    temp_r0 = Heap_Alloc(5U, 0x700U);
    MI_CpuFill8(temp_r0, 0U, 0x700U);
    temp_r0->unk_69F = -1;
    return temp_r0;
}
