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

s8 BattleParticleUtil_GetSignFromBattler(BattleAnimSystem *system, int startBattler, int endBattler);

extern const VecFx32 sParticleCameraEye;

extern const VecFx32 sParticleCameraUp;

s8 BattleParticleUtil_GetSignFromBattler(BattleAnimSystem *system, int startBattler, int endBattler)
{
    s8 sign = +1;
    int startType = BattleAnimUtil_GetBattlerType(system, startBattler);
    int endType = BattleAnimUtil_GetBattlerType(system, endBattler);

    switch (startType) {
    case BATTLER_TYPE_SOLO_PLAYER:
    default:
        // sign = +1
        break;
    case BATTLER_TYPE_SOLO_ENEMY:
        sign = -1;
        break;
    case BATTLER_TYPE_PLAYER_SIDE_SLOT_1:
        // sign = +1
        break;
    case BATTLER_TYPE_ENEMY_SIDE_SLOT_1:
        sign = -1;
        break;
    case BATTLER_TYPE_PLAYER_SIDE_SLOT_2:
        // sign = +1
        break;
    case BATTLER_TYPE_ENEMY_SIDE_SLOT_2:
        sign = -1;
        break;
    }

    return sign;
}

void BattleAnimEmitterCb_Nop2(SPLEmitter *emitter)
{
    return;
}

void BattleAnimEmitterCb_SetPosToEnemy1(SPLEmitter *emitter)
{
    // Most likely a lot of code was commented out here, since most of the logic is redundant.
    // This function will always set the emitter position to the position of BATTLER_ENEMY_1.

    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    UNUSED(BattleAnimSystem_GetAttacker(system));
    UNUSED(BattleAnimSystem_GetDefender(system));
    int attacker = BATTLER_ENEMY_1;
    int defender = BATTLER_PLAYER_1;
    ParticleSystem *ps = BattleAnimSystem_GetCurrentParticleSystem(system);

    VecFx32 destination, attackerPos;
    if (BattleAnimUtil_GetBattlerSide(system, attacker) == BTLSCR_PLAYER) {
        BattleAnimUtil_GetBattlerWorldPos_Normal(system, attacker, &destination);
    } else {
        int attackerType = BattleAnimUtil_GetBattlerType(system, attacker);
        int opposingType = BattleAnimUtil_GetOpposingBattlerType(attackerType);
        enum CameraProjection projection = ParticleSystem_GetCameraProjection(ps);
        BOOL isContest = BattleAnimSystem_IsContest(system);

        BattleAnimUtil_GetBattlerTypeWorldPos_Normal(opposingType, &destination, isContest, projection);
        BattleAnimUtil_GetBattlerTypeWorldPos_Normal(attackerType, &attackerPos, isContest, projection);
    }

    SPLEmitter_SetPosX(emitter, destination.x);
    SPLEmitter_SetPosY(emitter, destination.y);
    SPLEmitter_SetPosZ(emitter, destination.z);

    // This entire part down here doesn't do anything because of the hardcoded attacker/defender above.
    VecFx32 up;
    BattleAnimUtil_GetUpVectorForBattler(attacker, &up);

    Camera *camera = ParticleSystem_GetCamera(ps);
    CameraAngle angle;

    switch (attacker) {
    case BATTLER_PLAYER_2:
    default:
        angle = Camera_GetAngle(camera);
        Camera_SetAngleAroundTarget(&angle, camera);
        break;
    case BATTLER_ENEMY_2:
        angle = Camera_GetAngle(camera);
        angle.x += DEG_TO_IDX(180) + 1;
        angle.y += DEG_TO_IDX(180) + 1;
        Camera_SetAngleAroundTarget(&angle, camera);
        break;
    }
}

