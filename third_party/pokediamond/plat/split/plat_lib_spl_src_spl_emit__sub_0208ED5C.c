#include "nitro/types.h"
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_const.h>
#include <nitro/fx/fx_trig.h>

#include "spl_emitter.h"
#include "spl_internal.h"
#include "spl_list.h"
#include "spl_particle.h"
#include "spl_random.h"
#include "spl_resource.h"

void SPLEmitter_ComputeOrthogonalAxes(SPLEmitter *emtr);
void SPLUtil_TiltCoordinates(VecFx32 *ptclPos, VecFx32 *pos, SPLEmitter *emtr);

extern VecFx16 sUpVector;

void SPLEmitter_ComputeOrthogonalAxes(SPLEmitter *emtr);

// Tilt the coordinates of a particle based on the emitter's axis
void SPLUtil_TiltCoordinates(VecFx32 *ptclPos, VecFx32 *pos, SPLEmitter *emtr);

void SPLEmitter_EmitParticles(SPLEmitter *emtr, SPLParticleList *list);

void SPLEmitter_EmitChildren(SPLParticle *ptcl, SPLEmitter *emtr, SPLParticleList *list)
{
    SPLParticle *child;

    SPLChildResource *childRes = emtr->resource->childResource;
    fx32 velRatio = FX_MUL(childRes->velocityRatio * FX32_ONE, FX32_CONST(1 / 256.0f));

    for (int i = 0; i < childRes->misc.emissionCount; i++) {
        child = (SPLParticle *)SPLList_PopFront((SPLList *)list); // SPLParticleList_PopFront doesn't match here for some reason
        if (child == NULL) {
            return;
        }

        SPLParticleList_PushFront(&emtr->childParticles, child);

        child->position = ptcl->position;

        fx32 velBase = FX_MUL(ptcl->velocity.x, velRatio);
        fx32 velRand = SPLRandom_RangeFX32(childRes->randomInitVelMag);
        child->velocity.x = velBase + velRand;

        velBase = FX_MUL(ptcl->velocity.y, velRatio);
        velRand = SPLRandom_RangeFX32(childRes->randomInitVelMag);
        child->velocity.y = velBase + velRand;

        velBase = FX_MUL(ptcl->velocity.z, velRatio);
        velRand = SPLRandom_RangeFX32(childRes->randomInitVelMag);
        child->velocity.z = velBase + velRand;

        child->emitterPos = ptcl->emitterPos;

        fx32 parentScale = ptcl->baseScale * ptcl->animScale >> FX32_SHIFT;
        child->baseScale = parentScale * (childRes->scaleRatio + 1) >> 6;
        child->animScale = FX32_ONE;

        if (childRes->flags.useChildColor) {
            child->color = childRes->color;
        } else {
            child->color = ptcl->color;
        }

        child->visibility.baseAlpha = (ptcl->visibility.baseAlpha * (ptcl->visibility.animAlpha + 1)) >> 5;
        child->visibility.animAlpha = 31;

        switch (childRes->flags.rotationType) {
        case SPL_CHILD_ROT_NONE:
            child->rotation = 0;
            child->angularVelocity = 0;
            break;
        case SPL_CHILD_ROT_INHERIT_ANGLE:
            child->rotation = ptcl->rotation;
            child->angularVelocity = 0;
            break;
        case SPL_CHILD_ROT_INHERIT_ANGLE_AND_VELOCITY:
            child->rotation = ptcl->rotation;
            child->angularVelocity = ptcl->angularVelocity;
            break;
        }

        child->lifeTime = childRes->lifeTime;
        child->age = 0;
        child->texture = childRes->misc.texture;

        child->loopTimeFactor = 0xFFFF / (ptcl->lifeTime / 2);
        child->lifeTimeFactor = 0xFFFF / ptcl->lifeTime;
        child->lifeRateOffset = 0;
    }
}
