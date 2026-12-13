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

static void GenericEmitterCallback_ApplyParams(SPLEmitter *emitter, GenericEmitterCallbackData *data);
void GenericEmitterCallback_ApplyPosition(SPLEmitter *emitter, GenericEmitterCallbackData *data);
void GenericEmitterCallback_ApplyAxis(SPLEmitter *emitter, GenericEmitterCallbackData *data);
static void GenericEmitterCallback_ApplyBehavior(SPLEmitter *emitter, GenericEmitterCallbackData *data);
static void GenericEmitterCallback_ApplyCamera(SPLEmitter *emitter, GenericEmitterCallbackData *data);
static void GenericEmitterCallback_ApplyPriority(SPLEmitter *emitter, GenericEmitterCallbackData *data);
void GenericEmitterCallback_OffsetPositionForBattler(GenericEmitterCallbackData *data, int battler, VecFx32 *pos);
void GenericEmitterCallback_OffsetPosition(GenericEmitterCallbackData *data, VecFx32 *pos);

void GenericEmitterCallback_ApplyParams(SPLEmitter *emitter, GenericEmitterCallbackData *data);

void GenericEmitterCallback_GetDefenderSidePosition(SPLEmitter *emitter, GenericEmitterCallbackData *data, VecFx32 *pos);

void GenericEmitterCallback_GetAttackerSidePosition(SPLEmitter *emitter, GenericEmitterCallbackData *data, VecFx32 *pos);

