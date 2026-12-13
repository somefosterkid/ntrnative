#include "battle_anim/emitter_callbacks.h"

#include "nitro/fx/fx.h"
#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_anim.h"

#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"
#include "global/utility.h"

#include "battle_script_battlers.h"
#include "camera.h"
#include "fx_util.h"
#include "math_util.h"
#include "particle_system.h"
#include "spl.h"

static s8 BattleParticleUtil_GetSignFromBattler(BattleAnimSystem *system, int startBattler, int endBattler);

extern const VecFx32 sParticleCameraEye;

extern const VecFx32 sParticleCameraUp;

s8 BattleParticleUtil_GetSignFromBattler(BattleAnimSystem *system, int startBattler, int endBattler);

void BattleAnimEmitterCb_Nop2(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetPosToEnemy1(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetPosToPlayer1(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetPosToDefender(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetPosToAttacker(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetPosToAttacker2(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetPosToAttackerSide(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetPosToDefenderSide(SPLEmitter *emitter);

#define ___ 0xFF

void BattleAnimEmitterCb_SetPosBasedOnBattlers(SPLEmitter *emitter)
{
    s16 unused[6] = { 0, 0, 0, 0, 0, 0 };

    // clang-format off
    s16 posTableX[6][6] = {
        /*Akt/Def  Pl   Em   P1   E1   P2   E2 */
        /* P1 */ {   0,   0, ___, ___, ___, ___ },
        /* E1 */ {   0,   0, ___, ___, ___, ___ },
        /* P1 */ { ___, ___, ___, -16, ___, -16 },
        /* E1 */ { ___, ___, +32, ___, +32, ___ },
        /* P2 */ { ___, ___, ___, +16, ___,  +4 },
        /* E2 */ { ___, ___, -16, ___,   0, ___ }
    };
    s16 posTableY[6][6] = {
        /*Akt/Def  Pl   Em   P1   E1   P2   E2 */
        /* P1 */ {   0,   0, ___, ___, ___, ___ },
        /* E1 */ {   0,   0, ___, ___, ___, ___ },
        /* P1 */ { ___, ___, ___, +16, ___, +16 },
        /* E1 */ { ___, ___,   0, ___,   0, ___ },
        /* P2 */ { ___, ___, ___,   0, ___,   0 },
        /* E2 */ { ___, ___, +24, ___, +24, ___ }
    };
    // clang-format on

    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    int attacker = BattleAnimSystem_GetAttacker(system);
    int defender = BattleAnimSystem_GetDefender(system);
    int attackerType = BattleAnimUtil_GetBattlerType(system, attacker);
    int defenderType = BattleAnimUtil_GetBattlerType(system, defender);
    int posX = BATTLE_PARTICLE_SCREEN_TO_WORLD(posTableX[attackerType][defenderType]);
    int posY = BATTLE_PARTICLE_SCREEN_TO_WORLD(posTableY[attackerType][defenderType]);

    VecFx32 pos;
    VEC_Set(&pos, posX, posY, 0);

    SPLEmitter_SetPosX(emitter, pos.x);
    SPLEmitter_SetPosY(emitter, pos.y);
    SPLEmitter_SetPosZ(emitter, pos.z);
}

#undef ___

void BattleParticleUtil_ApplySignToVector(int mode, s8 sign, VecFx32 *vec);

void BattleParticleUtil_SetConvergenceTarget(BattleAnimSystem *system, SPLEmitter *emitter, int attacker, int defender, int mode, s8 sign, VecFx32 *emitterPos);

void BattleParticleUtil_SetMagnetTarget(BattleAnimSystem *system, SPLEmitter *emitter, int attacker, int defender, int mode, s8 sign, VecFx32 *emitterPos);

static inline BOOL BattleParticleUtil_GetExtraParamVec3(BattleAnimSystem *system, VecFx32 *out)
{
    return BattleAnimSystem_GetExtraParams(system, (int *)out, 3);
}

void BattleParticleUtil_SetEmitterAxisPosEx(BattleAnimSystem *system, SPLEmitter *emitter, int attacker, int defender, int behaviorMode, int targetMode);

void BattleParticleUtil_SetEmitterAxisPos(SPLEmitter *emitter, int behaviorMode, int targetMode);

void BattleAnimEmitterCb_SetAxisAndPos(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPos_ConvergeDefault(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPos_ConvergeCenter(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPos_ConvergeDefender(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPos_ConvergeAttacker(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPos_ConvergeExplicit(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPos_MagnetDefault(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPos_MagnetCenter(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPos_MagnetDefender(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPos_MagnetAttacker(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPos_MagnetExplicit(SPLEmitter *emitter);

void BattleAnimEmitterCb_SetAxisAndPosReverse(SPLEmitter *emitter);
