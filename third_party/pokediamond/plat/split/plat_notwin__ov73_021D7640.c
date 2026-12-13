/* ov73_021D7640: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "heap.h"
#include "nitro/mi/memory.h"
#include "overlay_manager.h"
#include "system.h"
#include "vram_transfer.h"

#include "../notwin/ov73_021D74F0.h"

void *OverlayManager_GetField18(ApplicationManager *appMan);
void *OverlayManager_GetData(ApplicationManager *appMan);

s32 ov73_021D8E90(void);

s32 ov73_021D7640(ApplicationManager *arg0) {
    enum HeapID *temp_r7;
    enum HeapID temp_r4;
    UnkStruct_ov73_021D7640 *temp_r6;

    temp_r6 = OverlayManager_GetField18(arg0);
    temp_r7 = OverlayManager_GetData(arg0);
    temp_r4 = *temp_r7;
    ov73_021D8E90();
    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    VramTransfer_Free();
    MI_CpuFill8(temp_r7, 0U, 0x15E8U);
    ApplicationManager_FreeData(arg0);
    temp_r6->unk_18 = 0;
    Heap_Destroy(temp_r4);
    return 1;
}
