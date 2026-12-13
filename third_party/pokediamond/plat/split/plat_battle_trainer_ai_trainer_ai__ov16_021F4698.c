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

static void AICmd_IfRandomLessThan(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfRandomGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfRandomEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfRandomNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_AddToMoveScore(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfHPPercentLessThan(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfHPPercentGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfHPPercentEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfHPPercentNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfStatus(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfNotStatus(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfVolatileStatus(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfNotVolatileStatus(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfMoveEffect(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfNotMoveEffect(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfSideCondition(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfNotSideCondition(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfLoadedLessThan(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfLoadedGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfLoadedEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfLoadedNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfLoadedMask(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfLoadedNotMask(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfMoveEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfMoveNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfLoadedInTable(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfLoadedNotInTable(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfAttackerHasDamagingMoves(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfAttackerHasNoDamagingMoves(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadTurnCount(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadTypeFrom(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadMovePower(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_FlagMoveDamageScore(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadBattlerPreviousMove(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfTempEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfTempNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfSpeedCompareEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfSpeedCompareNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_CountAlivePartyBattlers(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadCurrentMove(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadCurrentMoveEffect(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadBattlerAbility(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_CalcMaxEffectiveness(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfMoveEffectivenessEquals(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfPartyMemberStatus(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfPartyMemberNotStatus(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadCurrentWeather(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfCurrentMoveEffectEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfCurrentMoveEffectNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfStatStageLessThan(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfStatStageGreaterThan(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfStatStageEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfStatStageNotEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfCurrentMoveKills(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfCurrentMoveDoesNotKill(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfMoveKnown(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfMoveNotKnown(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfMoveEffectKnown(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfMoveEffectNotKnown(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfBattlerUnderEffect(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfCurrentMoveMatchesEffect(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_Escape(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_Dummy3E(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_Dummy3F(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadHeldItem(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadHeldItemEffect(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadGender(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadIsFirstTurnInBattle(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadStockpileCount(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadBattleType(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadRecycleItem(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadTypeOfLoadedMove(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadPowerOfLoadedMove(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadEffectOfLoadedMove(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadProtectChain(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_PushAndGoTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_GoTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_PopOrEnd(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfLevel(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfTargetIsTaunted(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfTargetIsNotTaunted(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfTargetIsPartner(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_FlagBattlerIsType(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_CheckBattlerAbility(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfActivatedFlashFire(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfHeldItemEqualTo(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfFieldConditionsMask(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadSpikesLayers(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfAnyPartyMemberIsWounded(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfAnyPartyMemberUsedPP(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadFlingPower(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadCurrentMovePP(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfCanUseLastResort(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadCurrentMoveClass(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadDefenderLastUsedMoveClass(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadBattlerSpeedRank(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadBattlerTurnCount(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfPartyMemberDealsMoreDamage(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfHasSuperEffectiveMove(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfBattlerDealsMoreDamage(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_SumPositiveStatStages(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_DiffStatStages(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfBattlerHasHigherStat(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfBattlerHasLowerStat(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfBattlerHasEqualStat(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_CheckIfHighestDamageWithPartner(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfBattlerFainted(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_IfBattlerNotFainted(BattleSystem *battleSys, BattleContext *battleCtx);
static void AICmd_LoadAbility(BattleSystem *battleSys, BattleContext *battleCtx);

static u8 TrainerAI_MainSingles(BattleSystem *battleSys, BattleContext *battleCtx);
static u8 TrainerAI_MainDoubles(BattleSystem *battleSys, BattleContext *battleCtx);
static void TrainerAI_EvalMoves(BattleSystem *battleSys, BattleContext *battleCtx);
static void TrainerAI_RecordLastMove(BattleSystem *battleSys, BattleContext *battleCtx);
static void AIScript_PushCursor(BattleSystem *battleSys, BattleContext *battleCtx, int address);
static BOOL AIScript_PopCursor(BattleSystem *battleSys, BattleContext *battleCtx);
static int AIScript_Read(BattleContext *battleCtx);
static int AIScript_ReadOffset(BattleContext *battleCtx, int ofs);
static void AIScript_Iter(BattleContext *battleCtx, int i);
static u8 AIScript_Battler(BattleContext *battleCtx, u8 inBattler);
static s32 TrainerAI_CalcAllDamage(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, u16 *moves, s32 *damageVals, u16 heldItem, u8 *ivs, int ability, BOOL embargo, BOOL varyDamage);
static s32 TrainerAI_CalcDamage(BattleSystem *battleSys, BattleContext *battleCtx, u16 move, u16 heldItem, u8 *ivs, int attacker, int ability, BOOL embargo, u8 variance);
static int TrainerAI_MoveType(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int move);
static void TrainerAI_GetStats(BattleContext *battleCtx, int battler, int *buf1, int *buf2, int stat);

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

#include "data/battle/weight_to_power.h"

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
int TrainerAI_MoveType(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int move);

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
BOOL AI_PerishSongKO(BattleContext *battleCtx, int battler);

/**
 * @brief Check if an AI's battler cannot damage the opponent's Pokemon due to
 * Wonder Guard. If so, check for any living party member that can deal damage
 * to that Pokemon, and switch to that mon 66% of the time.
 *
 * This routine does NOT apply to double-battles.
 *
 * @param battleSys
 * @param battleCtx
 * @param battler   The AI's battler.
 * @return TRUE if the AI has a switch to make, FALSE otherwise.
 */
BOOL AI_CannotDamageWonderGuard(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Check if an AI's battler only has moves which do not deal damage to either

 *
 * @param battleSys
 * @param battleCtx
 * @param battler   The AI's battler.
 * @return TRUE if the AI has a switch to make, FALSE otherwise.
 */
BOOL AI_OnlyIneffectiveMoves(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Check if an AI's battler has a super-effective move against either of the
 * opponent's Pokemon.
 *
 * @param battleSys
 * @param battleCtx
 * @param battler   The AI's battler.
 * @param flag      If TRUE, will always return TRUE if the AI's battler has a super-
 *                  effective move. If FALSE, returns TRUE 90% of the time for either
 *                  target against which the battler has a super-effective move.
 * @return TRUE if the AI's battler has a super-effective move.
 */
BOOL AI_HasSuperEffectiveMove(BattleSystem *battleSys, BattleContext *battleCtx, int battler, BOOL flag);

/**
 * @brief Check if the AI's party has a Pokemon on the bench which has an "absorbing"
 * ability for the move which was last used on it (specifically, Volt Absorb, Water
 * Absorb, and Flash Fire).
 *
 * This routine will skip its checks roughly 33% of the time if the AI's battler has
 * a super-effective move. It will also skip its checks if the AI's active battler
 * is the one with the absorbing ability.
 *
 * @param battleSys
 * @param battleCtx
 * @param battler   The AI's battler.
 * @return BOOL
 */
BOOL AI_HasAbsorbAbilityInParty(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Check if the AI has a party member with a super-effective move, constrained
 * to mons with a certain effectiveness matchup against the move that last hit us.
 *
 * @param battleSys
 * @param battleCtx
 * @param battler               The AI's battler.
 * @param checkEffectiveness    The desired effectiveness mask against the last move.
 * @param rand                  Random odds to switch, if conditions are met.
 * @return TRUE if the AI should switch, FALSE if not.
 */
BOOL AI_HasPartyMemberWithSuperEffectiveMove(BattleSystem *battleSys, BattleContext *battleCtx, int battler, u32 checkEffectiveness, u8 rand);

/**
 * @brief Check if the AI's battler is asleep and has Natural Cure + an eligible switch.
 *
 * @param battleSys
 * @param battleCtx
 * @param battler   The AI's battler.
 * @return TRUE if the AI should switch, FALSE otherwise.
 */
BOOL AI_IsAsleepWithNaturalCure(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Check if the AI's current battler is heavily stat-boosted (that is,
 * if the sum of its total positive stat stage changes is greater than or
 * equal to 4.)
 *
 * @param battleSys
 * @param battleCtx
 * @param battler   The AI's current battler.
 * @return          TRUE if the AI has a high number of positive stat stages;
 *                  FALSE otherwise.
 */
BOOL AI_IsHeavilyStatBoosted(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

/**
 * @brief Check if the AI should switch for turn.
 *
 * @param battleSys
 * @param battleCtx
 * @param battler   TRUE if the battler
 * @return BOOL
 */

#include "dp_mon_data.h"

int BattleAI_PostKOSwitchIn(BattleSystem *battleSys, int battler)
{
    // Must keep C89-style declaration to match
    int i, j;
    u8 defender, defenderType1, defenderType2;
    u8 monType1, monType2;
    u16 monSpecies;
    u16 move;
    int moveType;
    u8 battlersDisregarded;
    u8 score, maxScore; // BUG: Post-KO Switch-In AI Scoring Overflow (see docs/bugs_and_glitches.md)
    u8 picked = 6;
    u8 slot1, slot2;
    u32 moveStatusFlags;
    int partySize;
    Pokemon *mon;
    BattleContext *battleCtx = battleSys->battleCtx;

    slot1 = battler;
    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_TAG)
        || (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2)) {
        slot2 = slot1;
    } else {
        slot2 = BattleSystem_GetPartner(battleSys, battler);
    }

    defender = BattleSystem_RandomOpponent(battleSys, battleCtx, battler);
    partySize = BattleSystem_GetPartyCount(battleSys, battler);
    battlersDisregarded = 0;

    // Stage 1: Loop through all the party slots and find the one with the most favorable
    // offensive type-matchup against the chosen defender which also has a super-effective
    // move against that defender. Choose the Pokemon with the highest such score, breaking
    // ties by party-order. If no such Pokemon exists, proceed to Stage 2.
    //
    // Mono-type Pokemon are regarded as being dual-type of the same type.
    while (battlersDisregarded != 0x3F) {
        maxScore = 0;
        picked = 6;

        for (i = 0; i < partySize; i++) {
            mon = BattleSystem_GetPartyPokemon(battleSys, battler, i);
            monSpecies = Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL);

            if (monSpecies != SPECIES_NONE
                && monSpecies != SPECIES_EGG
                && Pokemon_GetValue(mon, MON_DATA_HP, NULL)
                && (battlersDisregarded & FlagIndex(i)) == FALSE
                && battleCtx->selectedPartySlot[slot1] != i
                && battleCtx->selectedPartySlot[slot2] != i
                && i != battleCtx->aiSwitchedPartySlot[slot1]
                && i != battleCtx->aiSwitchedPartySlot[slot2]) {
                defenderType1 = BattleMon_Get(battleCtx, defender, BATTLEMON_TYPE_1, NULL);
                defenderType2 = BattleMon_Get(battleCtx, defender, BATTLEMON_TYPE_2, NULL);
                monType1 = Pokemon_GetValue(mon, MON_DATA_TYPE_1, NULL);
                monType2 = Pokemon_GetValue(mon, MON_DATA_TYPE_2, NULL);

                score = BattleSystem_TypeMatchupMultiplier(monType1, defenderType1, defenderType2);
                score += BattleSystem_TypeMatchupMultiplier(monType2, defenderType1, defenderType2);

                if (maxScore < score) {
                    maxScore = score;
                    picked = i;
                }
            } else {
                battlersDisregarded |= FlagIndex(i);
            }
        }

        if (picked != 6) {
            // Determine if this mon has any super-effective moves against the defender
            mon = BattleSystem_GetPartyPokemon(battleSys, battler, picked);

            for (i = 0; i < LEARNED_MOVES_MAX; i++) {
                move = Pokemon_GetValue(mon, MON_DATA_MOVE1 + i, NULL);
                moveType = Move_CalcVariableType(battleSys, battleCtx, mon, move);

                if (move) {
                    moveStatusFlags = 0;
                    BattleSystem_CalcEffectiveness(battleCtx,
                        move,
                        moveType,
                        Pokemon_GetValue(mon, MON_DATA_ABILITY, NULL),
                        Battler_Ability(battleCtx, defender),
                        Battler_HeldItemEffect(battleCtx, defender),
                        BattleMon_Get(battleCtx, defender, BATTLEMON_TYPE_1, NULL),
                        BattleMon_Get(battleCtx, defender, BATTLEMON_TYPE_2, NULL),
                        &moveStatusFlags);

                    if (moveStatusFlags & MOVE_STATUS_SUPER_EFFECTIVE) {
                        break;
                    }
                }
            }

            // If this mon has no moves which would be super-effective against the
            // defender, mark it as disregarded and move to the next in priority.
            if (i == LEARNED_MOVES_MAX) {
                battlersDisregarded |= FlagIndex(picked);
            } else {
                return picked;
            }
        } else {
            // No valid battlers to further-evaluate, break out
            battlersDisregarded = 0x3F;
        }
    }

    maxScore = 0;
    picked = 6;

    // Stage 2: Loop through all the party slots and score them by how much damage would be done
    // by the maximum non-critical roll of each of their moves if it were used by the battler
    // which just fainted. Choose the Pokemon with the highest such score, breaking ties by
    // party-order.
    for (i = 0; i < partySize; i++) {
        mon = BattleSystem_GetPartyPokemon(battleSys, battler, i);
        monSpecies = Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL);

        if (monSpecies != SPECIES_NONE
            && monSpecies != SPECIES_EGG
            && Pokemon_GetValue(mon, MON_DATA_HP, NULL)
            && battleCtx->selectedPartySlot[slot1] != i
            && battleCtx->selectedPartySlot[slot2] != i
            && i != battleCtx->aiSwitchedPartySlot[slot1]
            && i != battleCtx->aiSwitchedPartySlot[slot2]) {
            for (j = 0; j < LEARNED_MOVES_MAX; j++) {
                move = Pokemon_GetValue(mon, MON_DATA_MOVE1 + j, NULL);
                moveType = Move_CalcVariableType(battleSys, battleCtx, mon, move);

                if (move && MOVE_DATA(move).power != 1) {
                    score = BattleSystem_CalcMoveDamage(battleSys,
                        battleCtx,
                        move,
                        battleCtx->sideConditionsMask[BattleSystem_GetBattlerSide(battleSys, defender)],
                        battleCtx->fieldConditionsMask,
                        0,
                        0,
                        battler,
                        defender,
                        1);

                    moveStatusFlags = 0;
                    score = BattleSystem_ApplyTypeChart(battleSys,
                        battleCtx,
                        move,
                        moveType,
                        battler,
                        defender,
                        score,
                        &moveStatusFlags);

                    if (moveStatusFlags & MOVE_STATUS_IMMUNE) {
                        score = 0;
                    }
                }

                if (maxScore < score) {
                    maxScore = score;
                    picked = i;
                }
            }
        }
    }

    return picked;
}

int BattleAI_SwitchedSlot(BattleSystem *battleSys, int battler)
{
    BattleContext *battleCtx = battleSys->battleCtx;
    return battleCtx->aiSwitchedPartySlot[battler];
}
