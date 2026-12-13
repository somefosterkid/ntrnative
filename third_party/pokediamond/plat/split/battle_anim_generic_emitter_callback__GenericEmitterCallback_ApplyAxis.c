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
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 EmitterAxisConfigs1[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX] __asm__("dp_battle_anim_generic_emitter_callback_EmitterAxisConfigs1");
#else
extern const VecFx32 EmitterAxisConfigs1[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 EmitterAxisConfigs2[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX] __asm__("dp_battle_anim_generic_emitter_callback_EmitterAxisConfigs2");
#else
extern const VecFx32 EmitterAxisConfigs2[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 EmitterAxisConfigs3[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX] __asm__("dp_battle_anim_generic_emitter_callback_EmitterAxisConfigs3");
#else
extern const VecFx32 EmitterAxisConfigs3[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 EmitterAxisConfigs4[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX] __asm__("dp_battle_anim_generic_emitter_callback_EmitterAxisConfigs4");
#else
extern const VecFx32 EmitterAxisConfigs4[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 EmitterAxisConfigs5[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX] __asm__("dp_battle_anim_generic_emitter_callback_EmitterAxisConfigs5");
#else
extern const VecFx32 EmitterAxisConfigs5[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 EmitterAxisConfigs6[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX] __asm__("dp_battle_anim_generic_emitter_callback_EmitterAxisConfigs6");
#else
extern const VecFx32 EmitterAxisConfigs6[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 EmitterAxisConfigs7[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX] __asm__("dp_battle_anim_generic_emitter_callback_EmitterAxisConfigs7");
#else
extern const VecFx32 EmitterAxisConfigs7[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
extern const VecFx32 EmitterAxisConfigs8[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX] __asm__("dp_battle_anim_generic_emitter_callback_EmitterAxisConfigs8");
#else
extern const VecFx32 EmitterAxisConfigs8[BATTLER_TYPE_MAX][BATTLER_TYPE_MAX];
#endif

void GenericEmitterCallback_ApplyAxis(SPLEmitter *emitter, GenericEmitterCallbackData *data)
{
    VecFx16 axis;

    int st = BattleAnimUtil_GetBattlerType(data->battleAnimSys, data->startBattler);
    int et = BattleAnimUtil_GetBattlerType(data->battleAnimSys, data->endBattler);

    switch (data->params[GENERIC_EMITTER_CALLBACK_PARAM_AXIS]) {
    case EMITTER_AXIS_NONE:
        VEC_Fx16Set(&axis, 0, 0, 0);
        break;
    case EMITTER_AXIS_START_TO_END_1A:
    case EMITTER_AXIS_START_TO_END_1B:
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            if (data->params[GENERIC_EMITTER_CALLBACK_PARAM_TARGET_MODE] == EMITTER_TARGET_MODE_DEFENDER) {
                VEC_Fx16Set(&axis, FX16_CONST(-0.8145), FX16_CONST(0.4492), FX16_CONST(0.1797));
            } else {
                VEC_Fx16Set(&axis, FX16_CONST(0.5703), FX16_CONST(-0.3516), FX16_CONST(0.1797));
            }
        } else {
            VEC_Fx16Set(
                &axis,
                EmitterAxisConfigs1[st][et].x,
                EmitterAxisConfigs1[st][et].y,
                EmitterAxisConfigs1[st][et].z / 2);
        }
        break;
    case EMITTER_AXIS_START_TO_END_SIDE_1:
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            VEC_Fx16Set(&axis, -EmitterAxisConfigs1[st][et].x, EmitterAxisConfigs1[st][et].y, EmitterAxisConfigs1[st][et].z / 2);
        } else {
            if (BattleAnimUtil_GetBattlerSide(data->battleAnimSys, data->startBattler) == BattleAnimUtil_GetBattlerSide(data->battleAnimSys, data->endBattler)) {
                VEC_Fx16Set(
                    &axis,
                    EmitterAxisConfigs1[st][et].x,
                    EmitterAxisConfigs1[st][et].y,
                    EmitterAxisConfigs1[st][et].z / 2);
            } else if (BattleAnimUtil_GetBattlerSide(data->battleAnimSys, data->startBattler) == BTLSCR_PLAYER) {
                VEC_Fx16Set(&axis, 0xEC0, 0x840, 0x5FC);
            } else {
                VEC_Fx16Set(&axis, -0x1084, -0xAA8, 0x5FC);
            }
        }
        break;
    case EMITTER_AXIS_START_TO_END_SIDE_2:
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            VEC_Fx16Set(&axis, -EmitterAxisConfigs1[st][et].x, EmitterAxisConfigs1[st][et].y, EmitterAxisConfigs1[st][et].z / 2);
        } else {
            if (BattleAnimUtil_GetBattlerSide(data->battleAnimSys, data->startBattler) == BattleAnimUtil_GetBattlerSide(data->battleAnimSys, data->endBattler)) {
                VEC_Fx16Set(
                    &axis,
                    EmitterAxisConfigs1[st][et].x,
                    EmitterAxisConfigs1[st][et].y,
                    EmitterAxisConfigs1[st][et].z / 2);
            } else if (BattleAnimUtil_GetBattlerSide(data->battleAnimSys, data->startBattler) == BTLSCR_PLAYER) {
                VEC_Fx16Set(&axis, 0xEC0, 0x840, 0x5FC);
            } else {
                VEC_Fx16Set(&axis, -0x1084, -0xAA8, 0x5FC);
            }
        }
        break;
    case EMITTER_AXIS_START_TO_END_2A:
    case EMITTER_AXIS_START_TO_END_2B:
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            if (data->params[GENERIC_EMITTER_CALLBACK_PARAM_TARGET_MODE] == EMITTER_TARGET_MODE_DEFENDER) {
                VEC_Fx16Set(&axis, FX16_CONST(-0.5703), FX16_CONST(0.3516), FX16_CONST(0.1797));
            } else {
                VEC_Fx16Set(&axis, FX16_CONST(0.5703), FX16_CONST(-0.3516), FX16_CONST(0.1797));
            }
        } else {
            VEC_Fx16Set(&axis, EmitterAxisConfigs2[st][et].x, EmitterAxisConfigs2[st][et].y, EmitterAxisConfigs2[st][et].z / 2);
        }
        break;
    case EMITTER_AXIS_START_TO_END_3A:
    case EMITTER_AXIS_START_TO_END_3B:
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            VEC_Fx16Set(&axis, FX16_CONST(-0.5703), FX16_CONST(0.3516), FX16_CONST(0.1797));
        } else {
            // Should probably be EmitterAxisConfigs3 for y and z as well
            VEC_Fx16Set(&axis, EmitterAxisConfigs3[st][et].x, EmitterAxisConfigs2[st][et].y, EmitterAxisConfigs2[st][et].z / 2);
        }
        break;
    case EMITTER_AXIS_START_TO_END_4A:
    case EMITTER_AXIS_START_TO_END_4B:
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            VEC_Fx16Set(&axis, FX16_CONST(-0.7168), FX16_CONST(0.3516), FX16_CONST(0.1797));
        } else {
            VEC_Fx16Set(&axis, EmitterAxisConfigs4[st][et].x, EmitterAxisConfigs4[st][et].y, EmitterAxisConfigs4[st][et].z);
        }
        break;
    case EMITTER_AXIS_START_TO_END_5A:
    case EMITTER_AXIS_START_TO_END_5B:
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            VEC_Fx16Set(&axis, FX16_CONST(-0.5703), FX16_CONST(0.3516), FX16_CONST(0.1797));
        } else {
            VEC_Fx16Set(&axis, EmitterAxisConfigs5[st][et].x, EmitterAxisConfigs5[st][et].y, EmitterAxisConfigs5[st][et].z);
        }
        break;
    case EMITTER_AXIS_START_TO_END_6A:
    case EMITTER_AXIS_START_TO_END_6B:
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            VEC_Fx16Set(&axis, FX16_CONST(-0.5703), FX16_CONST(0.3516), FX16_CONST(0.1797));
        } else {
            VEC_Fx16Set(&axis, EmitterAxisConfigs6[st][et].x, EmitterAxisConfigs6[st][et].y, EmitterAxisConfigs6[st][et].z);
        }
        break;
    case EMITTER_AXIS_START_TO_END_7A:
    case EMITTER_AXIS_START_TO_END_7B:
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            VEC_Fx16Set(&axis, FX16_CONST(-0.5703), FX16_CONST(0.3516), FX16_CONST(0.1797));
        } else {
            VEC_Fx16Set(&axis, EmitterAxisConfigs7[st][et].x, EmitterAxisConfigs7[st][et].y, EmitterAxisConfigs7[st][et].z);
        }
        break;
    case EMITTER_AXIS_START_TO_END_8A:
    case EMITTER_AXIS_START_TO_END_8B:
        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            VEC_Fx16Set(&axis, FX16_CONST(-1.0586), FX16_CONST(0.3516), FX16_CONST(0.1797));
        } else {
            VEC_Fx16Set(&axis, EmitterAxisConfigs8[st][et].x, EmitterAxisConfigs8[st][et].y, EmitterAxisConfigs8[st][et].z);
        }
        break;
    case EMITTER_AXIS_START_TO_END_SP_1:
    case EMITTER_AXIS_START_TO_END_SP_2: {
        int i;
        int p_e[EMITTER_POS_EXPLICIT_PARAM_COUNT];
        int p1_e1[EMITTER_POS_EXPLICIT_PARAM_COUNT];
        int p1_p2[EMITTER_POS_EXPLICIT_PARAM_COUNT];
        int p1_e2[EMITTER_POS_EXPLICIT_PARAM_COUNT];
        int p2_p1[EMITTER_POS_EXPLICIT_PARAM_COUNT];
        int p2_e1[EMITTER_POS_EXPLICIT_PARAM_COUNT];
        int p2_e2[EMITTER_POS_EXPLICIT_PARAM_COUNT];
        int axisConfigs[7][EMITTER_POS_EXPLICIT_PARAM_COUNT] = {
            { FX32_CONST(0.7754), FX32_CONST(0.4785), FX32_CONST(-0.0723), BATTLE_PTCL_FLIP_ENABLE }, // p->e
            { FX32_CONST(0.789), FX32_CONST(0.3906), FX32_CONST(0.3828), BATTLE_PTCL_FLIP_ENABLE }, // p1->e1
            { FX32_CONST(1.461), FX32_CONST(0.6094), FX32_CONST(1.5156), BATTLE_PTCL_FLIP_ENABLE }, // p1->p2
            { FX32_CONST(0.6562), FX32_CONST(0.3438), FX32_CONST(0.375), BATTLE_PTCL_FLIP_ENABLE }, // p1->e2
            { FX32_CONST(-0.2188), FX32_CONST(0.0938), FX32_CONST(0.1953), BATTLE_PTCL_FLIP_ENABLE }, // p2->p1
            { FX32_CONST(0.5703), FX32_CONST(0.3516), FX32_CONST(0.1797), BATTLE_PTCL_FLIP_ENABLE }, // p2->e1
            { FX32_CONST(0.461), FX32_CONST(0.4531), FX32_CONST(0.4297), BATTLE_PTCL_FLIP_ENABLE }, // p2->e2
        };

        int contestConfig[EMITTER_POS_EXPLICIT_PARAM_COUNT] = {
            FX32_CONST(-0.5703),
            FX32_CONST(0.3516),
            FX32_CONST(0.1797),
            BATTLE_PTCL_FLIP_ENABLE,
        };

        for (i = 0; i < EMITTER_POS_EXPLICIT_PARAM_COUNT; i++) {
            p_e[i] = axisConfigs[0][i];
            p1_e1[i] = axisConfigs[1][i];
            p1_p2[i] = axisConfigs[2][i];
            p1_e2[i] = axisConfigs[3][i];
            p2_p1[i] = axisConfigs[4][i];
            p2_e1[i] = axisConfigs[5][i];
            p2_e2[i] = axisConfigs[6][i];
        }

        if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
            for (i = 0; i < EMITTER_POS_EXPLICIT_PARAM_COUNT; i++) {
                p_e[i] = contestConfig[i];
                p1_e1[i] = contestConfig[i];
                p1_p2[i] = contestConfig[i];
                p1_e2[i] = contestConfig[i];
                p2_p1[i] = contestConfig[i];
                p2_e1[i] = contestConfig[i];
                p2_e2[i] = contestConfig[i];
            }
        }

        switch (st) {
        case BATTLER_TYPE_SOLO_PLAYER:
        default:
            VEC_Fx16Set(&axis, p_e[0], p_e[1], p_e[2]);
            break;
        case BATTLER_TYPE_SOLO_ENEMY:
            if (p_e[3] == BATTLE_PTCL_FLIP_DISABLE) {
                VEC_Fx16Set(&axis, p_e[0], p_e[1], p_e[2]);
            } else {
                VEC_Fx16Set(&axis, -p_e[0], -p_e[1], -p_e[2]);
            }
            break;
        case BATTLER_TYPE_PLAYER_SIDE_SLOT_1:
            if (et == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                VEC_Fx16Set(&axis, p1_e1[0], p1_e1[1], p1_e1[2]);
            } else if (et == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
                VEC_Fx16Set(&axis, p1_e2[0], p1_e2[1], p1_e2[2]);
            } else {
                VEC_Fx16Set(&axis, p1_p2[0], p1_p2[1], p1_p2[2]);
            }
            break;
        case BATTLER_TYPE_ENEMY_SIDE_SLOT_1:
            if (et == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
                if (p1_e1[3] == BATTLE_PTCL_FLIP_DISABLE) {
                    VEC_Fx16Set(&axis, p1_e1[0], p1_e1[1], p1_e1[2]);
                } else {
                    VEC_Fx16Set(&axis, -p1_e1[0], -p1_e1[1], -p1_e1[2]);
                }
            } else if (et == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
                if (p1_p2[3] == BATTLE_PTCL_FLIP_DISABLE) {
                    VEC_Fx16Set(&axis, -p2_p1[0], -p2_p1[1], -p2_p1[2]);
                } else {
                    VEC_Fx16Set(&axis, p2_p1[0], p2_p1[1], p2_p1[2]);
                }
            } else {
                if (p2_e1[3] == BATTLE_PTCL_FLIP_DISABLE) {
                    VEC_Fx16Set(&axis, p2_e1[0], p2_e1[1], p2_e1[2]);
                } else {
                    VEC_Fx16Set(&axis, -p2_e1[0], -p2_e1[1], -p2_e1[2]);
                }
            }
            break;
        case BATTLER_TYPE_PLAYER_SIDE_SLOT_2:
            if (et == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                VEC_Fx16Set(&axis, p2_e1[0], p2_e1[1], p2_e1[2]);
            } else if (et == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
                VEC_Fx16Set(&axis, p2_e2[0], p2_e2[1], p2_e2[2]);
            } else {
                VEC_Fx16Set(&axis, p2_p1[0], p2_p1[1], p2_p1[2]);
            }
            break;
        case BATTLER_TYPE_ENEMY_SIDE_SLOT_2:
            if (et == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
                if (p1_e1[3] == BATTLE_PTCL_FLIP_DISABLE) {
                    VEC_Fx16Set(&axis, p2_p1[0], p2_p1[1], p2_p1[2]);
                } else {
                    VEC_Fx16Set(&axis, -p2_p1[0], -p2_p1[1], -p2_p1[2]);
                }
            } else if (et == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
                if (p1_e1[3] == BATTLE_PTCL_FLIP_DISABLE) {
                    VEC_Fx16Set(&axis, p1_e2[0], p1_e2[1], p1_e2[2]);
                } else {
                    VEC_Fx16Set(&axis, -p1_e2[0], -p1_e2[1], -p1_e2[2]);
                }
            } else {
                if (p1_e1[3] == BATTLE_PTCL_FLIP_DISABLE) {
                    VEC_Fx16Set(&axis, p2_e2[0], p2_e2[1], p2_e2[2]);
                } else {
                    VEC_Fx16Set(&axis, -p2_e2[0], -p2_e2[1], -p2_e2[2]);
                }
            }
            break;
        }
    } break;
    case EMITTER_AXIS_FIXED_1:
        VEC_Fx16Set(&axis, FX32_CONST(-0.1953), FX32_CONST(0.293), FX32_CONST(0.122));
        break;
    case EMITTER_AXIS_FIXED_2:
        VEC_Fx16Set(&axis, FX32_CONST(-0.8325), FX32_CONST(-0.6455), FX32_CONST(0.0));
        break;
    case EMITTER_AXIS_FIXED_3:
        VEC_Fx16Set(&axis, FX32_CONST(-0.8398), FX32_CONST(0.4766), FX32_CONST(0.0));
        break;
    case EMITTER_AXIS_FIXED_PER_SIDE:
        if (BattleAnimUtil_GetBattlerSide(data->battleAnimSys, data->startBattler) == BTLSCR_PLAYER) {
            VEC_Fx16Set(&axis, FX32_CONST(0.9219), FX32_CONST(0.5156), FX32_CONST(0.0));
        } else {
            VEC_Fx16Set(&axis, FX32_CONST(-1.4648), FX32_CONST(-0.537), FX32_CONST(0.0));
        }
        break;
    case EMITTER_AXIS_FIXED_PER_TYPE: {
        int startType;
        int axisConfigs[BATTLER_TYPE_MAX][2] = {
            [BATTLER_TYPE_SOLO_PLAYER] = { FX32_CONST(0.6992), FX32_CONST(0.916) },
            [BATTLER_TYPE_SOLO_ENEMY] = { FX32_CONST(-0.7188), FX32_CONST(0.3555) },
            [BATTLER_TYPE_PLAYER_SIDE_SLOT_1] = { FX32_CONST(0.6934), FX32_CONST(-0.2085) },
            [BATTLER_TYPE_ENEMY_SIDE_SLOT_1] = { FX32_CONST(-0.918), FX32_CONST(-0.6191) },
            [BATTLER_TYPE_PLAYER_SIDE_SLOT_2] = { FX32_CONST(0.5586), FX32_CONST(0.588) },
            [BATTLER_TYPE_ENEMY_SIDE_SLOT_2] = { FX32_CONST(-0.8086), FX32_CONST(-0.6777) },
        };

        startType = BattleAnimUtil_GetBattlerType(data->battleAnimSys, data->startBattler);
        VEC_Fx16Set(&axis, axisConfigs[startType][0], axisConfigs[startType][1], 0);
    } break;
    }

    SPLEmitter_SetAxis(emitter, &axis);
}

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
