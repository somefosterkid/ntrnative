#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d.h"
#include "map_object.h"
#include "notwin/ov06_0224A06C.h"
#include "notwin/ov06_0224B0D4.h"
#include "overworld_anim_manager.h"

extern const u32 ov06_02251A74[DP_FIELD_EFFECT_GFXID_MODEL_COUNT];
extern const OverworldAnimManagerFuncs ov06_02251A60;
extern const VecFx32 ov06_02251A54;
extern const MtxFx33 ov06_02251A8C;

void ov06_0224A06C(DPFieldEffectGfxIDModelResources *resources)
{
    int i;

    for (i = 0; i < DP_FIELD_EFFECT_GFXID_MODEL_COUNT; i++) {
        ov05_021E51EC(resources->fieldEffMan, ov06_02251A74[i], FALSE, &resources->renderObjs[i], &resources->models[i], &resources->modelData[i]);
    }
}

void ov06_0224A0B4(DPFieldEffectGfxIDModelResources *resources)
{
    int i;

    for (i = 0; i < DP_FIELD_EFFECT_GFXID_MODEL_COUNT; i++) {
        FieldEffectManager_HeapFree(resources->modelData[i]);
    }
}

NNSG3dRenderObj ov06_0224A0D0(const DPFieldEffectGfxIDModelResources *resources, int modelIndex)
{
    return resources->renderObjs[modelIndex];
}

int ov06_0224A0F0(int graphicsID)
{
    switch (graphicsID) {
    case 0x5B:
        return 0;
    case 0x5C:
        return 1;
    case 0x5D:
        return 2;
    case 0x5E:
        return 3;
    case 0x5F:
        return 4;
    case 0x60:
        return 5;
    }

    GF_ASSERT(FALSE);
    return 0;
}

void ov06_0224A130(MapObject *mapObj)
{
    DPFieldEffectGfxIDModelUserData userData;
    FieldEffectManager *fieldEffMan = MapObject_GetFieldEffectManager(mapObj);
    DPFieldEffectGfxIDModelResources *resources = FieldEffectManager_GetRendererContext(fieldEffMan, 12);

    userData.modelIndex = ov06_0224A0F0(MapObject_GetGraphicsID(mapObj));
    userData.renderObj = ov06_0224A0D0(resources, userData.modelIndex);
    VecFx32 pos = { 0, 0, 0 };
    userData.fieldEffMan = fieldEffMan;
    userData.mapObj = mapObj;

    FieldEffectManager_InitAnimManager(fieldEffMan, &ov06_02251A60, &pos, 0, &userData, MapObject_CalculateTaskPriority(mapObj, 2));
}

int ov06_0224A19C(OverworldAnimManager *animMan, void *context)
{
    DPFieldEffectGfxIDModelContext *ctx = context;
    const DPFieldEffectGfxIDModelUserData *userData = OverworldAnimManager_GetUserData(animMan);

    ctx->userData = *userData;
    ctx->localID = MapObject_GetLocalID(ctx->userData.mapObj);

    if (sub_02062E94(ctx->userData.mapObj) == TRUE) {
        ctx->mapID = sub_02062C18(ctx->userData.mapObj);
    } else {
        ctx->mapID = MapObject_GetMapHeaderID(ctx->userData.mapObj);
    }

    return TRUE;
}

void ov06_0224A1D8(OverworldAnimManager *animMan, void *context)
{
}

void ov06_0224A1DC(OverworldAnimManager *animMan, void *context)
{
    VecFx32 pos, offset;
    DPFieldEffectGfxIDModelContext *ctx = context;
    MapObject *mapObj = ctx->userData.mapObj;

    if (sub_02062764(mapObj, ctx->localID, ctx->mapID) == FALSE) {
        FieldEffectManager_FinishAnimManager(animMan);
        return;
    }

    MapObject_GetPosPtr(mapObj, &pos);
    MapObject_GetSpriteJumpOffset(mapObj, &offset);

    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z - FX32_CONST(2);

    OverworldAnimManager_SetPosition(animMan, &pos);
}

void ov06_0224A238(OverworldAnimManager *animMan, void *context)
{
    VecFx32 pos;
    DPFieldEffectGfxIDModelContext *ctx = context;
    VecFx32 scale = ov06_02251A54;
    MtxFx33 rot = ov06_02251A8C;

    OverworldAnimManager_GetPosition(animMan, &pos);
    Easy3D_DrawRenderObj(&ctx->userData.renderObj, &pos, &rot, &scale);
}
