#include "global.h"

#include "library/spl_emitter.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_behavior.h"

const void *sub_02015550(SPLEmitter *emitter, int behaviorType);

void sub_0201576C(SPLEmitter *emitter, fx16 *force);

void sub_0201576C(SPLEmitter *emitter, fx16 *force) {
    SPLConvergenceBehavior *behavior = sub_02015550(emitter, SPL_BEHAVIOR_CONVERGENCE);
    if (behavior == 0L) {
        *force = 0;
        return;
    }

    *force = behavior->force;
}
