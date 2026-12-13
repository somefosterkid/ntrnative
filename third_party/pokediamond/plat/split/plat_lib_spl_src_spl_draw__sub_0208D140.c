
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

void SPLDraw_Billboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_Billboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_DirectionalBillboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_DirectionalBillboard(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Polygon(SPLManager *mgr, SPLParticle *ptcl)
{
    fx32 sclX, sclY;
    MtxFx43 load;
    MtxFx43 rotMat;
    MtxFx43 sclMat;
    u32 polygonID, cullMode;

    if (SPLDraw_Setup(ptcl, mgr)) {
        return;
    }

    sRotationFunctions[mgr->renderState.emitter->resource->header->flags.polygonRotAxis](
        FX_SinIdx(ptcl->rotation),
        FX_CosIdx(ptcl->rotation),
        &rotMat);

    sclY = ptcl->baseScale;
    sclX = FX_MUL(sclY, mgr->renderState.emitter->resource->header->aspectRatio);

    switch (mgr->renderState.emitter->resource->header->misc.scaleAnimDir) {
    case SPL_SCALE_ANIM_DIR_XY:
        sclX = FX_MUL(sclX, ptcl->animScale);
        sclY = FX_MUL(sclY, ptcl->animScale);
        break;

    case SPL_SCALE_ANIM_DIR_X:
        sclX = FX_MUL(sclX, ptcl->animScale);
        break;

    case SPL_SCALE_ANIM_DIR_Y:
        sclY = FX_MUL(sclY, ptcl->animScale);
        break;
    }

    MTX_Scale43(&sclMat, sclX, sclY, sclY);
    MTX_Concat43(&sclMat, &rotMat, &load);

    if (!mgr->renderState.emitter->resource->header->flags.useViewSpace) {
        load.m[3][0] = ptcl->position.x + ptcl->emitterPos.x;
        load.m[3][1] = ptcl->position.y + ptcl->emitterPos.y;
        load.m[3][2] = ptcl->position.z + ptcl->emitterPos.z;

        G3_LoadMtx43(mgr->renderState.viewMatrix);
        G3_MultMtx43(&load);
    } else {
        load.m[3][0] = ptcl->position.x + ptcl->emitterPos.x - mgr->renderState.emitter->resource->header->emitterBasePos.x;
        load.m[3][1] = ptcl->position.y + ptcl->emitterPos.y - mgr->renderState.emitter->resource->header->emitterBasePos.y;
        load.m[3][2] = ptcl->position.z + ptcl->emitterPos.z - mgr->renderState.emitter->resource->header->emitterBasePos.z;

        G3_Identity();
        G3_Translate(
            mgr->renderState.emitter->resource->header->emitterBasePos.x,
            mgr->renderState.emitter->resource->header->emitterBasePos.y,
            mgr->renderState.emitter->resource->header->emitterBasePos.z);
        G3_MultMtx43(mgr->renderState.viewMatrix);
        G3_MultMtx43(&load);
    }

    G3_Color(GX_RGB(
        GX_RGB_R_(ptcl->color) * GX_RGB_R_(mgr->renderState.emitter->color) >> 5,
        GX_RGB_G_(ptcl->color) * GX_RGB_G_(mgr->renderState.emitter->color) >> 15,
        GX_RGB_B_(ptcl->color) * GX_RGB_B_(mgr->renderState.emitter->color) >> 25));

    sPlaneDrawingFunctions[mgr->renderState.emitter->resource->header->flags.polygonReferencePlane](
        mgr->renderState.emitter->textureS,
        mgr->renderState.emitter->textureT,
        mgr->renderState.emitter->resource->header->polygonX,
        mgr->renderState.emitter->resource->header->polygonY);
}

void SPLDraw_Child_Polygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_DirectionalPolygon(SPLManager *mgr, SPLParticle *ptcl);

void SPLDraw_Child_DirectionalPolygon(SPLManager *mgr, SPLParticle *ptcl);
