
#include "nitro/types.h"
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/fx/fx_mtx43.h>
#include <nitro/fx/fx_trig.h>
#include <nitro/gx/g3.h>
#include <nitro/gx/g3imm.h>

#include "spl_internal.h"
#include "spl_manager.h"
#include "spl_particle.h"
#include "spl_resource.h"

typedef void (*RotFunc)(fx32 sin, fx32 cos, MtxFx43 *rot);
typedef void (*DrawPlaneFunc)(fx16 s, fx16 t, fx16 offsetX, fx16 offsetY);

void SPLUtil_DrawXYPlane(fx16 s, fx16 t, fx16 offsetX, fx16 offsetY);
void SPLUtil_DrawXZPlane(fx16 s, fx16 t, fx16 offsetX, fx16 offsetZ);
void SPLUtil_RotateXYZ(fx32 sin, fx32 cos, MtxFx43 *mat);
static void SPLUtil_RotateY(fx32 sin, fx32 cos, MtxFx43 *mat);

extern DrawPlaneFunc sPlaneDrawingFunctions[2];

extern RotFunc sRotationFunctions[2];

// Returns `TRUE` if the particle should not be drawn
static inline BOOL SPLDraw_Setup(const SPLParticle *ptcl, const SPLManager *mgr)
{
    fx32 alpha = (fx32)(ptcl->visibility.baseAlpha * (ptcl->visibility.animAlpha + 1)) >> 5;

    G3_PolygonAttr(
        GX_LIGHTMASK_NONE,
        GX_POLYGONMODE_MODULATE,
        GX_CULL_NONE,
        ptcl->visibility.currentPolygonID,
        alpha,
        mgr->miscPolygonAttr);

    reg_G3_POLYGON_ATTR; // No idea why but this is needed to match

    return alpha == 0;
}

void SPLUtil_DrawXYPlane(fx16 s, fx16 t, fx16 x, fx16 y);

void SPLUtil_DrawXZPlane(fx16 s, fx16 t, fx16 x, fx16 z);

void SPLUtil_RotateXYZ(fx32 sin, fx32 cos, MtxFx43 *mat)
{
    fx32 C, Sm, Sp;

    C = FX_MUL(FX32_ONE - cos, FX32_CONST(1 / 3.0));
    Sm = C + FX_MUL(sin, FX32_SQRT1_3);
    Sp = C - FX_MUL(sin, FX32_SQRT1_3);
    C += cos;

    mat->m[0][0] = C;
    mat->m[1][0] = Sm;
    mat->m[2][0] = Sp;
    mat->m[3][0] = 0;
    mat->m[0][1] = Sp;
    mat->m[1][1] = C;
    mat->m[2][1] = Sm;
    mat->m[3][1] = 0;
    mat->m[0][2] = Sm;
    mat->m[1][2] = Sp;
    mat->m[2][2] = C;
    mat->m[3][2] = 0;
}

void SPLUtil_RotateY(fx32 sin, fx32 cos, MtxFx43 *mat);

void SPLDraw_Billboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_Billboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_DirectionalBillboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_DirectionalBillboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Polygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_Polygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_DirectionalPolygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_DirectionalPolygon(SPLManager *mgr, SPLParticle *ptcl);
