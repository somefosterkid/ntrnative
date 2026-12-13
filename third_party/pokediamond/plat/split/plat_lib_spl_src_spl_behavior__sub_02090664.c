#include "spl_behavior.h"

#include <nitro/fx/fx.h>
#include <nitro/fx/fx_mtx33.h>
#include <nitro/fx/fx_trig.h>

#include "spl_random.h"

void SPLBehavior_ApplyGravity(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplyRandom(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplyMagnet(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplySpin(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplyCollisionPlane(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr)
{
    SPLCollisionPlaneBehavior *plane = (SPLCollisionPlaneBehavior *)obj;
    fx32 y = plane->y;
    fx32 ey;

    if (emtr->collisionPlaneHeight != FX32_MIN) {
        y = emtr->collisionPlaneHeight;
    }

    switch (plane->collisionType) {
    case SPL_COLLISION_BEHAVIOR_TYPE_KILL:
        ey = ptcl->emitterPos.y;
        if (ey < y && ey + ptcl->position.y > y) {
            ptcl->position.y = y - ey;
            ptcl->age = ptcl->lifeTime;
        } else if (ey >= y && ey + ptcl->position.y < y) {
            ptcl->position.y = y - ey;
            ptcl->age = ptcl->lifeTime;
        }
        break;
    case SPL_COLLISION_BEHAVIOR_TYPE_BOUNCE:
        ey = ptcl->emitterPos.y;
        if (ey < y && ey + ptcl->position.y > y) {
            ptcl->position.y = y - ey;
            ptcl->velocity.y = -FX32_CAST(FX_MUL(ptcl->velocity.y, plane->elasticity));
        } else if (ey >= y && ey + ptcl->position.y < y) {
            ptcl->position.y = y - ey;
            ptcl->velocity.y = -FX32_CAST(FX_MUL(ptcl->velocity.y, plane->elasticity));
        }
        break;
    }
}

void SPLBehavior_ApplyConvergence(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);
