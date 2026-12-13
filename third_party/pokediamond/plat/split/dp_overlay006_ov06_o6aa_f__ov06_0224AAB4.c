#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d.h"
#include "map_object.h"
#include "notwin/ov06_0224A6FC.h"
#include "notwin/ov06_0224B0D4.h"
#include "overworld_anim_manager.h"

extern const VecFx32 ov06_02251B40;
extern const MtxFx33 ov06_02251BB8;
extern const VecFx32 ov06_02251B4C;
extern const MtxFx33 ov06_02251B94;

void ov06_0224A8A8(DPFieldEffectSingleModelResources *resources);

int ov06_0224A918(OverworldAnimManager *animMan, void *context);

void ov06_0224A948(OverworldAnimManager *animMan, void *context);

void ov06_0224A9A0(OverworldAnimManager *animMan, void *context);

int ov06_0224AA84(OverworldAnimManager *animMan, void *context);

void ov06_0224AAB4(OverworldAnimManager *animMan, void *context)
{
    VecFx32 pos, offset;
    DPFieldEffectMapObjModelContext *ctx = context;
    MapObject *mapObj = ctx->userData.mapObj;

    if (sub_02062764(mapObj, ctx->localID, ctx->mapID) == FALSE) {
        FieldEffectManager_FinishAnimManager(animMan);
        return;
    }

    MapObject_GetPosPtr(mapObj, &pos);
    MapObject_GetSpriteJumpOffset(mapObj, &offset);

    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;

    OverworldAnimManager_SetPosition(animMan, &pos);
}

void ov06_0224AB0C(OverworldAnimManager *animMan, void *context)
{
    VecFx32 pos;
    DPFieldEffectMapObjModelContext *ctx = context;
    VecFx32 scale = ov06_02251B4C;
    MtxFx33 rot = ov06_02251B94;

    OverworldAnimManager_GetPosition(animMan, &pos);
    Easy3D_DrawRenderObj(&ctx->userData.resources->renderObj, &pos, &rot, &scale);
}

void ov06_0224AB80(DPFieldEffectSingleModelResources *resources);
