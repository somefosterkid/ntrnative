/* PoffinBerrySelection_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bag.h"
#include "constants/heap.h"
#include "heap.h"
#include "nitro/mi/memory.h"
#include "overlay_manager.h"

#include "../notwin/sub_020889B0.h"

void *OverlayManager_GetField18(ApplicationManager *appMan);

s32 PoffinBerrySelection_Init(ApplicationManager *arg0) {
    UnkStruct_sub_020889B0 *temp_r0;
    UnkStruct_sub_020889B0_1 *temp_r5;

    temp_r5 = OverlayManager_GetField18(arg0);
    Heap_Create(HEAP_ID_MAIN, HEAP_ID_55, 0x4000U);
    temp_r0 = ApplicationManager_NewData(arg0, 0x24U, HEAP_ID_55);
    MI_CpuFill8(temp_r0, 0U, 0x24U);
    temp_r0->unk_00 = HEAP_ID_55;
    temp_r0->unk_10 = temp_r5;
    temp_r0->unk_0C = BagCursor_New(temp_r0->unk_00);
    if (temp_r5->unk_04 == 1) {
        temp_r0->unk_06 = (u16) (1 | (temp_r0->unk_06 & ~0xFF));
    }
    return 1;
}
