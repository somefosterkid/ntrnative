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

void GenericEmitterCallback_ApplyBehavior(SPLEmitter *emitter, GenericEmitterCallbackData *data);

void GenericEmitterCallback_ApplyCamera(SPLEmitter *emitter, GenericEmitterCallbackData *data);

void GenericEmitterCallback_ApplyPriority(SPLEmitter *emitter, GenericEmitterCallbackData *data);

void BattleAnimEmitterCb_Generic(SPLEmitter *emitter)
{
    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    GenericEmitterCallbackData *data = Heap_Alloc(BattleAnimSystem_GetHeapID(system), sizeof(GenericEmitterCallbackData));

    data->battleAnimSys = system;
    data->particleSys = BattleAnimSystem_GetCurrentParticleSystem(data->battleAnimSys);

    BattleAnimSystem_GetExtraParams(data->battleAnimSys, data->params, GENERIC_EMITTER_CALLBACK_PARAM_COUNT);

    switch (data->params[GENERIC_EMITTER_CALLBACK_PARAM_TARGET_MODE]) {
    case EMITTER_TARGET_MODE_DEFAULT:
    default:
        data->startBattler = BattleAnimSystem_GetAttacker(data->battleAnimSys);
        data->endBattler = BattleAnimSystem_GetDefender(data->battleAnimSys);
        break;
    case EMITTER_TARGET_MODE_ATTACKER:
        data->startBattler = BattleAnimSystem_GetDefender(data->battleAnimSys);
        data->endBattler = BattleAnimSystem_GetAttacker(data->battleAnimSys);
        break;
    case EMITTER_TARGET_MODE_DEFENDER:
        data->startBattler = BattleAnimSystem_GetAttacker(data->battleAnimSys);
        data->endBattler = BattleAnimSystem_GetDefender(data->battleAnimSys);
        break;
    case EMITTER_TARGET_MODE_ATTACKER_2:
        data->startBattler = BattleAnimSystem_GetDefender(data->battleAnimSys);
        data->endBattler = BattleAnimSystem_GetAttacker(data->battleAnimSys);
        break;
    case EMITTER_TARGET_MODE_DEFENDER_2:
        data->startBattler = BattleAnimSystem_GetAttacker(data->battleAnimSys);
        data->endBattler = BattleAnimSystem_GetDefender(data->battleAnimSys);
        break;
    }

    GenericEmitterCallback_ApplyParams(emitter, data);
    Heap_Free(data);
}

s8 GenericEmitterCallback_GetDirectionForBattlers(GenericEmitterCallbackData *data)
{
    s8 dir = 1;
    int startType = BattleAnimUtil_GetBattlerType(data->battleAnimSys, data->startBattler);
    UNUSED(BattleAnimUtil_GetBattlerType(data->battleAnimSys, data->endBattler));

    switch (startType) {
    case BATTLER_TYPE_SOLO_PLAYER:
    default:
        break;
    case BATTLER_TYPE_SOLO_ENEMY:
        dir = -1;
        break;
    case BATTLER_TYPE_PLAYER_SIDE_SLOT_1:
        break;
    case BATTLER_TYPE_ENEMY_SIDE_SLOT_1:
        dir = -1;
        break;
    case BATTLER_TYPE_PLAYER_SIDE_SLOT_2:
        break;
    case BATTLER_TYPE_ENEMY_SIDE_SLOT_2:
        dir = -1;
        break;
    }

    return dir;
}

void GenericEmitterCallback_OffsetPositionForBattler(GenericEmitterCallbackData *data, int battler, VecFx32 *pos)
{
    VecFx32 offset = { 0, 0, 0 };
    int params[EMITTER_POS_EXPLICIT_PARAM_COUNT];
    int paramsUnused[EMITTER_POS_EXPLICIT_PARAM_COUNT];

    for (int battlerType = BATTLER_TYPE_SOLO_PLAYER; battlerType < BATTLER_TYPE_MAX; battlerType++) {
        if (battlerType == BattleAnimUtil_GetBattlerType(data->battleAnimSys, battler)) {
            BattleAnimSystem_GetExtraParams(data->battleAnimSys, params, EMITTER_POS_EXPLICIT_PARAM_COUNT);
        } else {
            BattleAnimSystem_GetExtraParams(data->battleAnimSys, paramsUnused, EMITTER_POS_EXPLICIT_PARAM_COUNT);
        }
    }

    data->dir = GenericEmitterCallback_GetDirectionForBattlers(data);
    VEC_Set(
        &offset,
        params[EMITTER_POS_EXPLICIT_PARAM_X],
        params[EMITTER_POS_EXPLICIT_PARAM_Y],
        params[EMITTER_POS_EXPLICIT_PARAM_Z]);

    if (params[EMITTER_POS_EXPLICIT_PARAM_FLIP] == BATTLE_PTCL_FLIP_DISABLE) {
        data->dir = 1;
    }

    offset.x *= data->dir;
    offset.y *= data->dir;
    offset.z *= data->dir;

    pos->x += offset.x;
    pos->y += offset.y;
    pos->z += offset.z;
}

void GenericEmitterCallback_OffsetPosition(GenericEmitterCallbackData *data, VecFx32 *pos)
{
    int params[EMITTER_POS_EXPLICIT_PARAM_COUNT];
    VecFx32 offset = { 0, 0, 0 };

    BattleAnimSystem_GetExtraParams(data->battleAnimSys, params, EMITTER_POS_EXPLICIT_PARAM_COUNT);
    data->dir = GenericEmitterCallback_GetDirectionForBattlers(data);
    VEC_Set(
        &offset,
        params[EMITTER_POS_EXPLICIT_PARAM_X],
        params[EMITTER_POS_EXPLICIT_PARAM_Y],
        params[EMITTER_POS_EXPLICIT_PARAM_Z]);

    if (params[EMITTER_POS_EXPLICIT_PARAM_FLIP] == BATTLE_PTCL_FLIP_DISABLE) {
        data->dir = 1;
    }

    offset.x *= data->dir;
    offset.y *= data->dir;
    offset.z *= data->dir;

    pos->x += offset.x;
    pos->y += offset.y;
    pos->z += offset.z;
}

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
