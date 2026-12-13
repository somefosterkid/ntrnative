#include "overlay005/ov5_021EAFA4.h"

#include <nitro.h>
#include <string.h>

#include "camera.h"
#include "heap.h"

void ov5_021EB0E0(UnkStruct_ov5_021EB0E0 *param0, Camera *const camera);

VecFx32 ov5_GetPositionFromTouchCoordinates(u16 touchX, u16 touchY, const UnkStruct_ov5_021EB0E0 *param2);

UnkStruct_ov5_021EB0E0 *ov5_021EB0C8(Camera *const camera);

void ov5_021EB0E0(UnkStruct_ov5_021EB0E0 *param0, Camera *const camera)
{
    CameraAngle angle;

    angle = Camera_GetAngle(camera);
    param0->fovY = Camera_GetFOV(camera);

    fx32 tan = FX_Div(FX_SinIdx(param0->fovY), FX_CosIdx(param0->fovY));

    param0->unk_02 = FX_AtanIdx(tan * 4 / 3);

    VecFx32 v2 = { 0, FX32_ONE, 0 };
    VecFx32 position, target;

    position = Camera_GetPosition(camera);
    target = Camera_GetTarget(camera);

    VEC_Subtract(&position, &target, &param0->cameraDistance);

    param0->unk_10 = v2;
    param0->unk_1C = VEC_DotProduct(&v2, &param0->cameraDistance);

    MTX_RotX43(&param0->unk_20, FX_SinIdx(angle.x), FX_CosIdx(angle.x));
    param0->camera = camera;
}

void ov5_021EB184(UnkStruct_ov5_021EB0E0 **param0);
