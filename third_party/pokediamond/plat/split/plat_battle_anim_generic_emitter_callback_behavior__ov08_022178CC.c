#include "battle_anim/generic_emitter_callback_behavior.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle/battle_anim.h"

#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"
#include "battle_anim/generic_emitter_callback.h"

#include "particle_system.h"
#include "spl.h"

void GenericEmitterCallback_GetBehaviorParams(GenericEmitterCallbackData *data, int params[]);
BOOL GenericEmitterCallback_ApplyBehaviorNone(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyGravityMag(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyRandomMag(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyRandomInterval(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyMagnetPos(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyMagnetForce(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplySpinAngle(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplySpinAxis(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_UnusedApply8(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_UnusedApply9(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_UnusedApply10(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_UnusedApply11(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyConvergenceTarget(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyConvergenceForce(SPLEmitter *emitter, GenericEmitterCallbackData *data);

extern BOOL (*const sBehaviorFunctions[14])(SPLEmitter *, GenericEmitterCallbackData *);

void GenericEmitterCallback_GetBehaviorParams(GenericEmitterCallbackData *data, int params[EMITTER_BHV_PARAM_COUNT]);

BOOL GenericEmitterCallback_ApplyBehaviorNone(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyGravityMag(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyRandomMag(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyRandomInterval(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyMagnetPos(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyMagnetForce(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplySpinAngle(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplySpinAxis(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_UnusedApply8(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_UnusedApply9(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_UnusedApply10(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_UnusedApply11(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyConvergenceTarget(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyConvergenceForce(SPLEmitter *emitter, GenericEmitterCallbackData *data);

void GenericEmitterCallback_CallBehaviorFunction(int behaviorValue, SPLEmitter *emitter, GenericEmitterCallbackData *data);

int GenericEmitterCallback_GetBehaviorFlag(int behaviorValue);

int GenericEmitterCallback_GetBehaviorValueCount(void)
{
    int i = 0;
    int count = 0;

    do {
        int flag = GenericEmitterCallback_GetBehaviorFlag(i);
        i++;

        if (flag == EMITTER_BHV_FLAG_ALL) {
            break;
        }

        count++;
    } while (count < 0xFF);

    if (count >= 0xFF) {
        return EMITTER_BHV_FLAG_NONE;
    }

    return i;
}
