/* ov55_021D77AC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "heap.h"
#include "overlay_manager.h"

void *OverlayManager_GetData(ApplicationManager *appMan);

s32 ov55_021D778C(void);
s32 ov55_021D7A38(void *);

s32 ov55_021D77AC(ApplicationManager *arg0) {
    void *temp_r4;

    temp_r4 = OverlayManager_GetData(arg0);
    ov55_021D778C();
    ov55_021D7A38(temp_r4);
    ApplicationManager_FreeData(arg0);
    Heap_Destroy(HEAP_ID_52);
    return 1;
}
