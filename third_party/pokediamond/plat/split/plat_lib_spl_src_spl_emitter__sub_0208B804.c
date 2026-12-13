#include "spl_emitter.h"

#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/gx/g3.h>
#include <nitro/gx/g3imm.h>

#include "spl_internal.h"
#include "spl_manager.h"
#include "spl_particle.h"
#include "spl_resource.h"
#include "spl_texture.h"

#define ANIM_FUNC_NO_LOOP 0
#define ANIM_FUNC_LOOP    1

typedef void (*DrawFunc)(SPLManager *mgr, SPLParticle *ptcl);
typedef void (*SetTexFunc)(SPLTexture *tex);

typedef struct FieldFunc {
    void (*func)(SPLParticle *, SPLResource *, int);
    BOOL loop;
} AnimFunc;

typedef struct FieldFunc8 {
    void (*func)(SPLParticle *, SPLResource *, u8);
    BOOL loop;
} FieldFunc8;

void SPLUtil_SetTexture(SPLTexture *tex);
void SPLUtil_SetTexture_Stub(SPLTexture *tex);
void SPLManager_DrawParticles(SPLManager *mgr);
void SPLManager_DrawChildParticles(SPLManager *mgr);

void SPLUtil_SetTexture(SPLTexture *tex);

void SPLUtil_SetTexture_Stub(SPLTexture *tex);

void SPLEmitter_Init(SPLEmitter *emtr, SPLResource *res, const VecFx32 *pos);

void SPLEmitter_Update(SPLManager *mgr, SPLEmitter *emtr);

void SPLManager_DrawParticles(SPLManager *mgr)
{
    SPLEmitter *emtr = mgr->renderState.emitter;
    SPLResourceHeader *header = emtr->resource->header;
    DrawFunc drawFunc = NULL;

    SPLUtil_SetTexture(mgr->textures + header->misc.textureIndex);

    switch (header->flags.drawType) {
    case SPL_DRAW_TYPE_BILLBOARD:
        drawFunc = SPLDraw_Billboard;
        break;
    case SPL_DRAW_TYPE_DIRECTIONAL_BILLBOARD:
        drawFunc = SPLDraw_DirectionalBillboard;
        break;
    case SPL_DRAW_TYPE_POLYGON:
        drawFunc = SPLDraw_Polygon;
        break;
    case SPL_DRAW_TYPE_DIRECTIONAL_POLYGON:
        drawFunc = SPLDraw_DirectionalPolygon;
        break;
    case SPL_DRAW_TYPE_DIRECTIONAL_POLYGON_CENTER:
        drawFunc = SPLDraw_DirectionalPolygon;
        break;
    }

    SetTexFunc setTexFunc = header->flags.hasTexAnim ? SPLUtil_SetTexture : SPLUtil_SetTexture_Stub;

    for (SPLParticle *ptcl = emtr->particles.first; ptcl != NULL; ptcl = ptcl->next) {
        setTexFunc(mgr->textures + ptcl->texture);
        drawFunc(mgr, ptcl);
    }
}

void SPLManager_DrawChildParticles(SPLManager *mgr);

void SPLManager_DoDraw(SPLManager *mgr);

void SPLEmitter_Emit(SPLEmitter *emtr, SPLParticleList *list);

void SPLUtil_SetCylinderEmitterDir(SPLEmitter *emtr, VecFx32 *p1, VecFx32 *p2);
