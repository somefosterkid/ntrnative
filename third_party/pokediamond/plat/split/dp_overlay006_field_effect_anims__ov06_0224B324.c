#include <nitro.h>

#include "overlay005/field_effect_manager.h"

#include "easy3d_object.h"
#include "notwin/ov06_0224B0D4.h"
#include "overworld_anim_manager.h"

void ov06_0224A668(DPFieldEffectAnimResources *resources);

DPFieldEffectModelResources *ov06_0224AE10(FieldEffectManager *fieldEffMan);

void ov06_0224AEC0(SysTask *task, void *param);

void ov06_0224B0D4(DPFieldEffectAnimResources *resources);

void ov06_0224B274(DPFieldEffectAnimResources *resources);

int ov06_0224B324(OverworldAnimManager *animMan, void *context)
{
    DPFieldEffectAnimObject *animObj;
    VecFx32 pos;
    DPFieldEffectAnimContext *ctx = context;
    const DPFieldEffectAnimUserData *userData = OverworldAnimManager_GetUserData(animMan);

    ctx->userData = *userData;
    animObj = FieldEffectManager_HeapAllocInit(ctx->userData.resources->fieldEffMan, sizeof(DPFieldEffectAnimObject), TRUE, 0);
    ctx->animObj = animObj;

    ov05_021E5294(ctx->userData.fieldEffMan, &animObj->allocator);
    animObj->anmObj = NNS_G3dAllocAnmObj(&animObj->allocator, ctx->userData.resources->anim.anim, ctx->userData.resources->model.model);
    NNS_G3dAnmObjInit(animObj->anmObj, ctx->userData.resources->anim.anim, ctx->userData.resources->model.model, ctx->userData.resources->model.texture);
    Easy3DObject_Init(&animObj->obj, &ctx->userData.resources->model);
    NNS_G3dRenderObjAddAnmObj(&animObj->obj.renderObj, animObj->anmObj);

    OverworldAnimManager_GetPosition(animMan, &pos);
    Easy3DObject_SetPosition(&animObj->obj, pos.x, pos.y, pos.z);

    return TRUE;
}

void ov06_0224B39C(OverworldAnimManager *animMan, void *context)
{
    DPFieldEffectAnimContext *ctx = context;
    DPFieldEffectAnimObject *animObj = ctx->animObj;

    NNS_G3dFreeAnmObj(&animObj->allocator, animObj->anmObj);
    FieldEffectManager_HeapFree(animObj);
}

void ov06_0224B3B0(OverworldAnimManager *animMan, void *context)
{
    DPFieldEffectAnimContext *ctx = context;
    DPFieldEffectAnimObject *animObj = ctx->animObj;
    fx32 numFrame = NNS_G3dAnmObjGetNumFrame(animObj->anmObj);

    animObj->frame += FX32_ONE;

    if (animObj->frame > numFrame) {
        FieldEffectManager_FinishAnimManager(animMan);
        return;
    }

    animObj->anmObj->frame = animObj->frame;
}

void ov06_0224B3D8(OverworldAnimManager *animMan, void *context)
{
    DPFieldEffectAnimContext *ctx = context;

    Easy3DObject_Draw(&ctx->animObj->obj);
}

void ov06_0224CE5C(DPFieldEffectMultiModelResources *resources);
