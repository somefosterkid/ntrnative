#include "constants/battle/trainer_ai.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/items.h"
#include "constants/species.h"
#include "generated/abilities.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battle_system.h"

#include "battle/ai_context.h"
#include "battle/battle_context.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/trainer_ai.h"
#include "pch/global_pch.h"

#include "assert.h"
#include "flags.h"
#include "party.h"
#include "pokemon.h"
#include "math_util.h"

#define AI_CONTEXT (battleCtx->aiContext)

// Moves with an effect ID in either of these tables do not use the standard damage-calculation during scoring.
extern const u16 sNoDamageCalcMoveEffects[14];

extern const u16 sAltPowerMoveEffects[12];

typedef void (*AICommandFunc)(BattleSystem *, BattleContext *);

enum AIEvalStep {
    AI_EVAL_STEP_INIT,
    AI_EVAL_STEP_EVAL,
    AI_EVAL_STEP_END,
};

void AICmd_IfRandomLessThan(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfRandomGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfRandomEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfRandomNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_AddToMoveScore(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfHPPercentLessThan(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfHPPercentGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfHPPercentEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfHPPercentNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfStatus(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfNotStatus(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfVolatileStatus(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfNotVolatileStatus(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfMoveEffect(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfNotMoveEffect(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfSideCondition(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfNotSideCondition(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfLoadedLessThan(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfLoadedGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfLoadedEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfLoadedNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfLoadedMask(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfLoadedNotMask(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfMoveEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfMoveNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfLoadedInTable(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfLoadedNotInTable(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfAttackerHasDamagingMoves(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfAttackerHasNoDamagingMoves(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadTurnCount(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadTypeFrom(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadMovePower(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_FlagMoveDamageScore(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadBattlerPreviousMove(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfTempEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfTempNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfSpeedCompareEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfSpeedCompareNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_CountAlivePartyBattlers(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadCurrentMove(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadCurrentMoveEffect(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_CalcMaxEffectiveness(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfMoveEffectivenessEquals(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfPartyMemberStatus(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfPartyMemberNotStatus(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadCurrentWeather(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfCurrentMoveEffectEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfCurrentMoveEffectNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfStatStageLessThan(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfStatStageGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfStatStageEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfStatStageNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfCurrentMoveKills(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfCurrentMoveDoesNotKill(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfMoveKnown(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfMoveNotKnown(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfMoveEffectKnown(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfMoveEffectNotKnown(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfBattlerUnderEffect(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfCurrentMoveMatchesEffect(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_Escape(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_Dummy3E(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_Dummy3F(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadHeldItem(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadHeldItemEffect(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadGender(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadIsFirstTurnInBattle(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadStockpileCount(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadBattleType(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadRecycleItem(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadTypeOfLoadedMove(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadPowerOfLoadedMove(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadEffectOfLoadedMove(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadProtectChain(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_PushAndGoTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_GoTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_PopOrEnd(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfLevel(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfTargetIsTaunted(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfTargetIsNotTaunted(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfTargetIsPartner(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_FlagBattlerIsType(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_CheckBattlerAbility(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfActivatedFlashFire(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfHeldItemEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfFieldConditionsMask(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadSpikesLayers(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfAnyPartyMemberIsWounded(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfAnyPartyMemberUsedPP(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadFlingPower(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadCurrentMovePP(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfCanUseLastResort(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadCurrentMoveClass(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadDefenderLastUsedMoveClass(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadBattlerSpeedRank(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadBattlerTurnCount(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfPartyMemberDealsMoreDamage(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfHasSuperEffectiveMove(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfBattlerDealsMoreDamage(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_SumPositiveStatStages(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_DiffStatStages(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfBattlerHasHigherStat(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfBattlerHasLowerStat(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfBattlerHasEqualStat(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_CheckIfHighestDamageWithPartner(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfBattlerFainted(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_IfBattlerNotFainted(BattleSystem *battleSys, BattleContext *battleCtx);
void AICmd_LoadAbility(BattleSystem *battleSys, BattleContext *battleCtx);

u8 TrainerAI_MainSingles(BattleSystem *battleSys, BattleContext *battleCtx);
u8 TrainerAI_MainDoubles(BattleSystem *battleSys, BattleContext *battleCtx);
void TrainerAI_EvalMoves(BattleSystem *battleSys, BattleContext *battleCtx);
void TrainerAI_RecordLastMove(BattleSystem *battleSys, BattleContext *battleCtx);
void AIScript_PushCursor(BattleSystem *battleSys, BattleContext *battleCtx, int address);
BOOL AIScript_PopCursor(BattleSystem *battleSys, BattleContext *battleCtx);
int AIScript_Read(BattleContext *battleCtx);
int AIScript_ReadOffset(BattleContext *battleCtx, int ofs);
void AIScript_Iter(BattleContext *battleCtx, int i);
u8 AIScript_Battler(BattleContext *battleCtx, u8 inBattler);
s32 TrainerAI_CalcAllDamage(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, u16 *moves, s32 *damageVals, u16 heldItem, u8 *ivs, int ability, BOOL embargo, BOOL varyDamage);
s32 TrainerAI_CalcDamage(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, u16 heldItem, u8 *ivs, int attacker, int ability, BOOL embargo, u8 variance);
int TrainerAI_MoveType(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int move);
void TrainerAI_GetStats(BattleContext *battleCtx, int battler, int *buf1, int *buf2, int stat);

BOOL AI_PerishSongKO(BattleContext *battleCtx, int battler);
BOOL AI_CannotDamageWonderGuard(BattleSystem *battleSys, BattleContext *battleCtx, int battler);
BOOL AI_OnlyIneffectiveMoves(BattleSystem *battleSys, BattleContext *battleCtx, int battler);
BOOL AI_HasSuperEffectiveMove(BattleSystem *battleSys, BattleContext *battleCtx, int battler, BOOL alwaysSwitch);
BOOL AI_HasAbsorbAbilityInParty(BattleSystem *battleSys, BattleContext *battleCtx, int battler);
BOOL AI_HasPartyMemberWithSuperEffectiveMove(BattleSystem *battleSys, BattleContext *battleCtx, int battler, u32 checkEffectiveness, u8 rand);
BOOL AI_IsAsleepWithNaturalCure(BattleSystem *battleSys, BattleContext *battleCtx, int battler);
BOOL AI_IsHeavilyStatBoosted(BattleSystem *battleSys, BattleContext *battleCtx, int battler);
BOOL TrainerAI_ShouldSwitch(BattleSystem *battleSys, BattleContext *battleCtx, int battler);
BOOL TrainerAI_ShouldUseItem(BattleSystem *battleSys, int battler);

extern const AICommandFunc sAICommandTable[1];

void TrainerAI_Init(BattleSystem *battleSys, BattleContext *battleCtx, u8 battler, u8 initScore);

u8 TrainerAI_Main(BattleSystem *battleSys, u8 battler);

/**
 * @brief Main action-choice routine for single battles.
 *
 * @param battleSys
 * @param battleCtx
 * @return The action that the AI picked for its turn. See enum AIActionChoice.
 */
u8 TrainerAI_MainSingles(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Main action-choice routine for double battles.
 *
 * @param battleSys
 * @param battleCtx
 * @return The action that the AI picked for its turn. See enum AIActionChoice.
 */
u8 TrainerAI_MainDoubles(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Evaluation loop for scoring each move available to the AI.
 *


 *
 * @param battleSys
 * @param battleCtx
 */
void TrainerAI_EvalMoves(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfRandomLessThan(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfRandomGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfRandomEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfRandomNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_AddToMoveScore(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfHPPercentLessThan(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfHPPercentGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfHPPercentEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfHPPercentNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfStatus(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfNotStatus(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfVolatileStatus(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfNotVolatileStatus(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfMoveEffect(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfNotMoveEffect(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfSideCondition(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfNotSideCondition(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfLoadedLessThan(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfLoadedGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfLoadedEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfLoadedNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfLoadedMask(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfLoadedNotMask(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfMoveEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfMoveNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfLoadedInTable(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfLoadedNotInTable(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfAttackerHasDamagingMoves(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfAttackerHasNoDamagingMoves(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_LoadTurnCount(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_LoadTypeFrom(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_FlagBattlerIsType(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_LoadMovePower(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_FlagMoveDamageScore(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_LoadBattlerPreviousMove(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfTempEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfTempNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfSpeedCompareEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfSpeedCompareNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_CountAlivePartyBattlers(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_LoadBattlerAbility(BattleSystem *battleSys, BattleContext *battleCtx)
{
    AIScript_Iter(battleCtx, 1);

    int inBattler = AIScript_Read(battleCtx);
    u8 battler = AIScript_Battler(battleCtx, inBattler);

    if (battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_ABILITY_SUPPRESSED) {
        AI_CONTEXT.calcTemp = ABILITY_NONE;
    } else if (AI_CONTEXT.attacker != battler && inBattler != AI_BATTLER_ATTACKER_PARTNER) {
        // If we already know an opponent's ability, load that ability
        if (AI_CONTEXT.battlerAbilities[battler]) {
            AI_CONTEXT.calcTemp = AI_CONTEXT.battlerAbilities[battler];
        } else {
            // If the opponent has an ability that traps us, we should already know about it (because it self-announces)
            if (battleCtx->battleMons[battler].ability == ABILITY_SHADOW_TAG
                || battleCtx->battleMons[battler].ability == ABILITY_MAGNET_PULL
                || battleCtx->battleMons[battler].ability == ABILITY_ARENA_TRAP) {
                AI_CONTEXT.calcTemp = battleCtx->battleMons[battler].ability;
            } else {
                // Try to guess the opponent's ability (flip a coin)
                int ability1 = SpeciesData_GetSpeciesValue(battleCtx->battleMons[battler].species, SPECIES_DATA_ABILITY_1);
                int ability2 = SpeciesData_GetSpeciesValue(battleCtx->battleMons[battler].species, SPECIES_DATA_ABILITY_2);

                if (ability1 && ability2) {
                    if (LCRNG_Next() & 1) {
                        AI_CONTEXT.calcTemp = ability1;
                    } else {
                        AI_CONTEXT.calcTemp = ability2;
                    }
                } else if (ability1) {
                    AI_CONTEXT.calcTemp = ability1;
                } else {
                    AI_CONTEXT.calcTemp = ability2;
                }
            }
        }
    } else {
        AI_CONTEXT.calcTemp = battleCtx->battleMons[battler].ability;
    }
}