void BattleAnimEmitterCb_SetPosToPlayer1(SPLEmitter *emitter)
{
    VecFx32 player1Pos, up;

    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    int defender = BattleAnimSystem_GetDefender(system);
    ParticleSystem *ps = BattleAnimSystem_GetCurrentParticleSystem(system);

    BattleAnimUtil_GetBattlerWorldPos_Normal(system, BATTLER_PLAYER_1, &player1Pos);

    SPLEmitter_SetPosX(emitter, player1Pos.x);
    SPLEmitter_SetPosY(emitter, player1Pos.y);
    SPLEmitter_SetPosZ(emitter, player1Pos.z);

    BattleAnimUtil_GetUpVectorForBattler(defender, &up);
    ParticleSystem_SetCameraUp(ps, &up);
}

void BattleAnimEmitterCb_SetPosToDefender(SPLEmitter *emitter)
{
    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    int defender = BattleAnimSystem_GetDefender(system);

    VecFx32 pos;
    BattleAnimUtil_GetBattlerWorldPos_Normal(system, defender, &pos);

    SPLEmitter_SetPosX(emitter, pos.x);
    SPLEmitter_SetPosY(emitter, pos.y);
    SPLEmitter_SetPosZ(emitter, pos.z);
}

void BattleAnimEmitterCb_SetPosToAttacker(SPLEmitter *emitter)
{
    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    int attacker = BattleAnimSystem_GetAttacker(system);

    VecFx32 pos;
    BattleAnimUtil_GetBattlerWorldPos_Normal(system, attacker, &pos);

    SPLEmitter_SetPosX(emitter, pos.x);
    SPLEmitter_SetPosY(emitter, pos.y);
    SPLEmitter_SetPosZ(emitter, pos.z);
}

void BattleAnimEmitterCb_SetPosToAttacker2(SPLEmitter *emitter)
{
    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    int attacker = BattleAnimSystem_GetAttacker(system);
    UNUSED(BattleAnimSystem_GetDefender(system));

    VecFx32 pos;
    BattleAnimUtil_GetBattlerWorldPos_Normal(system, attacker, &pos);

    SPLEmitter_SetPosX(emitter, pos.x);
    SPLEmitter_SetPosY(emitter, pos.y);
    SPLEmitter_SetPosZ(emitter, pos.z);
}

void BattleAnimEmitterCb_SetPosToAttackerSide(SPLEmitter *emitter)
{
    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    ParticleSystem *ps = BattleAnimSystem_GetCurrentParticleSystem(system);
    enum CameraProjection projection = ParticleSystem_GetCameraProjection(ps);
    int attacker = BattleAnimSystem_GetAttacker(system);
    int attackerSide = BattleAnimUtil_GetBattlerSide(system, attacker);

    int battler = (attackerSide == BTLSCR_PLAYER) ? BATTLER_PLAYER_1 : BATTLER_ENEMY_1;

    VecFx32 pos;
    BattleAnimUtil_GetBattlerTypeWorldPos_Normal(battler, &pos, BattleAnimSystem_IsContest(system), projection);

    SPLEmitter_SetPosX(emitter, pos.x);
    SPLEmitter_SetPosY(emitter, pos.y);
    SPLEmitter_SetPosZ(emitter, pos.z);
}

void BattleAnimEmitterCb_SetPosToDefenderSide(SPLEmitter *emitter)
{
    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    ParticleSystem *ps = BattleAnimSystem_GetCurrentParticleSystem(system);
    enum CameraProjection projection = ParticleSystem_GetCameraProjection(ps);
    int defender = BattleAnimSystem_GetDefender(system);
    int defenderSide = BattleAnimUtil_GetBattlerSide(system, defender);

    int battler = (defenderSide == BTLSCR_PLAYER) ? BATTLER_PLAYER_1 : BATTLER_ENEMY_1;

    VecFx32 pos;
    BattleAnimUtil_GetBattlerTypeWorldPos_Normal(battler, &pos, BattleAnimSystem_IsContest(system), projection);

    SPLEmitter_SetPosX(emitter, pos.x);
    SPLEmitter_SetPosY(emitter, pos.y);
    SPLEmitter_SetPosZ(emitter, pos.z);
}

#define ___ 0xFF

void BattleAnimEmitterCb_SetPosBasedOnBattlers(SPLEmitter *emitter);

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
