#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d_object.h"
#include "map_object.h"
#include "notwin/ov06_0224A6FC.h"
#include "notwin/ov06_0224B0D4.h"
#include "overworld_anim_manager.h"

void ov06_0224A6FC(OverworldAnimManager *animMan)
{
    DPFieldEffectMapObjAnimContext *ctx = OverworldAnimManager_GetFuncsContext(animMan);

    ctx->detached = TRUE;
    ctx->animObj->frame = 0;
}

int ov06_0224A710(OverworldAnimManager *animMan, void *context)
{
    DPFieldEffectAnimObject *animObj;
    MapObject *mapObj;
    VecFx32 pos, offset;
    DPFieldEffectMapObjAnimContext *ctx = context;
    const DPFieldEffectMapObjAnimUserData *userData = OverworldAnimManager_GetUserData(animMan);

    ctx->userData = *userData;
    animObj = FieldEffectManager_HeapAllocInit(ctx->userData.fieldEffMan, sizeof(DPFieldEffectAnimObject), TRUE, 0);
    ctx->animObj = animObj;

    ov05_021E5294(ctx->userData.fieldEffMan, &animObj->allocator);
    animObj->anmObj = NNS_G3dAllocAnmObj(&animObj->allocator, ctx->userData.resources->anim.anim, ctx->userData.resources->model.model);
    NNS_G3dAnmObjInit(animObj->anmObj, ctx->userData.resources->anim.anim, ctx->userData.resources->model.model, ctx->userData.resources->model.texture);
    Easy3DObject_Init(&animObj->obj, &ctx->userData.resources->model);
    NNS_G3dRenderObjAddAnmObj(&animObj->obj.renderObj, animObj->anmObj);

    ctx->localID = MapObject_GetLocalID(ctx->userData.mapObj);
    ctx->mapID = MapObject_GetMapHeaderID(ctx->userData.mapObj);

    mapObj = ctx->userData.mapObj;
    MapObject_GetPosPtr(mapObj, &pos);
    MapObject_GetSpriteJumpOffset(mapObj, &offset);

    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;

    OverworldAnimManager_SetPosition(animMan, &pos);
    Easy3DObject_SetPosition(&animObj->obj, pos.x, pos.y, pos.z);

    return TRUE;
}

void ov06_0224A7C8(OverworldAnimManager *animMan, void *context)
{
    DPFieldEffectMapObjAnimContext *ctx = context;
    DPFieldEffectAnimObject *animObj = ctx->animObj;

    NNS_G3dFreeAnmObj(&animObj->allocator, animObj->anmObj);
    FieldEffectManager_HeapFree(animObj);
}

void ov06_0224A7DC(OverworldAnimManager *animMan, void *context)
{
    VecFx32 pos, offset;
    DPFieldEffectMapObjAnimContext *ctx = context;
    DPFieldEffectAnimObject *animObj = ctx->animObj;
    MapObject *mapObj = ctx->userData.mapObj;

    if (ctx->detached == FALSE) {
        if (sub_02062764(mapObj, ctx->localID, ctx->mapID) == FALSE) {
            FieldEffectManager_FinishAnimManager(animMan);
            return;
        }
    } else {
        fx32 numFrame = NNS_G3dAnmObjGetNumFrame(animObj->anmObj);

        animObj->frame += FX32_ONE;

        if (animObj->frame > numFrame) {
            FieldEffectManager_FinishAnimManager(animMan);
            return;
        }

        animObj->anmObj->frame = animObj->frame;
    }

    if (ctx->detached == FALSE) {
        MapObject_GetPosPtr(mapObj, &pos);
        MapObject_GetSpriteJumpOffset(mapObj, &offset);

        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;

        OverworldAnimManager_SetPosition(animMan, &pos);
        Easy3DObject_SetPosition(&animObj->obj, pos.x, pos.y, pos.z);
    }
}

void ov06_0224A870(OverworldAnimManager *animMan, void *context)
{
    DPFieldEffectMapObjAnimContext *ctx = context;
    Easy3DObject_Draw(&ctx->animObj->obj);
}
