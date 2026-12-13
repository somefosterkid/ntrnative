#include "cutscenes/trade_sequence/3d_scene.h"

#include <nitro.h>
#include <string.h>

#include "camera.h"
#include "easy3d.h"
#include "gfx_box_test.h"
#include "graphics.h"
#include "heap.h"
#include "inlines.h"
#include "narc.h"

static void inline inline_Trade3DModel_BuildRotationMatrix(MtxFx33 *matrix, const VecFx16 *rotation);
void Trade3DModel_Render(Trade3DModel *tradeModel);
void Trade3DModel_Init(Trade3DModel *tradeModel);
void Trade3DModel_Unload(Trade3DModel *tradeModel);
void Trade3DScene_InitCamera(Trade3DScene *tradeScene, fx32 targetX, fx32 targetY, fx32 targetZ);
void Trade3DScene_DestroyCamera(Trade3DScene *tradeScene);

Trade3DScene *Trade3DScene_New(u32 modelCount, fx32 targetX, fx32 targetY, fx32 targetZ)
{
    Trade3DScene *tradeScene = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE_PHASE, sizeof(Trade3DScene));

    if (tradeScene) {
        Trade3DScene_InitCamera(tradeScene, targetX, targetY, targetZ);

        tradeScene->models = Heap_Alloc(HEAP_ID_TRADE_SEQUENCE_PHASE, sizeof(Trade3DModel) * modelCount);
        tradeScene->modelCount = modelCount;

        for (int i = 0; i < modelCount; i++) {
            Trade3DModel_Init(&tradeScene->models[i]);
        }
    }

    return tradeScene;
}

void Trade3DScene_Free(Trade3DScene *tradeScene)
{
    for (int i = 0; i < tradeScene->modelCount; i++) {
        Trade3DModel_Unload(&(tradeScene->models[i]));
    }

    Heap_Free(tradeScene->models);
    Trade3DScene_DestroyCamera(tradeScene);
    Heap_Free(tradeScene);
}

void Trade3DScene_Render(Trade3DScene *tradeScene)
{
    NNS_G3dGePushMtx();
    Camera_ComputeViewMatrix();

    for (int i = 0; i < tradeScene->modelCount; i++) {
        if (tradeScene->models[i].enabled) {
            Trade3DModel_Render(&(tradeScene->models[i]));
        }
    }

    NNS_G3dGePopMtx(1);
}

static void inline inline_Trade3DModel_BuildRotationMatrix(MtxFx33 *matrix, const VecFx16 *rotation)
{
    MtxFx33 tempMatrix;

    MTX_Identity33(matrix);
    MTX_RotX33(&tempMatrix, FX_SinIdx((u16)(rotation->x)), FX_CosIdx((u16)(rotation->x)));
    MTX_Concat33(&tempMatrix, matrix, matrix);
    MTX_RotY33(&tempMatrix, FX_SinIdx((u16)(rotation->y)), FX_CosIdx((u16)(rotation->y)));
    MTX_Concat33(&tempMatrix, matrix, matrix);
    MTX_RotZ33(&tempMatrix, FX_SinIdx((u16)(rotation->z)), FX_CosIdx((u16)(rotation->z)));
    MTX_Concat33(&tempMatrix, matrix, matrix);
}

void Trade3DModel_Render(Trade3DModel *tradeModel)
{
    MtxFx33 mtxFx;

    inline_Trade3DModel_BuildRotationMatrix(&mtxFx, &(tradeModel->rotation));

    if (tradeModel->alpha != 31) {
        NNS_G3dGlbPolygonAttr(0, 0, 0, 0, tradeModel->alpha, 0);
    }

    Easy3D_DrawRenderObj(&tradeModel->renderObj, &tradeModel->position, &mtxFx, &tradeModel->scale);
}

void Trade3DModel_Init(Trade3DModel *tradeModel)
{
    tradeModel->enabled = 0;
    tradeModel->modelData = NULL;
    tradeModel->rotation.x = tradeModel->rotation.y = tradeModel->rotation.z = 0;
    tradeModel->scale.x = tradeModel->scale.y = tradeModel->scale.z = FX32_ONE;
    tradeModel->position.x = tradeModel->position.y = tradeModel->position.z = 0;
}

void Trade3DModel_Unload(Trade3DModel *tradeModel)
{
    if (tradeModel->modelData) {
        Heap_Free(tradeModel->modelData);
        tradeModel->modelData = NULL;
        tradeModel->enabled = 0;
    }
}

Trade3DModel *Trade3DModel_Load(Trade3DScene *tradeScene, int modelIndex, enum NarcID narcID, u32 memberIndex, fx32 x, fx32 y, fx32 z, BOOL enabled);

void Trade3DModel_GetPosition(const Trade3DModel *tradeModel, VecFx32 *outPosition);

void Trade3DModel_SetPosition(Trade3DModel *tradeModel, const VecFx32 *position);

void Trade3DModel_GetRotation(const Trade3DModel *tradeModel, VecFx16 *outRotation);

void Trade3DModel_SetRotation(Trade3DModel *tradeModel, const VecFx16 *rotation);

void Trade3DModel_SetEnabled(Trade3DModel *tradeModel, BOOL enabled);

void Trade3DModel_SetAlpha(Trade3DModel *tradeModel, int alpha);

void Trade3DModel_SetScale(Trade3DModel *tradeModel, fx32 scale);

BOOL Trade3DModel_IsInView(Trade3DModel *tradeModel);

void Trade3DScene_GetCameraPosition(Trade3DScene *tradeScene, VecFx32 *outPosition);

void Trade3DScene_SetCameraAngle(Trade3DScene *tradeScene, const CameraAngle *cameraAngle);

void Trade3DScene_AdjustCameraAngle(Trade3DScene *tradeScene, const CameraAngle *cameraAngle);

void Trade3DScene_ComputeProjection(Trade3DScene *tradeScene, u8 projectionType);

void Trade3DScene_SetFOV(Trade3DScene *tradeScene, u16 fov);

void Trade3DScene_InitCamera(Trade3DScene *tradeScene, fx32 targetX, fx32 targetY, fx32 targetZ);

void Trade3DScene_DestroyCamera(Trade3DScene *tradeScene);
