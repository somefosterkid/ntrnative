#include "global.h"

#include "constants/heap.h"

#include "camera.h"
#include "gf_3d_render.h"
#include "heap.h"
#include "overlay_manager.h"
#include "overlay_105_unk_struct_ov105_021e5900.h"

BOOL ov105_021E5B14(OverlayManager *man, s32 *state);

BOOL ov105_021E5B14(OverlayManager *man, s32 *state) {
    UnkStruct_ov105_021E5900 *data;
    UnkStruct_ov105_Model *model;
    u8 i;

    data = OverlayManager_GetData(man);
    model = &data->models[0];
    for (i = 0; i < 4; i++) {
        NNS_G3dFreeAnmObj(&data->allocator, model->animObjs[i]);
        Heap_Free(model->animFiles[i]);
    }
    Heap_Free(model->header);
    Camera_Delete(data->camera);
    OverlayManager_FreeData(man);
    GF3dRender_DeleteSimpleManager();
    Heap_Destroy(HEAP_ID_151);
    return 1;
}
