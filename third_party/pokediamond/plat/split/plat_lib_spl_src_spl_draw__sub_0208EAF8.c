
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
void SPLUtil_RotateY(fx32 sin, fx32 cos, MtxFx43 *mat);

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

void SPLUtil_RotateXYZ(fx32 sin, fx32 cos, MtxFx43 *mat);

void SPLUtil_RotateY(fx32 sin, fx32 cos, MtxFx43 *mat)
{
    mat->m[0][0] = cos;
    mat->m[1][0] = 0;
    mat->m[2][0] = sin;
    mat->m[3][0] = 0;
    mat->m[0][1] = 0;
    mat->m[1][1] = FX32_ONE;
    mat->m[2][1] = 0;
    mat->m[3][1] = 0;
    mat->m[0][2] = -sin;
    mat->m[1][2] = 0;
    mat->m[2][2] = cos;
    mat->m[3][2] = 0;
}

void SPLDraw_Billboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_Billboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_DirectionalBillboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_DirectionalBillboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Polygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_Polygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_DirectionalPolygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_DirectionalPolygon(SPLManager *mgr, SPLParticle *ptcl);
