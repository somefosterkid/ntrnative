#include "../notwin/ov84_end_credits.h"
#include "easy3d.h"
#include "graphics.h"
#include "heap.h"

extern const u16 ov84_021DA648[];

void ov84_021D7BC8(DpEndCreditsApp *app)
{
    DpEndCreditsModel *model = &app->model;
    void *anim;
    u32 size;

    app->model.resource = LoadMemberFromNARC_OutFileSize(127, 1, FALSE, 75, FALSE, &size);
    DC_FlushRange(app->model.resource, size);

    if (app->model.resource == NULL) {
        return;
    }

    model->scale.x = FX32_ONE;
    model->scale.y = FX32_ONE;
    model->scale.z = FX32_ONE;
    model->position.x = 0;
    model->position.y = -0x72000;
    model->position.z = 0;
    model->rotation[0] = 0;
    model->rotation[1] = 0xA50;
    model->rotation[2] = 0x50;
    model->mdlSet = NNS_G3dGetMdlSet(model->resource);
    model->mdl = DP_G3D_FIRST_MDL(model->mdlSet);
    model->tex = NNS_G3dGetTex(model->resource);
    Easy3D_UploadTextureToVRam(model->tex);
    Easy3D_BindTextureToResource(model->resource, model->tex);
    NNS_G3dRenderObjInit(&model->renderObj, model->mdl);

    model->animResource = LoadMemberFromNARC_OutFileSize(127, 3, FALSE, 75, FALSE, &size);

    if (model->animResource == NULL) {
        return;
    }

    DC_FlushRange(model->animResource, size);
    HeapExp_FndInitAllocator(&model->allocator, 75, 32);
    anim = NNS_G3dGetAnmByIdx(model->animResource, 0);
    model->anmObj = NNS_G3dAllocAnmObj(&model->allocator, anim, model->mdl);
    NNS_G3dAnmObjInit(model->anmObj, anim, model->mdl, model->tex);
    NNS_G3dRenderObjAddAnmObj(&model->renderObj, model->anmObj);
    model->frame = 0;
    model->numFrames = NNS_G3dAnmObjGetNumFrame(model->anmObj);
}

void ov84_021D7CD4(DpEndCreditsApp *app)
{
    DpEndCreditsModel *model = &app->model;

    if (model->animResource != NULL) {
        NNS_G3dFreeAnmObj(&model->allocator, model->anmObj);
        Heap_Free(model->animResource);
    }

    if (model->resource != NULL) {
        Heap_Free(model->resource);
    }
}

void ov84_021D7CFC(DpEndCreditsApp *app)
{
    MtxFx33 rot, tmp;
    DpEndCreditsModel *model;

    G3X_ResetMtxStack();
    NNS_G3dGePushMtx();
    Camera_ComputeViewMatrix();

    model = &app->model;
    MTX_Identity33(&rot);
    MTX_RotX33(&tmp, FX_SinIdx(model->rotation[0]), FX_CosIdx(model->rotation[0]));
    MTX_Concat33(&tmp, &rot, &rot);
    MTX_RotY33(&tmp, FX_SinIdx(model->rotation[1]), FX_CosIdx(model->rotation[1]));
    MTX_Concat33(&tmp, &rot, &rot);
    MTX_RotZ33(&tmp, FX_SinIdx(model->rotation[2]), FX_CosIdx(model->rotation[2]));
    MTX_Concat33(&tmp, &rot, &rot);

    model->frame += FX32_HALF;
    if (model->frame >= model->numFrames) {
        model->frame -= model->numFrames;
    }

    model->anmObj->frame = model->frame;
    Easy3D_DrawRenderObj(&model->renderObj, &model->position, &rot, &model->scale);
    NNS_G3dGePopMtx(1);
    G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_W);
}

void ov84_021D7DF4(DpEndCreditsApp *app, int scene)
{
    DpEndCreditsModel *model = &app->model;
    u32 size;

    if (app->model.resource != NULL) {
        Heap_Free(app->model.resource);
    }

    model->resource = LoadMemberFromNARC_OutFileSize(127, ov84_021DA648[scene], FALSE, 75, FALSE, &size);

    if (model->resource != NULL) {
        DC_FlushRange(model->resource, size);
        model->scale.x = FX32_ONE;
        model->scale.y = FX32_ONE;
        model->scale.z = FX32_ONE;
        model->position.x = 0;
        model->position.y = -0x72000;
        model->position.z = 0;
        model->rotation[0] = 0;
        model->rotation[1] = 0xA50;
        model->rotation[2] = 0x50;
        model->mdlSet = NNS_G3dGetMdlSet(model->resource);
        model->mdl = DP_G3D_FIRST_MDL(model->mdlSet);
        model->tex = NNS_G3dGetTex(model->resource);
        Easy3D_UploadTextureToVRam(model->tex);
        Easy3D_BindTextureToResource(model->resource, model->tex);
        NNS_G3dRenderObjInit(&model->renderObj, model->mdl);
    }

    if (model->animResource != NULL) {
        void *anim = NNS_G3dGetAnmByIdx(model->animResource, 0);

        NNS_G3dAnmObjInit(model->anmObj, anim, model->mdl, model->tex);
        NNS_G3dRenderObjAddAnmObj(&model->renderObj, model->anmObj);
        model->frame = 0;
        model->numFrames = NNS_G3dAnmObjGetNumFrame(model->anmObj);
    }
}
