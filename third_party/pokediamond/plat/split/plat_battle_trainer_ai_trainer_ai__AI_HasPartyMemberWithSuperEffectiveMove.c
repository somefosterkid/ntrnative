#include "pch/global_pch.h"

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

/* D/P has no Platinum MON_DATA field at 159: params from STATUS on are one lower */
#undef MON_DATA_HP
#define MON_DATA_HP 162
#undef MON_DATA_SPECIES_OR_EGG
#define MON_DATA_SPECIES_OR_EGG 173
#undef MON_DATA_TYPE_1
#define MON_DATA_TYPE_1 176
#undef MON_DATA_TYPE_2
#define MON_DATA_TYPE_2 177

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
BOOL TrainerAI_ShouldSwitch(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

int TrainerAI_PickCommand(BattleSystem *battleSys, int battler);

/**
 * @brief Determine if the AI should use an item on its active battler.
 *
 * Several buffers will be filled, if an item should be used:
 * 1. The item type (e.g., Full Restore, Potion, etc.)
 * 2. Any parameters for the item, e.g. what status condition it heals
 * 3. What item number is used
 *
 * The trainer's pocket of items will also be updated appropriately.
 *
 * @param battleSys
 * @param battler   The AI's battler.
 * @return          TRUE if an item should be used, FALSE if not.
 */
BOOL TrainerAI_ShouldUseItem(BattleSystem *battleSys, int battler);

int ov16_021F3454(BattleSystem *battleSys, BattleContext *battleCtx, Pokemon *mon, u16 move);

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
BOOL AI_HasPartyMemberWithSuperEffectiveMove(BattleSystem *battleSys, BattleContext *battleCtx, int battler, u32 checkEffectiveness, u8 rand)
{
    int i, j;
    u8 aiSlot1, aiSlot2;
    int moveType;
    u32 effectiveness;
    int start, end;
    Pokemon *mon;
    u16 moveOrAbility;

    if (battleCtx->moveHit[battler] == MOVE_NONE || battleCtx->moveHitBattler[battler] == BATTLER_NONE) {
        return FALSE;
    }

    // If the last move that hit us is a status move, do not switch.
    if (MOVE_DATA(battleCtx->moveHit[battler]).power == 0) {
        return FALSE;
    }

    aiSlot1 = battler;
    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_TAG) || (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2)) {
        aiSlot2 = aiSlot1;
    } else {
        aiSlot2 = BattleSystem_GetPartner(battleSys, battler);
    }

    start = 0;
    end = BattleSystem_GetPartyCount(battleSys, battler);

    for (i = start; i < end; i++) {
        mon = BattleSystem_GetPartyPokemon(battleSys, battler, i);

        if (Pokemon_GetValue(mon, MON_DATA_HP, NULL) != 0
            && Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_NONE
            && Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != SPECIES_EGG
            && i != battleCtx->selectedPartySlot[aiSlot1]
            && i != battleCtx->selectedPartySlot[aiSlot2]
            && i != battleCtx->aiSwitchedPartySlot[aiSlot1]
            && i != battleCtx->aiSwitchedPartySlot[aiSlot2]) {
            effectiveness = 0;
            moveType = TrainerAI_MoveType(battleSys, battleCtx, battleCtx->moveHitBattler[battler], battleCtx->moveHit[battler]);
            moveOrAbility = Battler_Ability(battleCtx, battleCtx->moveHitBattler[battler]); // D/P reuses this slot for the attacker's ability

            BattleSystem_CalcEffectiveness(battleCtx,
                battleCtx->moveHit[battler],
                moveType,
                moveOrAbility,
                Pokemon_GetValue(mon, MON_DATA_ABILITY, NULL),
                BattleSystem_GetItemData(battleCtx, Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL), ITEM_PARAM_HOLD_EFFECT),
                Pokemon_GetValue(mon, MON_DATA_TYPE_1, NULL),
                Pokemon_GetValue(mon, MON_DATA_TYPE_2, NULL),
                &effectiveness);

            if (effectiveness & checkEffectiveness) {
                for (j = 0; j < LEARNED_MOVES_MAX; j++) {
                    moveOrAbility = Pokemon_GetValue(mon, MON_DATA_MOVE1 + j, NULL);
                    moveType = ov16_021F3454(battleSys, battleCtx, mon, moveOrAbility);

                    if (moveOrAbility) {
                        effectiveness = 0;
                        BattleSystem_CalcEffectiveness(battleCtx,
                            moveOrAbility,
                            moveType,
                            Pokemon_GetValue(mon, MON_DATA_ABILITY, NULL),
                            Battler_Ability(battleCtx, battleCtx->moveHitBattler[battler]),
                            Battler_HeldItemEffect(battleCtx, battleCtx->moveHitBattler[battler]),
                            BattleMon_Get(battleCtx, battleCtx->moveHitBattler[battler], BATTLEMON_TYPE_1, NULL),
                            BattleMon_Get(battleCtx, battleCtx->moveHitBattler[battler], BATTLEMON_TYPE_2, NULL),
                            &effectiveness);

                        if ((effectiveness & MOVE_STATUS_SUPER_EFFECTIVE) && LCRNG_Next() % rand == 0) {
                            battleCtx->aiSwitchedPartySlot[battler] = i;
                            return TRUE;
                        }
                    }
                }
            }
        }
    }

    return FALSE;
}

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
