#include "gfx_box_test.h"

#include <nitro.h>

#define BOX_TEST_RESULT_READY 0

void SetBoxTestParams(const fx16 x, const fx16 y, const fx16 z, const fx16 width, const fx16 height, const fx16 depth, GXBoxTestParam *boxTestParam);
u32 PerformBoxTest(const GXBoxTestParam *boxTestParam);
void ReduceFx32ToFx16AndScale(const fx32 in, fx16 *outVal, int *outScale);

u32 GFXBoxTest_IsModelInView(const NNSG3dResMdl *model, const VecFx32 *positionPtr, const MtxFx33 *rotation, const VecFx32 *scale);

u32 GFXBoxTest_IsBoxAtPositionInView(const VecFx32 *position, const GFXTestBox *box);

void GFXBoxTest_MakeBox(const fx32 width, const fx32 height, const fx32 depth, GFXTestBox *box);

void SetBoxTestParams(const fx16 x, const fx16 y, const fx16 z, const fx16 width, const fx16 height, const fx16 depth, GXBoxTestParam *boxTestParam);

u32 PerformBoxTest(const GXBoxTestParam *boxTestParam);

void ReduceFx32ToFx16AndScale(const fx32 in, fx16 *outVal, int *outScale);


u32 GFXBoxTest_IsModelInView(const NNSG3dResMdl *model, const VecFx32 *positionPtr, const MtxFx33 *rotation, const VecFx32 *scale)
{
    GXBoxTestParam boxTestParam;

    VecFx32 position = *positionPtr;
    // D/P's NitroSystem NNS_G3dGetMdlInfo has no NULL check
    NNSG3dResMdlInfo *modelInfo = (NNSG3dResMdlInfo *)&model->info;

    SetBoxTestParams(modelInfo->boxX, modelInfo->boxY, modelInfo->boxZ, modelInfo->boxW, modelInfo->boxH, modelInfo->boxD, &boxTestParam);

    NNS_G3dGlbSetBaseTrans(&position);
    NNS_G3dGlbSetBaseRot(rotation);
    NNS_G3dGlbSetBaseScale(scale);
    NNS_G3dGlbFlush();
    NNS_G3dGePushMtx();
    NNS_G3dGeScale(modelInfo->boxPosScale, modelInfo->boxPosScale, modelInfo->boxPosScale);

    u32 boxTestResult = PerformBoxTest(&boxTestParam);
    NNS_G3dGePopMtx(1);

    return boxTestResult;
}
