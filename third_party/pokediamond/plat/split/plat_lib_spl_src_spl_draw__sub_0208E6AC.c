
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
static void SPLUtil_DrawXZPlane(fx16 s, fx16 t, fx16 offsetX, fx16 offsetZ);
static void SPLUtil_RotateXYZ(fx32 sin, fx32 cos, MtxFx43 *mat);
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

void SPLUtil_RotateXYZ(fx32 sin, fx32 cos, MtxFx43 *mat);

void SPLUtil_RotateY(fx32 sin, fx32 cos, MtxFx43 *mat);

void SPLDraw_Billboard(SPLManager *mgr, SPLParticle *ptcl)
{
    VecFx32 trs;
    fx32 sclX, sclY;
    MtxFx43 load;

    const MtxFx43 *cmr = mgr->renderState.viewMatrix;
    fx32 aspect = mgr->renderState.emitter->resource->header->aspectRatio;
    fx16 animScale = ptcl->animScale;
    GXRgb ptclCol = ptcl->color;
    GXRgb emtrCol = mgr->renderState.emitter->color;
    u8 scaleAnimDir = mgr->renderState.emitter->resource->header->misc.scaleAnimDir;

    if (SPLDraw_Setup(ptcl, mgr)) {
        return;
    }

    sclY = ptcl->baseScale;
    sclX = FX_MUL(sclY, aspect);

    if (scaleAnimDir == SPL_SCALE_ANIM_DIR_XY) {
        sclX = FX_MUL(sclX, animScale);
        sclY = FX_MUL(sclY, animScale);
    } else if (scaleAnimDir == SPL_SCALE_ANIM_DIR_X) {
        sclX = FX_MUL(sclX, animScale);
    } else { // SPL_SCALE_ANIM_DIR_Y
        sclY = FX_MUL(sclY, animScale);
    }

    if (!mgr->renderState.emitter->resource->header->flags.useViewSpace) {
        trs.x = ptcl->position.x + ptcl->emitterPos.x;
        trs.y = ptcl->position.y + ptcl->emitterPos.y;
        trs.z = ptcl->position.z + ptcl->emitterPos.z;
        MTX_MultVec43(&trs, cmr, &trs);

        fx32 sin = FX_SinIdx(ptcl->rotation);
        fx32 cos = FX_CosIdx(ptcl->rotation);
        load.m[0][0] = FX_MUL(cos, sclX);
        load.m[0][1] = FX_MUL(sin, sclX);
        load.m[0][2] = 0;
        load.m[1][0] = FX_MUL(-sin, sclY);
        load.m[1][1] = FX_MUL(cos, sclY);
        load.m[1][2] = 0;
        load.m[2][0] = 0;
        load.m[2][1] = 0;
        load.m[2][2] = FX32_ONE;
        load.m[3][0] = trs.x;
        load.m[3][1] = trs.y;
        load.m[3][2] = trs.z;

        G3_Identity();
        G3_MultMtx43(&load);
    } else {
        trs.x = ptcl->position.x + ptcl->emitterPos.x - mgr->renderState.emitter->resource->header->emitterBasePos.x;
        trs.y = ptcl->position.y + ptcl->emitterPos.y - mgr->renderState.emitter->resource->header->emitterBasePos.y;
        trs.z = ptcl->position.z + ptcl->emitterPos.z - mgr->renderState.emitter->resource->header->emitterBasePos.z;
        MTX_MultVec43(&trs, cmr, &trs);

        fx32 sin = FX_SinIdx(ptcl->rotation);
        fx32 cos = FX_CosIdx(ptcl->rotation);
        load.m[0][0] = FX_MUL(cos, sclX);
        load.m[0][1] = FX_MUL(sin, sclX);
        load.m[0][2] = 0;
        load.m[1][0] = FX_MUL(-sin, sclY);
        load.m[1][1] = FX_MUL(cos, sclY);
        load.m[1][2] = 0;
        load.m[2][0] = 0;
        load.m[2][1] = 0;
        load.m[2][2] = FX32_ONE;
        load.m[3][0] = trs.x;
        load.m[3][1] = trs.y;
        load.m[3][2] = trs.z;

        G3_Identity();
        G3_Translate(
            mgr->renderState.emitter->resource->header->emitterBasePos.x,
            mgr->renderState.emitter->resource->header->emitterBasePos.y,
            mgr->renderState.emitter->resource->header->emitterBasePos.z);
        G3_MultMtx43(&load);
    }

    G3_Color(GX_RGB(
        GX_RGB_R_(ptclCol) * GX_RGB_R_(emtrCol) >> 5,
        GX_RGB_G_(ptclCol) * GX_RGB_G_(emtrCol) >> 15,
        GX_RGB_B_(ptclCol) * GX_RGB_B_(emtrCol) >> 25));

    SPLUtil_DrawXYPlane(
        mgr->renderState.emitter->textureS,
        mgr->renderState.emitter->textureT,
        mgr->renderState.emitter->resource->header->polygonX,
        mgr->renderState.emitter->resource->header->polygonY);
}

void SPLDraw_Child_Billboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_DirectionalBillboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_DirectionalBillboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Polygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_Polygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_DirectionalPolygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_DirectionalPolygon(SPLManager *mgr, SPLParticle *ptcl);
