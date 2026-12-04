#include "global.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_behavior.h"
#include "library/spl_emitter.h"

struct SPLEmitter;
struct SPLParticle;
struct SPLResource;
const void *sub_02015550(SPLEmitter *emitter, int behaviorType);

void sub_02015538(SPLEmitter *emitter, VecFx16 *axis);
const void *sub_02015550(SPLEmitter *emitter, int behaviorType);
void sub_0201560C(SPLEmitter *emitter, VecFx16 *magnitude);

void sub_02015538(SPLEmitter *emitter, VecFx16 *axis) {
    *axis = emitter->axis;
}

const void *sub_02015550(SPLEmitter *emitter, int behaviorType) {
    int i;

    int behaviorCount = emitter->p_res->fld_num;
    if (behaviorCount == 0) {
        return 0L;
    }

    for (i = 0; i < behaviorCount; i++) {
        SPLField *behavior = &emitter->p_res->fld_ary[i];

        if (behavior == 0L) {
            continue;
        }

        switch (behaviorType) {
        case SPL_BEHAVIOR_GRAVITY:
            if (behavior->p_exec == SPLBehavior_ApplyGravity) {
                return behavior->p_obj;
            }
            continue;
        case SPL_BEHAVIOR_RANDOM:
            if (behavior->p_exec == SPLBehavior_ApplyRandom) {
                return behavior->p_obj;
            }
            continue;
        case SPL_BEHAVIOR_MAGNET:
            if (behavior->p_exec == SPLBehavior_ApplyMagnet) {
                return behavior->p_obj;
            }
            continue;
        case SPL_BEHAVIOR_SPIN:
            if (behavior->p_exec == SPLBehavior_ApplySpin) {
                return behavior->p_obj;
            }
            continue;
        case SPL_BEHAVIOR_COLLISION_PLANE:
            if (behavior->p_exec == SPLBehavior_ApplyCollisionPlane) {
                return behavior->p_obj;
            }
            break;
        case SPL_BEHAVIOR_CONVERGENCE:
            if (behavior->p_exec == SPLBehavior_ApplyConvergence) {
                return behavior->p_obj;
            }
            continue;
        default:
            return 0L;
        }
    }

    return 0L;
}

void sub_0201560C(SPLEmitter *emitter, VecFx16 *magnitude) {
    SPLGravityBehavior *behavior = sub_02015550(emitter, SPL_BEHAVIOR_GRAVITY);
    if (behavior == 0L) {
        return;
    }

    behavior->magnitude = *magnitude;
}
