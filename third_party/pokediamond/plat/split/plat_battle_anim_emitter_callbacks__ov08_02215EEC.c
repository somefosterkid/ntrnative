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

void BattleAnimEmitterCb_SetPosBasedOnBattlers(SPLEmitter *emitter);

#undef ___

void BattleParticleUtil_ApplySignToVector(int mode, s8 sign, VecFx32 *vec)
{
    fx32 *px = &vec->x;
    fx32 *py = &vec->y;
    fx32 *pz = &vec->z;

    switch (mode) {
    case BATTLE_PTCL_SIGN_MODE_NONE:
        break;
    case BATTLE_PTCL_SIGN_MODE_X:
        (*px) *= sign;
        break;
    case BATTLE_PTCL_SIGN_MODE_Y:
        (*py) *= sign;
        break;
    case BATTLE_PTCL_SIGN_MODE_Z:
        (*pz) *= sign;
        break;
    case BATTLE_PTCL_SIGN_MODE_XY:
        (*px) *= sign;
        (*py) *= sign;
        break;
    case BATTLE_PTCL_SIGN_MODE_XZ:
        (*px) *= sign;
        (*pz) *= sign;
        break;
    case BATTLE_PTCL_SIGN_MODE_YZ:
        (*py) *= sign;
        (*pz) *= sign;
        break;
    case BATTLE_PTCL_SIGN_MODE_XYZ:
        (*px) *= sign;
        (*py) *= sign;
        (*pz) *= sign;
        break;
    }
}

void BattleParticleUtil_SetConvergenceTarget(BattleAnimSystem *system, SPLEmitter *emitter, int attacker, int defender, int mode, s8 sign, VecFx32 *emitterPos)
{
    VecFx32 target = { 0, 0, 0 };

    switch (mode) {
    case BATTLE_PTCL_TARGET_MODE_ORIGIN:
        break;
    case BATTLE_PTCL_TARGET_MODE_SIGN:
        ParticleSystem_GetEmitterConvergenceTarget(emitter, &target);
        target.x *= sign;
        target.y *= sign;
        target.z *= sign;
        break;
    case BATTLE_PTCL_TARGET_MODE_CENTER:
        target.x = BATTLE_3D_CENTER_X * sign;
        target.y = BATTLE_3D_CENTER_Y * sign;
        target.z = BATTLE_3D_CENTER_Z * sign;
        break;
    case BATTLE_PTCL_TARGET_MODE_DEFENDER:
        BattleAnimUtil_GetBattlerWorldPos_Normal(system, defender, &target);
        break;
    case BATTLE_PTCL_TARGET_MODE_ATTACKER:
        BattleAnimUtil_GetBattlerWorldPos_Normal(system, attacker, &target);
        break;
    case BATTLE_PTCL_TARGET_MODE_EXPLICIT: {
        int params[4] = { 0, 0, 0, 0 };

        BattleAnimSystem_GetExtraParams(system, params, NELEMS(params));
        VEC_Set(&target, params[0], params[1], params[2]);
        BattleParticleUtil_ApplySignToVector(params[3], sign, &target);
    } break;
    }

    target.x -= emitterPos->x;
    target.y -= emitterPos->y;
    target.z -= emitterPos->z;

    ParticleSystem_SetEmitterConvergenceTarget(emitter, &target);
}

void BattleParticleUtil_SetMagnetTarget(BattleAnimSystem *system, SPLEmitter *emitter, int attacker, int defender, int mode, s8 sign, VecFx32 *emitterPos)
{
    VecFx32 target = { 0, 0, 0 };

    switch (mode) {
    case BATTLE_PTCL_TARGET_MODE_ORIGIN:
        break;
    case BATTLE_PTCL_TARGET_MODE_SIGN:
        ParticleSystem_GetEmitterMagnetTarget(emitter, &target);
        target.x *= sign;
        target.y *= sign;
        target.z *= sign;
        break;
    case BATTLE_PTCL_TARGET_MODE_CENTER:
        target.x = BATTLE_3D_CENTER_X * sign;
        target.y = BATTLE_3D_CENTER_Y * sign;
        target.z = BATTLE_3D_CENTER_Z * sign;
        break;
    case BATTLE_PTCL_TARGET_MODE_DEFENDER:
        BattleAnimUtil_GetBattlerWorldPos_Normal(system, defender, &target);
        break;
    case BATTLE_PTCL_TARGET_MODE_ATTACKER:
        BattleAnimUtil_GetBattlerWorldPos_Normal(system, attacker, &target);
        break;
    case BATTLE_PTCL_TARGET_MODE_EXPLICIT: {
        int params[4] = { 0, 0, 0, 0 };

        BattleAnimSystem_GetExtraParams(system, params, NELEMS(params));
        VEC_Set(&target, params[0], params[1], params[2]);
        BattleParticleUtil_ApplySignToVector(params[3], sign, &target);
    } break;
    }

    target.x -= emitterPos->x;
    target.y -= emitterPos->y;
    target.z -= emitterPos->z;

    ParticleSystem_SetEmitterMagnetTarget(emitter, &target);
}

