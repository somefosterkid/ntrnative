#include <nitro.h>
#include <nnsys.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d_object.h"
#include "overworld_anim_manager.h"

typedef struct UnkStruct_ov05_021E5D50_1 {
    NNSG3dAnmObj *anmObj;
    NNSFndAllocator allocator;
    fx32 frame;
    Easy3DObject obj;
} UnkStruct_ov05_021E5D50_1;

typedef struct UnkStruct_ov05_021E5D50 {
    UnkStruct_ov05_021E5D50_1 *unk_00;
} UnkStruct_ov05_021E5D50;

void ov05_021E5DC8(OverworldAnimManager *animMan, void *context)
{
    UnkStruct_ov05_021E5D50_1 *v0 = ((UnkStruct_ov05_021E5D50 *)context)->unk_00;

    NNS_G3dFreeAnmObj(&v0->allocator, v0->anmObj);
    FieldEffectManager_HeapFree(v0);
}

void ov05_021E5DDC(OverworldAnimManager *animMan, void *context)
{
    UnkStruct_ov05_021E5D50_1 *v0 = ((UnkStruct_ov05_021E5D50 *)context)->unk_00;
    fx32 numFrame = ((NNSG3dResAnmCommon *)v0->anmObj->resAnm)->numFrame * FX32_ONE;

    v0->frame += FX32_ONE;

    if (v0->frame > numFrame) {
        FieldEffectManager_FinishAnimManager(animMan);
        return;
    }

    v0->anmObj->frame = v0->frame;
}

void ov05_021E5E04(OverworldAnimManager *animMan, void *context)
{
    Easy3DObject_Draw(&((UnkStruct_ov05_021E5D50 *)context)->unk_00->obj);
}
