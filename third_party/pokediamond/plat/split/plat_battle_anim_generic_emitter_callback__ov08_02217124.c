#include "battle_anim/generic_emitter_callback.h"

#include "nitro/fx/fx.h"
#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_anim.h"

#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"
#include "battle_anim/generic_emitter_callback.h"
#include "battle_anim/generic_emitter_callback_behavior.h"
#include "battle_anim/generic_emitter_callback_camera.h"
#include "global/utility.h"

#include "battle_script_battlers.h"
#include "camera.h"
#include "fx_util.h"
#include "heap.h"
#include "inlines.h"
#include "particle_system.h"
#include "spl.h"

void GenericEmitterCallback_ApplyParams(SPLEmitter *emitter, GenericEmitterCallbackData *data);
void GenericEmitterCallback_ApplyPosition(SPLEmitter *emitter, GenericEmitterCallbackData *data);
void GenericEmitterCallback_ApplyAxis(SPLEmitter *emitter, GenericEmitterCallbackData *data);
void GenericEmitterCallback_ApplyBehavior(SPLEmitter *emitter, GenericEmitterCallbackData *data);
void GenericEmitterCallback_ApplyCamera(SPLEmitter *emitter, GenericEmitterCallbackData *data);
void GenericEmitterCallback_ApplyPriority(SPLEmitter *emitter, GenericEmitterCallbackData *data);
void GenericEmitterCallback_OffsetPositionForBattler(GenericEmitterCallbackData *data, int battler, VecFx32 *pos);
void GenericEmitterCallback_OffsetPosition(GenericEmitterCallbackData *data, VecFx32 *pos);

void GenericEmitterCallback_ApplyParams(SPLEmitter *emitter, GenericEmitterCallbackData *data);

void GenericEmitterCallback_GetDefenderSidePosition(SPLEmitter *emitter, GenericEmitterCallbackData *data, VecFx32 *pos);

void GenericEmitterCallback_GetAttackerSidePosition(SPLEmitter *emitter, GenericEmitterCallbackData *data, VecFx32 *pos);

void GenericEmitterCallback_ApplyPosition(SPLEmitter *emitter, GenericEmitterCallbackData *data);

//                                      [      from      ][       to       ]
extern const VecFx32 EmitterAxisConfigs1[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
extern const VecFx32 EmitterAxisConfigs2[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
extern const VecFx32 EmitterAxisConfigs3[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
extern const VecFx32 EmitterAxisConfigs4[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
extern const VecFx32 EmitterAxisConfigs5[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
extern const VecFx32 EmitterAxisConfigs6[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
extern const VecFx32 EmitterAxisConfigs7[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
extern const VecFx32 EmitterAxisConfigs8[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];

void GenericEmitterCallback_ApplyAxis(SPLEmitter *emitter, GenericEmitterCallbackData *data);

void GenericEmitterCallback_ApplyBehavior(SPLEmitter *emitter, GenericEmitterCallbackData *data)
{
    int valueCount = GenericEmitterCallback_GetBehaviorValueCount();

    for (int value = EMITTER_BHV_VALUE_NONE; value < valueCount; value++) {
        int flag = GenericEmitterCallback_GetBehaviorFlag(value);

        if (BattleAnimUtil_IsMaskSet(data->params[GENERIC_EMITTER_CALLBACK_PARAM_BEHAVIOR], flag) == FALSE) {
            continue;
        }

        GenericEmitterCallback_CallBehaviorFunction(value, emitter, data);
    }
}

void GenericEmitterCallback_ApplyCamera(SPLEmitter *emitter, GenericEmitterCallbackData *data)
{
    GenericEmitterCallback_ApplyCameraFunc(data->params[GENERIC_EMITTER_CALLBACK_PARAM_CAMERA], emitter, data);
}

void GenericEmitterCallback_ApplyPriority(SPLEmitter *emitter, GenericEmitterCallbackData *data);

void BattleAnimEmitterCb_Generic(SPLEmitter *emitter);

s8 GenericEmitterCallback_GetDirectionForBattlers(GenericEmitterCallbackData *data);

void GenericEmitterCallback_OffsetPositionForBattler(GenericEmitterCallbackData *data, int battler, VecFx32 *pos);

void GenericEmitterCallback_OffsetPosition(GenericEmitterCallbackData *data, VecFx32 *pos);

#define _ VEC_FX32(0, 0, 0)

//                                      [      from      ][       to       ]
extern const VecFx32 EmitterAxisConfigs1[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];

extern const VecFx32 EmitterAxisConfigs2[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];

extern const VecFx32 EmitterAxisConfigs3[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];

extern const VecFx32 EmitterAxisConfigs4[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];

extern const VecFx32 EmitterAxisConfigs5[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];

extern const VecFx32 EmitterAxisConfigs6[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];

extern const VecFx32 EmitterAxisConfigs7[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];

extern const VecFx32 EmitterAxisConfigs8[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];

#undef _