void GenericEmitterCallback_ApplyPosition(SPLEmitter *emitter, GenericEmitterCallbackData *data)
{
    VecFx32 pos;

    switch (data->params[GENERIC_EMITTER_CALLBACK_PARAM_POSITION]) {
    case EMITTER_POS_NONE:
        break;
    case EMITTER_POS_NORMAL_START:
        BattleAnimUtil_GetBattlerWorldPos_Normal(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_NORMAL_END:
        BattleAnimUtil_GetBattlerWorldPos_Normal(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_BEAM1_START:
        BattleAnimUtil_GetBattlerWorldPos_Beam1(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_BEAM1_END:
        BattleAnimUtil_GetBattlerWorldPos_Beam1(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_BEAM2_START:
        BattleAnimUtil_GetBattlerWorldPos_Beam2(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_BEAM2_END:
        BattleAnimUtil_GetBattlerWorldPos_Beam2(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_BEAM3_START:
        BattleAnimUtil_GetBattlerWorldPos_Beam3(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_BEAM3_END:
        BattleAnimUtil_GetBattlerWorldPos_Beam3(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_HYPNOSIS_START:
        BattleAnimUtil_GetBattlerWorldPos_Hypnosis(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_HYPNOSIS_END:
        BattleAnimUtil_GetBattlerWorldPos_Hypnosis(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_TRI_ATTACK_START:
        BattleAnimUtil_GetBattlerWorldPos_TriAttack(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_TRI_ATTACK_END:
        BattleAnimUtil_GetBattlerWorldPos_TriAttack(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_HYDRO_CANNON_START:
        BattleAnimUtil_GetBattlerWorldPos_HydroCannon(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_HYDRO_CANNON_END:
        BattleAnimUtil_GetBattlerWorldPos_HydroCannon(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_HYPER_VOICE_START:
        BattleAnimUtil_GetBattlerWorldPos_HyperVoice(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_HYPER_VOICE_END:
        BattleAnimUtil_GetBattlerWorldPos_HyperVoice(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_GRASS_WHISTLE_START:
        BattleAnimUtil_GetBattlerWorldPos_GrassWhistle(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_GRASS_WHISTLE_END:
        BattleAnimUtil_GetBattlerWorldPos_GrassWhistle(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_DRAGON_PULSE_START:
        BattleAnimUtil_GetBattlerWorldPos_DragonPulse(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_DRAGON_PULSE_END:
        BattleAnimUtil_GetBattlerWorldPos_DragonPulse(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_HYDRO_PUMP_START:
        BattleAnimUtil_GetBattlerWorldPos_HydroPump(data->battleAnimSys, data->startBattler, &pos);
        break;
    case EMITTER_POS_HYDRO_PUMP_END:
        BattleAnimUtil_GetBattlerWorldPos_HydroPump(data->battleAnimSys, data->endBattler, &pos);
        break;
    case EMITTER_POS_EXPLICIT: {
        int params[EMITTER_POS_EXPLICIT_PARAM_COUNT];

        BattleAnimSystem_GetExtraParams(data->battleAnimSys, params, EMITTER_POS_EXPLICIT_PARAM_COUNT);
        data->dir = GenericEmitterCallback_GetDirectionForBattlers(data);
        VEC_Set(
            &pos,
            params[EMITTER_POS_EXPLICIT_PARAM_X],
            params[EMITTER_POS_EXPLICIT_PARAM_Y],
            params[EMITTER_POS_EXPLICIT_PARAM_Z]);

        if (params[EMITTER_POS_EXPLICIT_PARAM_FLIP] == BATTLE_PTCL_FLIP_DISABLE) {
            data->dir = 1;
        }

        pos.x *= data->dir;
        pos.y *= data->dir;
    } break;
    case EMITTER_POS_NORMAL_OFFSET_START:
        BattleAnimUtil_GetBattlerWorldPos_Normal(data->battleAnimSys, data->startBattler, &pos);
        GenericEmitterCallback_OffsetPosition(data, &pos);
        break;
    case EMITTER_POS_NORMAL_OFFSET_END:
        BattleAnimUtil_GetBattlerWorldPos_Normal(data->battleAnimSys, data->endBattler, &pos);
        GenericEmitterCallback_OffsetPosition(data, &pos);
        break;
    case EMITTER_POS_NORMAL_OFFSET_EX_START:
        BattleAnimUtil_GetBattlerWorldPos_Normal(data->battleAnimSys, data->startBattler, &pos);
        GenericEmitterCallback_OffsetPositionForBattler(data, data->startBattler, &pos);
        break;
    case EMITTER_POS_NORMAL_OFFSET_EX_END:
        BattleAnimUtil_GetBattlerWorldPos_Normal(data->battleAnimSys, data->endBattler, &pos);
        GenericEmitterCallback_OffsetPositionForBattler(data, data->endBattler, &pos);
        break;
    case EMITTER_POS_ATTACKER_SIDE:
        GenericEmitterCallback_GetAttackerSidePosition(emitter, data, &pos);
        GenericEmitterCallback_OffsetPosition(data, &pos);
        break;
    case EMITTER_POS_DEFENDER_SIDE:
        GenericEmitterCallback_GetDefenderSidePosition(emitter, data, &pos);
        GenericEmitterCallback_OffsetPosition(data, &pos);
        break;
    case EMITTER_POS_SPECIAL_CONTEST_1:
        VEC_Set(&pos, FX32_CONST(2.8047), 0, 0);
        break;
    case EMITTER_POS_SPECIAL_CONTEST_2:
        VEC_Set(&pos, FX32_CONST(-1.2207), FX32_CONST(-1.4648), 0);
        break;
    case EMITTER_POS_SPECIAL_DESTINY_BOND:
        BattleAnimUtil_GetBattlerWorldPos_Normal(data->battleAnimSys, data->startBattler, &pos);
        break;

    case EMITTER_POS_SPECIAL_BUBBLE: {
        int xyPos[BATTLER_TYPE_MAX][2] = {
            [BATTLER_TYPE_SOLO_PLAYER] = { FX32_CONST(-1.4063), FX32_CONST(-1.0625) },
            [BATTLER_TYPE_SOLO_ENEMY] = { FX32_CONST(2.3164), FX32_CONST(-0.4844) },
            [BATTLER_TYPE_PLAYER_SIDE_SLOT_1] = { FX32_CONST(-2.871), FX32_CONST(0.8008) },
            [BATTLER_TYPE_ENEMY_SIDE_SLOT_1] = { FX32_CONST(3.3613), FX32_CONST(-0.3574) },
            [BATTLER_TYPE_PLAYER_SIDE_SLOT_2] = { FX32_CONST(-1.3125), FX32_CONST(-0.6855) },
            [BATTLER_TYPE_ENEMY_SIDE_SLOT_2] = { FX32_CONST(1.7051), FX32_CONST(0.502) }
        };

        int battlerType = BattleAnimUtil_GetBattlerType(data->battleAnimSys, data->startBattler);
        VEC_Set(&pos, xyPos[battlerType][0], xyPos[battlerType][1], 0);
    } break;
    case EMITTER_POS_SPECIAL_BATON_PASS: {
        int xyPos[BATTLER_TYPE_MAX + 1][2] = {
            [BATTLER_TYPE_SOLO_PLAYER] = { FX32_CONST(-2.6904), FX32_CONST(-0.8516) },
            [BATTLER_TYPE_SOLO_ENEMY] = { FX32_CONST(2.6562), FX32_CONST(1.8691) },
            [BATTLER_TYPE_PLAYER_SIDE_SLOT_1] = { FX32_CONST(-3.6768), FX32_CONST(-0.7715) },
            [BATTLER_TYPE_ENEMY_SIDE_SLOT_1] = { FX32_CONST(3.662), FX32_CONST(1.7676) },
            [BATTLER_TYPE_PLAYER_SIDE_SLOT_2] = { FX32_CONST(-2.0078), FX32_CONST(-1.125) },
            [BATTLER_TYPE_ENEMY_SIDE_SLOT_2] = { FX32_CONST(2.0566), FX32_CONST(2.1719) },
            [BATTLER_TYPE_MAX] = { FX32_CONST(3.662), FX32_CONST(-0.6719) }, // Contest
        };

        int battlerType;
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            battlerType = BATTLER_TYPE_MAX;
        } else {
            battlerType = BattleAnimUtil_GetBattlerType(data->battleAnimSys, data->startBattler);
        }

        VEC_Set(&pos, xyPos[battlerType][0], xyPos[battlerType][1], 0);
    } break;
    case EMITTER_POS_SPECIAL_DRAGON_BREATH: {
        int xyPos[BATTLER_TYPE_MAX + 1][2] = {
            [BATTLER_TYPE_SOLO_PLAYER] = { FX32_CONST(-1.125), FX32_CONST(-1.0938) },
            [BATTLER_TYPE_SOLO_ENEMY] = { FX32_CONST(1.8613), FX32_CONST(0.5488) },
            [BATTLER_TYPE_PLAYER_SIDE_SLOT_1] = { FX32_CONST(-2.2031), FX32_CONST(-0.7368) },
            [BATTLER_TYPE_ENEMY_SIDE_SLOT_1] = { FX32_CONST(3.1875), FX32_CONST(0.6875) },
            [BATTLER_TYPE_PLAYER_SIDE_SLOT_2] = { FX32_CONST(-0.5938), FX32_CONST(-1.1719) },
            [BATTLER_TYPE_ENEMY_SIDE_SLOT_2] = { FX32_CONST(1.5156), FX32_CONST(0.9375) },
            [BATTLER_TYPE_MAX] = { FX32_CONST(1.7266), FX32_CONST(-0.8906) }
        };

        int battlerType;
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            battlerType = BATTLER_TYPE_MAX;
        } else {
            battlerType = BattleAnimUtil_GetBattlerType(data->battleAnimSys, data->startBattler);
        }

        VEC_Set(&pos, xyPos[battlerType][0], xyPos[battlerType][1], 0);
    } break;
    }

    data->position = pos;

    SPLEmitter_SetPosX(emitter, pos.x);
    SPLEmitter_SetPosY(emitter, pos.y);
    SPLEmitter_SetPosZ(emitter, pos.z);
}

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
