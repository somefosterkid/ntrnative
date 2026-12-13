#include "spl_behavior.h"

#include <nitro/fx/fx.h>
#include <nitro/fx/fx_mtx33.h>
#include <nitro/fx/fx_trig.h>

#include "spl_random.h"

void SPLBehavior_ApplyGravity(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplyRandom(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr)
{
    SPLRandomBehavior *rng = (SPLRandomBehavior *)obj;
    if ((ptcl->age % rng->applyInterval) == 0) {
        acc->x += SPLRandom_RangeFX32(rng->magnitude.x);
        acc->y += SPLRandom_RangeFX32(rng->magnitude.y);
        acc->z += SPLRandom_RangeFX32(rng->magnitude.z);
    }
}

void SPLBehavior_ApplyMagnet(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplySpin(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplyCollisionPlane(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplyConvergence(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);
