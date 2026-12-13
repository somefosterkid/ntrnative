/* PoffinBerrySelection_Exit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "heap.h"
#include "nitro/mi/memory.h"
#include "overlay_manager.h"

#include "../notwin/sub_02088A78.h"

void *OverlayManager_GetField18(ApplicationManager *appMan);
void *OverlayManager_GetData(ApplicationManager *appMan);

s32 PoffinBerrySelection_Exit(ApplicationManager *arg0) {
    enum HeapID temp_r6;
    UnkStruct_sub_02088A78 *temp_r4;

    temp_r4 = OverlayManager_GetData(arg0);
    OverlayManager_GetField18(arg0);
    temp_r6 = temp_r4->unk_00;
    Heap_Free(temp_r4->unk_0C);
    MI_CpuFill8(temp_r4, 0U, 0x24U);
    ApplicationManager_FreeData(arg0);
    Heap_Destroy(temp_r6);
    return 1;
}
