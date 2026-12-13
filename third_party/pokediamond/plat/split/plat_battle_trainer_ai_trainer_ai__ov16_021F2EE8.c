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

// D/P: the weight table is data in the asm (ov16_021FF7C4).
extern const u16 sWeightToPower[6][2];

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
void AICmd_LoadBattlerAbility(BattleSystem *battleSys, BattleContext *battleCtx);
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

void AICmd_LoadCurrentMove(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_LoadCurrentMoveEffect(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_LoadBattlerAbility(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_CheckBattlerAbility(BattleSystem *battleSys, BattleContext *battleCtx);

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

/**
 * @brief Get the values for a given stat for the AI battler and another given battler.
 *
 * @param battleCtx
 * @param battler   The other battler whose stats will be retrieved.
 * @param buf1      Buffer to hold the stat-value for the AI battler.
 * @param buf2      Buffer to hold the stat-value for the given other battler.
 * @param stat      Which stat value to load.
 */
void TrainerAI_GetStats(BattleContext *battleCtx, int battler, int *buf1, int *buf2, int stat);

void AICmd_CheckIfHighestDamageWithPartner(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfBattlerFainted(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_IfBattlerNotFainted(BattleSystem *battleSys, BattleContext *battleCtx);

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

void AICmd_IfActivatedFlashFire(BattleSystem *battleSys, BattleContext *battleCtx);

void AICmd_LoadAbility(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Push an address for the AI script onto the cursor stack.
 *
 * @param battleSys
 * @param battleCtx
 * @param offset    Distance to jump ahead after pushing the cursor.
 */
void AIScript_PushCursor(BattleSystem *battleSys, BattleContext *battleCtx, int offset);

/**
 * @brief Pop the top element of the cursor stack into the cursor.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if the cursor stack had an element to be popped; FALSE
 * if it was empty.
 */
BOOL AIScript_PopCursor(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Record the last move used by an active battler, if it is not
 * already known.
 *
 * @param battleSys
 * @param battleCtx
 */
void TrainerAI_RecordLastMove(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Read a word from the AI script at the current cursor position,
 * then increment the cursor.
 *
 * @param battleCtx
 * @return Current word for the AI script under the cursor.
 */
int AIScript_Read(BattleContext *battleCtx);

/**
 * @brief Read a word from the AI script at the current cursor position
 * offset by a specified value, then increment the cursor.
 *
 * @param battleCtx
 * @return Current word for the AI script under the cursor + an offset.
 */
int AIScript_ReadOffset(BattleContext *battleCtx, int ofs);

/**
 * @brief Increment the cursor for the AI script by a fixed amount.
 *
 * @param battleCtx
 * @param i         Amount by which to increment the script cursor.
 */
void AIScript_Iter(BattleContext *battleCtx, int i);

/**
 * @brief Determine the true battler ID for an input battler value as
 * recognized by the AI script.
 *
 * @param battleCtx
 * @param inBattler The input battler value.
 * @return True battler ID for the input battler value.
 */
u8 AIScript_Battler(BattleContext *battleCtx, u8 inBattler);

/**
 * @brief Calculate the damage that will be done by all of an attacker's moves.
 *
 * @param battleSys
 * @param battleCtx
 * @param attacker      The attacker's battler ID.
 * @param moves         The attacker's moveset.
 * @param damageVals    Out-param for all damage values as computed by the routine.

 * @param ivs           The attacker's IVs. Used for calculating Hidden Power params.
 * @param ability       The attacker's ability.
 * @param embargoTurns  Number of turns that the attacker is still under Embargo.
 * @param varyDamage    If TRUE, apply random damage variance to each calculation.
 * @return              The highest damage value among all considered moves.
 */
s32 TrainerAI_CalcAllDamage(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, u16 *moves, s32 *damageVals, u16 heldItem, u8 *ivs, int ability, int embargoTurns, BOOL varyDamage);


/**
 * @brief Damage calculation routine visible to the AI.
 *
 * @param battleSys
 * @param battleCtx
 * @param move          The move being used

 * @param ivs           The attacker's IVs. Used for Hidden Power calculation.
 * @param attacker      The attacker's ID.
 * @param ability       The attacker's ability.
 * @param embargoTurns  Number of turns that the attacker is still under Embargo.
 * @param variance      Variance factor applied to the damage value. This is presumed
 *                      to be a value in the range [85..100].
 * @return Calculated damage value.
 */
s32 TrainerAI_CalcDamage(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, u16 heldItem, u8 *ivs, int attacker, int ability, int embargoTurns, u8 variance);

/**
 * @brief Compute the type of a move. Variable-type moves will have their type
 * computed according to the usual routines (i.e., Natural Gift, Judgment,
 * Hidden Power, and Weather Ball). Moves without a variable typing will be
 * returned as TYPE_NORMAL.
 *
 * @param battleSys
 * @param battleCtx
 * @param battler   The battler using the move.
 * @param move      The move being used.

 */

/**
 * @brief Check if Perish Song is active on a battler and the battler should

 * AI.
 *
 * This routine is bugged; it functionally does nothing. The Perish Song turn
 *
 * die to Perish Song.
 *
 * @param battleCtx
 * @param battler   The AI's battler.
 * @return TRUE if the AI has a switch to make, FALSE otherwise.
 */

// D/P hold effect ids (pret include/constants/items.h): Platinum has HOLD_EFFECT_GIRATINA_BOOST at 2, which moves every later id up by one.
// Drop this block once the D/P constant layer (dpconst, pt4) rewrites generated/item_hold_effects.h.
#undef HOLD_EFFECT_ARCEUS_FIRE
#define HOLD_EFFECT_ARCEUS_FIRE      125
#undef HOLD_EFFECT_ARCEUS_WATER
#define HOLD_EFFECT_ARCEUS_WATER     126
#undef HOLD_EFFECT_ARCEUS_ELECTRIC
#define HOLD_EFFECT_ARCEUS_ELECTRIC  127
#undef HOLD_EFFECT_ARCEUS_GRASS
#define HOLD_EFFECT_ARCEUS_GRASS     128
#undef HOLD_EFFECT_ARCEUS_ICE
#define HOLD_EFFECT_ARCEUS_ICE       129
#undef HOLD_EFFECT_ARCEUS_FIGHTING
#define HOLD_EFFECT_ARCEUS_FIGHTING  130
#undef HOLD_EFFECT_ARCEUS_POISON
#define HOLD_EFFECT_ARCEUS_POISON    131
#undef HOLD_EFFECT_ARCEUS_GROUND
#define HOLD_EFFECT_ARCEUS_GROUND    132
#undef HOLD_EFFECT_ARCEUS_FLYING
#define HOLD_EFFECT_ARCEUS_FLYING    133
#undef HOLD_EFFECT_ARCEUS_PSYCHIC
#define HOLD_EFFECT_ARCEUS_PSYCHIC   134
#undef HOLD_EFFECT_ARCEUS_BUG
#define HOLD_EFFECT_ARCEUS_BUG       135
#undef HOLD_EFFECT_ARCEUS_ROCK
#define HOLD_EFFECT_ARCEUS_ROCK      136
#undef HOLD_EFFECT_ARCEUS_GHOST
#define HOLD_EFFECT_ARCEUS_GHOST     137
#undef HOLD_EFFECT_ARCEUS_DRAGON
#define HOLD_EFFECT_ARCEUS_DRAGON    138
#undef HOLD_EFFECT_ARCEUS_DARK
#define HOLD_EFFECT_ARCEUS_DARK      139
#undef HOLD_EFFECT_ARCEUS_STEEL
#define HOLD_EFFECT_ARCEUS_STEEL     140

s32 TrainerAI_CalcDamage(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, u16 heldItem, u8 *ivs, int attacker, int ability, int embargoTurns, u8 variance)
{
    // must declare C89-style to match
    int defendingSide;
    int power;
    int type;
    int typeTmp;
    u32 effectivenessFlags;
    s32 damage;

    defendingSide = BattleSystem_GetBattlerSide(battleSys, AI_CONTEXT.defender);
    damage = 0;
    power = 0;
    type = 0;
    effectivenessFlags = 0;

    switch (move) {
    case MOVE_NATURAL_GIFT:
        if (ability != ABILITY_KLUTZ && embargoTurns == 0) {
            power = BattleSystem_GetItemData(battleCtx, heldItem, ITEM_PARAM_NATURAL_GIFT_POWER);

            if (power) {
                type = BattleSystem_GetItemData(battleCtx, heldItem, ITEM_PARAM_NATURAL_GIFT_TYPE);
            } else {
                type = TYPE_NORMAL;
            }
        }
        break;

    case MOVE_JUDGMENT:
        if (ability != ABILITY_KLUTZ && embargoTurns == 0) {
            power = 0;

            switch (BattleSystem_GetItemData(battleCtx, heldItem, ITEM_PARAM_HOLD_EFFECT)) {
            case HOLD_EFFECT_ARCEUS_FIGHTING:
                type = TYPE_FIGHTING;
                break;

            case HOLD_EFFECT_ARCEUS_FLYING:
                type = TYPE_FLYING;
                break;

            case HOLD_EFFECT_ARCEUS_POISON:
                type = TYPE_POISON;
                break;

            case HOLD_EFFECT_ARCEUS_GROUND:
                type = TYPE_GROUND;
                break;

            case HOLD_EFFECT_ARCEUS_ROCK:
                type = TYPE_ROCK;
                break;

            case HOLD_EFFECT_ARCEUS_BUG:
                type = TYPE_BUG;
                break;

            case HOLD_EFFECT_ARCEUS_GHOST:
                type = TYPE_GHOST;
                break;

            case HOLD_EFFECT_ARCEUS_STEEL:
                type = TYPE_STEEL;
                break;

            case HOLD_EFFECT_ARCEUS_FIRE:
                type = TYPE_FIRE;
                break;

            case HOLD_EFFECT_ARCEUS_WATER:
                type = TYPE_WATER;
                break;

            case HOLD_EFFECT_ARCEUS_GRASS:
                type = TYPE_GRASS;
                break;

            case HOLD_EFFECT_ARCEUS_ELECTRIC:
                type = TYPE_ELECTRIC;
                break;

            case HOLD_EFFECT_ARCEUS_PSYCHIC:
                type = TYPE_PSYCHIC;
                break;

            case HOLD_EFFECT_ARCEUS_ICE:
                type = TYPE_ICE;
                break;

            case HOLD_EFFECT_ARCEUS_DRAGON:
                type = TYPE_DRAGON;
                break;

            case HOLD_EFFECT_ARCEUS_DARK:
                type = TYPE_DARK;
                break;

            default:
                type = TYPE_NORMAL;
                break;
            }
        }
        break;

    case MOVE_HIDDEN_POWER:
        power = ((ivs[STAT_HP] & 2) >> 1)
            | ((ivs[STAT_ATTACK] & 2) >> 0)
            | ((ivs[STAT_DEFENSE] & 2) << 1)
            | ((ivs[STAT_SPEED] & 2) << 2)
            | ((ivs[STAT_SPECIAL_ATTACK] & 2) << 3)
            | ((ivs[STAT_SPECIAL_DEFENSE] & 2) << 4);
        type = ((ivs[STAT_HP] & 1) >> 0)
            | ((ivs[STAT_ATTACK] & 1) << 1)
            | ((ivs[STAT_DEFENSE] & 1) << 2)
            | ((ivs[STAT_SPEED] & 1) << 3)
            | ((ivs[STAT_SPECIAL_ATTACK] & 1) << 4)
            | ((ivs[STAT_SPECIAL_DEFENSE] & 1) << 5);

        power = power * 40 / 63 + 30;
        type = (type * 15 / 63) + 1;

        if (type >= TYPE_MYSTERY) {
            type++;
        }
        break;

    case MOVE_GYRO_BALL:
        power = 1 + 25 * battleCtx->monSpeedValues[AI_CONTEXT.defender] / battleCtx->monSpeedValues[attacker];

        if (power > 150) {
            power = 150;
        }

        type = TYPE_NORMAL; // default to the base move type
        break;

    case MOVE_DRAGON_RAGE:
        damage = 40;
        break;

    case MOVE_SEISMIC_TOSS:
    case MOVE_NIGHT_SHADE:
        damage = battleCtx->battleMons[attacker].level;
        break;

    case MOVE_PSYWAVE:
        damage = battleCtx->battleMons[attacker].level * (LCRNG_Next() % 11 + 5) / 10;
        break;

    case MOVE_RETURN:
        power = battleCtx->battleMons[attacker].friendship * 10 / 25;
        type = TYPE_NORMAL;
        break;

    case MOVE_FRUSTRATION:
        power = (255 - battleCtx->battleMons[attacker].friendship) * 10 / 25;
        type = TYPE_NORMAL;
        break;

    case MOVE_MAGNITUDE:
        // Simulate a Magnitude roll
        power = LCRNG_Next() % 100;

        if (power < 5) {
            power = 10;
        } else if (power < 15) {
            power = 30;
        } else if (power < 35) {
            power = 50;
        } else if (power < 65) {
            power = 70;
        } else if (power < 85) {
            power = 90;
        } else if (power < 95) {
            power = 110;
        } else {
            power = 150;
        }

        type = TYPE_NORMAL;
        break;

    case MOVE_SONIC_BOOM:
        damage = 20;
        break;

    case MOVE_LOW_KICK:
    case MOVE_GRASS_KNOT: {
        int i;

        // D/P: the table is asm data here (extern), so the first-entry check that
        // Platinum's compiler folds away (static table, entry 0 != 0xFFFF) is written out as a do-while.
        i = 0;
        do {
            if (sWeightToPower[i][0] >= battleCtx->battleMons[AI_CONTEXT.defender].weight) {
                break;
            }
            i++;
        } while (sWeightToPower[i][0] != 0xFFFF);

        if (sWeightToPower[i][0] != 0xFFFF) {
            power = sWeightToPower[i][1];
        } else {
            power = 120;
        }

        break;
    }

    default:
        // Move has no special calculation logic; default to the basic calc
        power = 0;
        type = TYPE_NORMAL;
        break;
    }

    if (damage == 0) {
        damage = BattleSystem_CalcMoveDamage(battleSys,
            battleCtx,
            move,
            battleCtx->sideConditionsMask[defendingSide],
            battleCtx->fieldConditionsMask,
            power,
            type,
            attacker,
            AI_CONTEXT.defender,
            1);
    } else {
        battleCtx->battleStatusMask |= SYSCTL_IGNORE_TYPE_CHECKS;
    }

    damage = BattleSystem_ApplyTypeChart(battleSys,
        battleCtx,
        move,
        type,
        attacker,
        AI_CONTEXT.defender,
        damage,
        &effectivenessFlags);
    battleCtx->battleStatusMask &= ~SYSCTL_IGNORE_TYPE_CHECKS;

    if (effectivenessFlags & MOVE_STATUS_IMMUNE) {
        damage = 0;
    } else {
        damage = BattleSystem_Divide(damage * variance, 100);
    }

    return damage;
}

int TrainerAI_MoveType(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int move)
{
    int result;

    switch (move) {
    case MOVE_NATURAL_GIFT:
        result = Battler_NaturalGiftType(battleCtx, battler);
        break;

    case MOVE_JUDGMENT:
        switch (Battler_HeldItemEffect(battleCtx, battler)) {
        case HOLD_EFFECT_ARCEUS_FIGHTING:
            result = TYPE_FIGHTING;
            break;

        case HOLD_EFFECT_ARCEUS_FLYING:
            result = TYPE_FLYING;
            break;

        case HOLD_EFFECT_ARCEUS_POISON:
            result = TYPE_POISON;
            break;

        case HOLD_EFFECT_ARCEUS_GROUND:
            result = TYPE_GROUND;
            break;

        case HOLD_EFFECT_ARCEUS_ROCK:
            result = TYPE_ROCK;
            break;

        case HOLD_EFFECT_ARCEUS_BUG:
            result = TYPE_BUG;
            break;

        case HOLD_EFFECT_ARCEUS_GHOST:
            result = TYPE_GHOST;
            break;

        case HOLD_EFFECT_ARCEUS_STEEL:
            result = TYPE_STEEL;
            break;

        case HOLD_EFFECT_ARCEUS_FIRE:
            result = TYPE_FIRE;
            break;

        case HOLD_EFFECT_ARCEUS_WATER:
            result = TYPE_WATER;
            break;

        case HOLD_EFFECT_ARCEUS_GRASS:
            result = TYPE_GRASS;
            break;

        case HOLD_EFFECT_ARCEUS_ELECTRIC:
            result = TYPE_ELECTRIC;
            break;

        case HOLD_EFFECT_ARCEUS_PSYCHIC:
            result = TYPE_PSYCHIC;
            break;

        case HOLD_EFFECT_ARCEUS_ICE:
            result = TYPE_ICE;
            break;

        case HOLD_EFFECT_ARCEUS_DRAGON:
            result = TYPE_DRAGON;
            break;

        case HOLD_EFFECT_ARCEUS_DARK:
            result = TYPE_DARK;
            break;

        default:
            result = TYPE_NORMAL;
            break;
        }
        break;

    case MOVE_HIDDEN_POWER:
        result = ((battleCtx->battleMons[battler].hpIV & 1) >> 0)
            | ((battleCtx->battleMons[battler].attackIV & 1) << 1)
            | ((battleCtx->battleMons[battler].defenseIV & 1) << 2)
            | ((battleCtx->battleMons[battler].speedIV & 1) << 3)
            | ((battleCtx->battleMons[battler].spAttackIV & 1) << 4)
            | ((battleCtx->battleMons[battler].spDefenseIV & 1) << 5);
        result = (result * 15 / 63) + 1;

        if (result >= TYPE_MYSTERY) {
            result++;
        }
        break;

    case MOVE_WEATHER_BALL:
        if (NO_CLOUD_NINE && (battleCtx->fieldConditionsMask & FIELD_CONDITION_WEATHER)) {
            if (WEATHER_IS_RAIN) {
                result = TYPE_WATER;
            }

            if (WEATHER_IS_SAND) {
                result = TYPE_ROCK;
            }

            if (WEATHER_IS_SUN) {
                result = TYPE_FIRE;
            }

            if (WEATHER_IS_HAIL) {
                result = TYPE_ICE;
            }
        }
        break;

    default:
        result = TYPE_NORMAL;
        break;
    }

    return result;
}

int Move_CalcVariableType(BattleSystem *battleSys, BattleContext *battleCtx, Pokemon *mon, int move)
{
    int type;

    switch (move) {
    case MOVE_NATURAL_GIFT:
        type = BattleSystem_GetItemData(battleCtx, Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL), ITEM_PARAM_NATURAL_GIFT_TYPE);
        break;

    case MOVE_JUDGMENT:
        switch (BattleSystem_GetItemData(battleCtx, Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL), ITEM_PARAM_HOLD_EFFECT)) {
        case HOLD_EFFECT_ARCEUS_FIGHTING:
            type = TYPE_FIGHTING;
            break;
        case HOLD_EFFECT_ARCEUS_FLYING:
            type = TYPE_FLYING;
            break;
        case HOLD_EFFECT_ARCEUS_POISON:
            type = TYPE_POISON;
            break;
        case HOLD_EFFECT_ARCEUS_GROUND:
            type = TYPE_GROUND;
            break;
        case HOLD_EFFECT_ARCEUS_ROCK:
            type = TYPE_ROCK;
            break;
        case HOLD_EFFECT_ARCEUS_BUG:
            type = TYPE_BUG;
            break;
        case HOLD_EFFECT_ARCEUS_GHOST:
            type = TYPE_GHOST;
            break;
        case HOLD_EFFECT_ARCEUS_STEEL:
            type = TYPE_STEEL;
            break;
        case HOLD_EFFECT_ARCEUS_FIRE:
            type = TYPE_FIRE;
            break;
        case HOLD_EFFECT_ARCEUS_WATER:
            type = TYPE_WATER;
            break;
        case HOLD_EFFECT_ARCEUS_GRASS:
            type = TYPE_GRASS;
            break;
        case HOLD_EFFECT_ARCEUS_ELECTRIC:
            type = TYPE_ELECTRIC;
            break;
        case HOLD_EFFECT_ARCEUS_PSYCHIC:
            type = TYPE_PSYCHIC;
            break;
        case HOLD_EFFECT_ARCEUS_ICE:
            type = TYPE_ICE;
            break;
        case HOLD_EFFECT_ARCEUS_DRAGON:
            type = TYPE_DRAGON;
            break;
        case HOLD_EFFECT_ARCEUS_DARK:
            type = TYPE_DARK;
            break;
        default:
            type = TYPE_NORMAL;
            break;
        }
        break;

    case MOVE_HIDDEN_POWER:
        type = ((Pokemon_GetValue(mon, MON_DATA_HP_IV, NULL) & 1) >> 0)
            | ((Pokemon_GetValue(mon, MON_DATA_ATK_IV, NULL) & 1) << 1)
            | ((Pokemon_GetValue(mon, MON_DATA_DEF_IV, NULL) & 1) << 2)
            | ((Pokemon_GetValue(mon, MON_DATA_SPEED_IV, NULL) & 1) << 3)
            | ((Pokemon_GetValue(mon, MON_DATA_SPATK_IV, NULL) & 1) << 4)
            | ((Pokemon_GetValue(mon, MON_DATA_SPDEF_IV, NULL) & 1) << 5);
        type = (type * 15 / 63) + 1;

        if (type >= TYPE_MYSTERY) {
            type++;
        }
        break;

    case MOVE_WEATHER_BALL:
        if (NO_CLOUD_NINE) {
            if (battleCtx->fieldConditionsMask & FIELD_CONDITION_WEATHER) {
                if (WEATHER_IS_RAIN) {
                    type = TYPE_WATER;
                }

                if (WEATHER_IS_SAND) {
                    type = TYPE_ROCK;
                }

                if (WEATHER_IS_SUN) {
                    type = TYPE_FIRE;
                }

                if (WEATHER_IS_HAIL) {
                    type = TYPE_ICE;
                }
            }
        }
        break;

    default:
        type = TYPE_NORMAL;
        break;
    }

    return type;
}