static inline BOOL BattleParticleUtil_GetExtraParamVec3(BattleAnimSystem *system, VecFx32 *out)
{
    return BattleAnimSystem_GetExtraParams(system, (int *)out, 3);
}

void BattleParticleUtil_SetEmitterAxisPosEx(BattleAnimSystem *system, SPLEmitter *emitter, int attacker, int defender, int behaviorMode, int targetMode)
{
    VecFx32 pos;
    VecFx16 dir;
    s8 sign = 1;

    ParticleSystem *ps = BattleAnimSystem_GetCurrentParticleSystem(system);
    int attackerType = BattleAnimUtil_GetBattlerType(system, attacker);
    int defenderType = BattleAnimUtil_GetBattlerType(system, defender);

    VecFx32 dirPlToEm, dirP1ToE1, dirP1ToP2, dirP1ToE2, dirP2ToP1, dirP2ToE1, dirP2ToE2;

    BattleParticleUtil_GetExtraParamVec3(system, &dirPlToEm);
    BattleParticleUtil_GetExtraParamVec3(system, &dirP1ToE1);
    BattleParticleUtil_GetExtraParamVec3(system, &dirP1ToE2);
    BattleParticleUtil_GetExtraParamVec3(system, &dirP1ToP2);
    BattleParticleUtil_GetExtraParamVec3(system, &dirP2ToE1);
    BattleParticleUtil_GetExtraParamVec3(system, &dirP2ToE2);
    BattleParticleUtil_GetExtraParamVec3(system, &dirP2ToP1);

    switch (attackerType) {
    case BATTLER_TYPE_SOLO_PLAYER:
    default:
        VEC_Fx16Set(&dir, dirPlToEm.x, dirPlToEm.y, dirPlToEm.z);
        break;
    case BATTLER_TYPE_SOLO_ENEMY:
        VEC_Fx16Set(&dir, -dirPlToEm.x, -dirPlToEm.y, -dirPlToEm.z);
        break;
    case BATTLER_TYPE_PLAYER_SIDE_SLOT_1:
        if (defenderType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
            VEC_Fx16Set(&dir, dirP1ToE1.x, dirP1ToE1.y, dirP1ToE1.z);
        } else if (defenderType == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
            VEC_Fx16Set(&dir, dirP1ToE2.x, dirP1ToE2.y, dirP1ToE2.z);
        } else { // BATTLER_TYPE_PLAYER_SIDE_SLOT_2
            VEC_Fx16Set(&dir, dirP1ToP2.x, dirP1ToP2.y, dirP1ToP2.z);
        }
        break;
    case BATTLER_TYPE_ENEMY_SIDE_SLOT_1:
        if (defenderType == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
            VEC_Fx16Set(&dir, -dirP1ToE1.x, -dirP1ToE1.y, -dirP1ToE1.z);
        } else if (defenderType == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
            VEC_Fx16Set(&dir, -dirP1ToP2.x, -dirP1ToP2.y, -dirP1ToP2.z);
        } else { // BATTLER_TYPE_PLAYER_SIDE_SLOT_2
            VEC_Fx16Set(&dir, -dirP2ToE1.x, -dirP2ToE1.y, -dirP2ToE1.z);
        }
        break;
    case BATTLER_TYPE_PLAYER_SIDE_SLOT_2:
        if (defenderType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
            VEC_Fx16Set(&dir, dirP2ToE1.x, dirP2ToE1.y, dirP2ToE1.z);
        } else if (defenderType == BATTLER_TYPE_ENEMY_SIDE_SLOT_2) {
            VEC_Fx16Set(&dir, dirP2ToE2.x, dirP2ToE2.y, dirP2ToE2.z);
        } else { // BATTLER_TYPE_PLAYER_SIDE_SLOT_1
            VEC_Fx16Set(&dir, dirP2ToP1.x, dirP2ToP1.y, dirP2ToP1.z);
        }
        break;
    case BATTLER_TYPE_ENEMY_SIDE_SLOT_2:
        if (defenderType == BATTLER_TYPE_ENEMY_SIDE_SLOT_1) {
            VEC_Fx16Set(&dir, -dirP2ToP1.x, -dirP2ToP1.y, -dirP2ToP1.z);
        } else if (defenderType == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
            VEC_Fx16Set(&dir, -dirP1ToE2.x, -dirP1ToE2.y, -dirP1ToE2.z);
        } else { // BATTLER_TYPE_PLAYER_SIDE_SLOT_2
            VEC_Fx16Set(&dir, -dirP2ToE2.x, -dirP2ToE2.y, -dirP2ToE2.z);
        }
        break;
    }

    sign = BattleParticleUtil_GetSignFromBattler(system, attacker, defender);

    VecFx32 explicitPos = { 0, 0, 0 };
    VecFx32 attackerPos;

    BattleParticleUtil_GetExtraParamVec3(system, &explicitPos);
    BattleAnimUtil_GetBattlerWorldPos_Normal(system, attacker, &attackerPos);

    if (explicitPos.x == 0 && explicitPos.y == 0 && explicitPos.z == 0) {
        pos = attackerPos;

        SPLEmitter_SetPosX(emitter, attackerPos.x);
        SPLEmitter_SetPosY(emitter, attackerPos.y);
        SPLEmitter_SetPosZ(emitter, attackerPos.z);
    } else {
        VEC_Set(&pos, explicitPos.x, explicitPos.y, explicitPos.z);

        if (explicitPos.x == BATTLE_3D_CENTER_X && explicitPos.y == BATTLE_3D_CENTER_Y) {
            sign = 1;
        }

        pos.x *= sign;
        pos.y *= sign;
        pos.z = attackerPos.z * sign;

        SPLEmitter_SetPosX(emitter, pos.x);
        SPLEmitter_SetPosY(emitter, pos.y);
        SPLEmitter_SetPosZ(emitter, pos.z);
    }

    switch (behaviorMode) {
    case BATTLE_PTCL_BEHAVIOR_MODE_NONE:
        break;
    case BATTLE_PTCL_BEHAVIOR_MODE_CONVERGENCE:
        BattleParticleUtil_SetConvergenceTarget(system, emitter, attacker, defender, targetMode, sign, &pos);
        break;
    case BATTLE_PTCL_BEHAVIOR_MODE_MAGNET:
        BattleParticleUtil_SetMagnetTarget(system, emitter, attacker, defender, targetMode, sign, &pos);
        break;
    }

    SPLEmitter_SetAxis(emitter, &dir);
}

