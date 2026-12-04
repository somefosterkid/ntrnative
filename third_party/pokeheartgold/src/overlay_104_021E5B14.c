#include "global.h"

#include "constants/heap.h"

#include "camera.h"
#include "gf_3d_render.h"
#include "heap.h"
#include "overlay_manager.h"
#include "overlay_104_ov104_app.h"

BOOL ov104_021E5B14(OverlayManager *man, s32 *state);

BOOL ov104_021E5B14(OverlayManager *man, s32 *state) {
    s32 sp4;
    OverlayManager *sp0;
    ov104_App *temp_r7;
    u8 temp_r0;
    u8 var_r4;
    ov104_Slot *temp_r6;

    sp0 = man;
    temp_r7 = OverlayManager_GetData(man);
    sp4 = 0;
    do {
        var_r4 = 0;
        temp_r6 = &temp_r7->slots[sp4];
loop_2:
        NNS_G3dFreeAnmObj(&temp_r7->allocator, temp_r6->animObjs[var_r4]);
        Heap_Free(temp_r6->animFiles[var_r4]);
        var_r4 += 1;
        if ((u32)var_r4 < 2U) {
            goto loop_2;
        }
        Heap_Free(temp_r6->resource);
        temp_r0 = sp4 + 1;
        sp4 = (s32)temp_r0;
    } while ((u32)temp_r0 < 3U);
    Camera_Delete(temp_r7->camera);
    OverlayManager_FreeData(sp0);
    GF3dRender_DeleteSimpleManager();
    Heap_Destroy(HEAP_ID_149);
    return 1;
}
