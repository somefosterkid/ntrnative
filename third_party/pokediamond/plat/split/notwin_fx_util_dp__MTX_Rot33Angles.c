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

void CalcLinearFov(u16 angularFov, fx32 distance, fx32 aspectRatio, fx32 *outWidth, fx32 *outHeight);


// D/P math_util.c: sines of 0..449 degrees, so the cosine of d is gSineTable[d + 90]
extern const fx32 gSineTable[];

void MTX_Rot33Angles(MtxFx33 *outRot, u16 alpha, u16 beta, u16 gamma)
{
    MtxFx33 tmp;

    MTX_RotX33(outRot, gSineTable[alpha], gSineTable[alpha + 90]);
    MTX_RotY33(&tmp, gSineTable[beta], gSineTable[beta + 90]);
    MTX_Concat33(outRot, &tmp, outRot);
    MTX_RotZ33(&tmp, gSineTable[gamma], gSineTable[gamma + 90]);
    MTX_Concat33(outRot, &tmp, outRot);
}
