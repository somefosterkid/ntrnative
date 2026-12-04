#include "global.h"

#include "library/spl_emitter.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_behavior.h"

const void *sub_02015550(SPLEmitter *emitter, int behaviorType);

void sub_02015720(SPLEmitter *emitter, VecFx32 *target);

void sub_02015720(SPLEmitter *emitter, VecFx32 *target) {
    SPLConvergenceBehavior *behavior = sub_02015550(emitter, SPL_BEHAVIOR_CONVERGENCE);
    if (behavior == 0L) {
        *target = (VecFx32) { 0, 0, 0 };
        return;
    }

    *target = behavior->target;
}