void BattleParticleUtil_SetEmitterAxisPos(SPLEmitter *emitter, int behaviorMode, int targetMode)
{
    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    int attacker = BattleAnimSystem_GetAttacker(system);
    int defender = BattleAnimSystem_GetDefender(system);

    BattleParticleUtil_SetEmitterAxisPosEx(system, emitter, attacker, defender, behaviorMode, targetMode);
}

void BattleAnimEmitterCb_SetAxisAndPos(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_NONE, BATTLE_PTCL_TARGET_MODE_ORIGIN);
}

void BattleAnimEmitterCb_SetAxisAndPos_ConvergeDefault(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_CONVERGENCE, BATTLE_PTCL_TARGET_MODE_SIGN);
}

void BattleAnimEmitterCb_SetAxisAndPos_ConvergeCenter(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_CONVERGENCE, BATTLE_PTCL_TARGET_MODE_CENTER);
}

void BattleAnimEmitterCb_SetAxisAndPos_ConvergeDefender(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_CONVERGENCE, BATTLE_PTCL_TARGET_MODE_DEFENDER);
}

void BattleAnimEmitterCb_SetAxisAndPos_ConvergeAttacker(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_CONVERGENCE, BATTLE_PTCL_TARGET_MODE_ATTACKER);
}

void BattleAnimEmitterCb_SetAxisAndPos_ConvergeExplicit(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_CONVERGENCE, BATTLE_PTCL_TARGET_MODE_EXPLICIT);
}

void BattleAnimEmitterCb_SetAxisAndPos_MagnetDefault(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_MAGNET, BATTLE_PTCL_TARGET_MODE_SIGN);
}

void BattleAnimEmitterCb_SetAxisAndPos_MagnetCenter(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_MAGNET, BATTLE_PTCL_TARGET_MODE_CENTER);
}

void BattleAnimEmitterCb_SetAxisAndPos_MagnetDefender(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_MAGNET, BATTLE_PTCL_TARGET_MODE_DEFENDER);
}

void BattleAnimEmitterCb_SetAxisAndPos_MagnetAttacker(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_MAGNET, BATTLE_PTCL_TARGET_MODE_ATTACKER);
}

void BattleAnimEmitterCb_SetAxisAndPos_MagnetExplicit(SPLEmitter *emitter)
{
    BattleParticleUtil_SetEmitterAxisPos(emitter, BATTLE_PTCL_BEHAVIOR_MODE_MAGNET, BATTLE_PTCL_TARGET_MODE_EXPLICIT);
}

void BattleAnimEmitterCb_SetAxisAndPosReverse(SPLEmitter *emitter)
{
    BattleAnimSystem *system = ParticleSystem_GetEmitterCallbackParam();
    int attacker = BattleAnimSystem_GetAttacker(system);
    int defender = BattleAnimSystem_GetDefender(system);

    BattleParticleUtil_SetEmitterAxisPosEx(system, emitter, defender, attacker, BATTLE_PTCL_BEHAVIOR_MODE_NONE, BATTLE_PTCL_TARGET_MODE_ORIGIN);
}
