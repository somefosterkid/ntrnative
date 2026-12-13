#include "spl_behavior.h"

#include <nitro/fx/fx.h>
#include <nitro/fx/fx_mtx33.h>
#include <nitro/fx/fx_trig.h>

#include "spl_random.h"

void SPLBehavior_ApplyGravity(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplyRandom(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplyMagnet(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplySpin(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr)
{
    SPLSpinBehavior *spin = (SPLSpinBehavior *)obj;
    MtxFx33 rot;
    switch (spin->axis) {
    case SPL_SPIN_BEHAVIOR_AXIS_X:
        MTX_RotX33(&rot, FX_SinIdx(spin->angle), FX_CosIdx(spin->angle));
        break;
    case SPL_SPIN_BEHAVIOR_AXIS_Y:
        MTX_RotY33(&rot, FX_SinIdx(spin->angle), FX_CosIdx(spin->angle));
        break;
    case SPL_SPIN_BEHAVIOR_AXIS_Z:
        MTX_RotZ33(&rot, FX_SinIdx(spin->angle), FX_CosIdx(spin->angle));
        break;
    }

    MTX_MultVec33(&ptcl->position, &rot, &ptcl->position);
}

void SPLBehavior_ApplyCollisionPlane(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);

void SPLBehavior_ApplyConvergence(const void *obj, SPLParticle *ptcl, VecFx32 *acc, SPLEmitter *emtr);
