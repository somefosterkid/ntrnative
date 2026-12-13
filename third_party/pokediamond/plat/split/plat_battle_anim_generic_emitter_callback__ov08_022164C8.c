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

void GenericEmitterCallback_ApplyParams(SPLEmitter *emitter, GenericEmitterCallbackData *data)
{
    if (data->params[GENERIC_EMITTER_CALLBACK_PARAM_POSITION] != EMITTER_POS_NONE) {
        GenericEmitterCallback_ApplyPosition(emitter, data);
    }

    if (data->params[GENERIC_EMITTER_CALLBACK_PARAM_AXIS] != EMITTER_AXIS_NONE) {
        GenericEmitterCallback_ApplyAxis(emitter, data);
    }

    if (data->params[GENERIC_EMITTER_CALLBACK_PARAM_BEHAVIOR] != EMITTER_BHV_FLAG_NONE) {
        GenericEmitterCallback_ApplyBehavior(emitter, data);
    }

    GenericEmitterCallback_ApplyCamera(emitter, data);

    if (data->params[GENERIC_EMITTER_CALLBACK_PARAM_PRIORITY] != EMITTER_PRIORITY_MODE_NONE) {
        GenericEmitterCallback_ApplyPriority(emitter, data);
    }
}

void GenericEmitterCallback_GetDefenderSidePosition(SPLEmitter *emitter, GenericEmitterCallbackData *data, VecFx32 *pos)
{
    BattleAnimSystem *system = data->battleAnimSys;
    ParticleSystem *ps = BattleAnimSystem_GetCurrentParticleSystem(system);
    enum CameraProjection proj = ParticleSystem_GetCameraProjection(ps);
    int attacker = BattleAnimSystem_GetDefender(system);
    enum Battler attackerSide = BattleAnimUtil_GetBattlerSide(system, attacker);

    int battlerType;
    if (attackerSide == BTLSCR_PLAYER) {
        battlerType = BATTLER_TYPE_SOLO_PLAYER;
    } else {
        battlerType = BATTLER_TYPE_SOLO_ENEMY;
    }

    BattleAnimUtil_GetBattlerTypeWorldPos_Normal(battlerType, pos, BattleAnimSystem_IsContest(system), proj);
}

void GenericEmitterCallback_GetAttackerSidePosition(SPLEmitter *emitter, GenericEmitterCallbackData *data, VecFx32 *pos)
{
    BattleAnimSystem *system = data->battleAnimSys;
    ParticleSystem *ps = BattleAnimSystem_GetCurrentParticleSystem(system);
    enum CameraProjection proj = ParticleSystem_GetCameraProjection(ps);
    int attacker = BattleAnimSystem_GetAttacker(system);
    enum Battler attackerSide = BattleAnimUtil_GetBattlerSide(system, attacker);

    int battlerType;
    if (attackerSide == BTLSCR_PLAYER) {
        battlerType = BATTLER_TYPE_SOLO_PLAYER;
    } else {
        battlerType = BATTLER_TYPE_SOLO_ENEMY;
    }

    BattleAnimUtil_GetBattlerTypeWorldPos_Normal(battlerType, pos, BattleAnimSystem_IsContest(system), proj);
}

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

void GenericEmitterCallback_ApplyBehavior(SPLEmitter *emitter, GenericEmitterCallbackData *data);

void GenericEmitterCallback_ApplyCamera(SPLEmitter *emitter, GenericEmitterCallbackData *data);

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
