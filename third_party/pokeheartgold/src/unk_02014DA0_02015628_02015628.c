#include "global.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_behavior.h"
#include "library/spl_emitter.h"

struct SPLEmitter;



struct SPLParticle;

struct SPLParticleList;

struct SPLResource;

const void *sub_02015550(SPLEmitter *emitter, int behaviorType);

void sub_02015628(SPLEmitter *emitter, VecFx32 *target);

void sub_02015628(SPLEmitter *emitter, VecFx32 *target) {
    SPLMagnetBehavior *behavior = sub_02015550(emitter, SPL_BEHAVIOR_MAGNET);
    if (behavior == NULL) {
        return;
    }

    behavior->target = *target;
}
