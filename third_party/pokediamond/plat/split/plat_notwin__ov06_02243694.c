/* BattleTower_Free: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "error_handling.h"
#include "heap.h"
#include "nitro/mi/memory.h"

#include "../notwin/ov06_022434D0.h"

void BattleTower_Free(UnkStruct_ov06_02243694 *arg0) {
    enum HeapID temp_r5;

    if (arg0 != NULL) {
        if (arg0->unk_00 != 0x12345678) {
            ErrorHandling_AssertFail();
        }
        temp_r5 = arg0->unk_04;
        MI_CpuFill8(arg0, 0U, 0x8CCU);
        Heap_Free(arg0);
        Heap_Destroy(temp_r5);
    }
}
