#include "fx_util.h"

#include "nitro/fx/fx_trig.h"
#include <nitro.h>
#include <nnsys.h>
#include <string.h>

#include "math_util.h"

#define F32_PI               ((f32)3.14159265358979323846)
#define FX_F32_RAD_TO_IDX(f) ((u16)(FX_RAD_TO_IDX(FX32_CONST(f))))

fx32 FX_Min(fx32 a, fx32 b);

fx32 FX_Max(fx32 a, fx32 b);

fx32 VEC_AngleBetween(const VecFx32 *a, const VecFx32 *b);

void MTX_Rot33Vec(MtxFx33 *outRot, VecFx32 *angles);

void MTX_Rot33Angles(MtxFx33 *outRot, u16 alpha, u16 beta, u16 gamma);

void CalcLinearFov(u16 angularFov, fx32 distance, fx32 aspectRatio, fx32 *outWidth, fx32 *outHeight)
{
    fx32 sin = FX_SinIdx(angularFov);
    fx32 cos = FX_CosIdx(angularFov);
    fx32 tan = FX_Div(sin, cos);

    *outHeight = FX_Mul(distance, tan);
    *outHeight = FX_Mul(*outHeight, 2 * FX32_ONE);
    *outWidth = FX_Mul(*outHeight, aspectRatio);
}
