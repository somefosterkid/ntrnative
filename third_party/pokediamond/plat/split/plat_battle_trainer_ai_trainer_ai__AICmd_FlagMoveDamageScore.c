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

void AICmd_FlagMoveDamageScore(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int i = 0, noCalcIdx, altPowerIdx;
    s32 moveDamage[LEARNED_MOVES_MAX];
    BOOL varyDamage;
    u8 ivs[STAT_MAX];

    AIScript_Iter(battleCtx, 1);

    varyDamage = AIScript_Read(battleCtx);

    // D/P: sNoDamageCalcMoveEffects is asm data (extern), so the first-entry check that Platinum's compiler folds is written as a do-while.
    noCalcIdx = 0;
    do {
        if (MOVE_DATA(AI_CONTEXT.move).effect == sNoDamageCalcMoveEffects[noCalcIdx]) {
            break;
        }
        noCalcIdx++;
    } while (sNoDamageCalcMoveEffects[noCalcIdx] != 0xFFFF);

    // D/P: sAltPowerMoveEffects is asm data (extern), so the first-entry check that Platinum's compiler folds is written as a do-while.
    altPowerIdx = 0;
    do {
        if (MOVE_DATA(AI_CONTEXT.move).effect == sAltPowerMoveEffects[altPowerIdx]) {
            break;
        }
        altPowerIdx++;
    } while (sAltPowerMoveEffects[altPowerIdx] != 0xFFFF);

    if (sAltPowerMoveEffects[altPowerIdx] != 0xFFFF
        || (MOVE_DATA(AI_CONTEXT.move).power > 1 && sNoDamageCalcMoveEffects[noCalcIdx] == 0xFFFF)) {
        for (i = 0; i < STAT_MAX; i++) {
            ivs[i] = BattleMon_Get(battleCtx, AI_CONTEXT.attacker, BATTLEMON_HP_IV + i, NULL);
        }

        TrainerAI_CalcAllDamage(battleSys,
            battleCtx,
            AI_CONTEXT.attacker,
            battleCtx->battleMons[AI_CONTEXT.attacker].moves,
            moveDamage,
            battleCtx->battleMons[AI_CONTEXT.attacker].heldItem,
            ivs,
            Battler_Ability(battleCtx, AI_CONTEXT.attacker),
            battleCtx->battleMons[AI_CONTEXT.attacker].moveEffectsData.embargoTurns,
            varyDamage);

        for (i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (moveDamage[i] > moveDamage[AI_CONTEXT.moveSlot]) {
                break;
            }
        }

        if (i == LEARNED_MOVES_MAX) {
            AI_CONTEXT.calcTemp = AI_MOVE_IS_HIGHEST_DAMAGE;
        } else {
            AI_CONTEXT.calcTemp = AI_NOT_HIGHEST_DAMAGE;
        }
    } else {
        AI_CONTEXT.calcTemp = AI_NO_COMPARISON_MADE;
    }
}
