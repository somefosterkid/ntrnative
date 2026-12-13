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

void SPLEmitter_Init(SPLEmitter *emtr, SPLResource *res, const VecFx32 *pos)
{
    emtr->resource = res;
    emtr->state.all = 0;

    emtr->position.x = pos->x + emtr->resource->header->emitterBasePos.x;
    emtr->position.y = pos->y + emtr->resource->header->emitterBasePos.y;
    emtr->position.z = pos->z + emtr->resource->header->emitterBasePos.z;

    emtr->particleInitVelocity.x = 0;
    emtr->particleInitVelocity.y = 0;
    emtr->particleInitVelocity.z = 0;
    emtr->velocity.x = emtr->velocity.y = emtr->velocity.z = 0;

    emtr->age = 0;
    emtr->emissionCountFractional = 0;

    emtr->axis = emtr->resource->header->axis;
    emtr->initAngle = emtr->resource->header->initAngle;
    emtr->emissionCount = emtr->resource->header->emissionCount;
    emtr->radius = emtr->resource->header->radius;
    emtr->length = emtr->resource->header->length;
    emtr->initVelPositionAmplifier = emtr->resource->header->initVelPosAmplifier;
    emtr->initVelAxisAmplifier = emtr->resource->header->initVelAxisAmplifier;
    emtr->baseScale = emtr->resource->header->baseScale;
    emtr->particleLifeTime = emtr->resource->header->particleLifeTime;

    emtr->color = GX_RGB(31, 31, 31);
    emtr->misc.emissionInterval = emtr->resource->header->misc.emissionInterval;
    emtr->misc.baseAlpha = emtr->resource->header->misc.baseAlpha;
    emtr->misc.updateCycle = 0;
    emtr->misc.reserved = 0;
    emtr->collisionPlaneHeight = FX32_MIN;
    emtr->textureS = FX32_ONE << emtr->resource->header->misc.textureTileCountS;
    emtr->textureT = FX32_ONE << emtr->resource->header->misc.textureTileCountT;

    if (emtr->resource->header->misc.flipTextureS) {
        emtr->textureS *= -1;
    }

    if (emtr->resource->header->misc.flipTextureT) {
        emtr->textureT *= -1;
    }

    if (emtr->resource->header->flags.hasChildResource) {
        emtr->childTextureS = FX32_ONE << emtr->resource->childResource->misc.textureTileCountS;
        emtr->childTextureT = FX32_ONE << emtr->resource->childResource->misc.textureTileCountT;

        if (emtr->resource->childResource->misc.flipTextureS) {
            emtr->childTextureS *= -1;
        }

        if (emtr->resource->childResource->misc.flipTextureT) {
            emtr->childTextureT *= -1;
        }
    }

    emtr->next = emtr->prev = NULL;
    emtr->particles.first = emtr->childParticles.first = NULL;
    emtr->particles.count = emtr->childParticles.count = 0;
    emtr->updateCallback = NULL;
    emtr->userDataPtr = NULL;
    emtr->userData.u32 = 0;
}

void SPLEmitter_Update(SPLManager *mgr, SPLEmitter *emtr);

void SPLManager_DrawParticles(SPLManager *mgr);

void SPLManager_DrawChildParticles(SPLManager *mgr);

void SPLManager_DoDraw(SPLManager *mgr);

void SPLEmitter_Emit(SPLEmitter *emtr, SPLParticleList *list);

void SPLUtil_SetCylinderEmitterDir(SPLEmitter *emtr, VecFx32 *p1, VecFx32 *p2);
