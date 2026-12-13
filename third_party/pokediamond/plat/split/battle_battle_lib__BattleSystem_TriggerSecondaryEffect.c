#include "pch/global_pch.h"

#define BattleSystem_GetPartner ov11_022302BC
#define Battler_Ability ov11_02246D1C
#define ErrorHandling_AssertFail GF_AssertFail
#define LCRNG_Next LCRandom
#define MapSideEffectToSubscript ov11_0224C5DC
#include "battle/battle_lib.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/battle/battle_script.h"
#include "constants/communication/comm_error.h"
#include "constants/flavor.h"
#include "constants/heap.h"
#include "constants/items.h"
#include "constants/sound.h"
#include "constants/species.h"
#include "constants/string.h"
#include "generated/abilities.h"
#include "generated/game_records.h"
#include "generated/genders.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/fraction.h"

#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_display.h"
#include "battle/battle_mon.h"
#include "battle/battle_system.h"
#include "battle/common.h"

#include "charcode_util.h"
#include "comm_manager.h"
#include "flags.h"
#include "heap.h"
#include "item.h"
#include "move_table.h"
#include "narc.h"
#include "party.h"
#include "pokedex_data_index.h"
#include "pokedex_heightweight.h"
#include "pokemon.h"
#include "string_gf.h"
#include "trainer_data.h"
#include "trainer_info.h"
#include "unk_0208C098.h"

#include "res/battle/scripts/sub_seq.naix"
#include "res/text/bank/battle_strings.h"

#define TRMSG_ACTIVE_BATTLER_HALF_HP_FLAG 2
#define TRMSG_LAST_BATTLER_FLAG           3
#define TRMSG_LAST_BATTLER_HALF_HP_FLAG   4

BOOL BasicTypeMulApplies(BattleContext *battleCtx, int attacker, int defender, int chartEntry);
static int MapSideEffectToSubscript(BattleContext *battleCtx, enum BattleSideEffectType type, u32 effect);
static int ApplyTypeMultiplier(BattleContext *battleCtx, int attacker, int mul, int damage, BOOL update, u32 *moveStatus);
BOOL NoImmunityOverrides(BattleContext *battleCtx, int itemEffect, int chartEntry);
static void UpateMoveStatusForTypeMul(int mul, u32 *moveStatusMask);
static BOOL MoveIsOnDamagingTurn(BattleContext *battleCtx, int move);
u8 Battler_MonType(BattleContext *battleCtx, int battler, enum BattleMonParam paramID);
static void BattleAI_ClearKnownMoves(BattleContext *battleCtx, u8 battler);
static void BattleAI_ClearKnownAbility(BattleContext *battleCtx, u8 battler);
static void BattleAI_ClearKnownItem(BattleContext *battleCtx, u8 battler);
static int ChooseTraceTarget(BattleSystem *battleSys, BattleContext *battleCtx, int defender1, int defender2);
static BOOL MoveCannotTriggerAnticipation(BattleContext *battleCtx, int move);
static int CalcMoveType(BattleSystem *battleSys, BattleContext *battleCtx, int item, int move);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern const Fraction sStatStageBoosts[] __asm__("dp_plat_battle_battle_lib_sStatStageBoosts");
#else
extern const Fraction sStatStageBoosts[];
#endif

void BattleSystem_InitBattleMon(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

void BattleSystem_ReloadPokemon(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

void BattleSystem_LoadScript(BattleContext *battleCtx, enum NarcID narcID, int file);

void BattleSystem_CallScript(BattleContext *battleCtx, enum NarcID narcID, int file);

BOOL BattleSystem_PopScript(BattleContext *battleCtx);

void BattleIO_EnqueueVal(BattleContext *battleCtx, int id, int battler, int val);

void BattleIO_DequeueVal(BattleContext *battleCtx, int id, int battler, int val);

BOOL BattleIO_QueueIsEmpty(BattleContext *battleCtx);

void BattleIO_UpdateTimeout(BattleContext *battleCtx);

void BattleIO_ClearBuffer(BattleContext *battleCtx, int battler);

int BattleMon_Get(BattleContext *battleCtx, int battler, enum BattleMonParam paramID, void *buf);

void BattleMon_Set(BattleContext *battleCtx, int battler, enum BattleMonParam paramID, const void *buf);

void Battler_AddVal(BattleContext *battleCtx, int battler, enum BattleMonParam paramID, int val);

void BattleMon_AddVal(BattleMon *mon, enum BattleMonParam paramID, int val);

extern const u8 sSpeedHalvingItemEffects[8];

static inline int CompareSpeed_ApplySimple(BattleContext *battleCtx, int battler, int stage)
{
    if (Battler_Ability(battleCtx, battler) == ABILITY_SIMPLE) {
        stage = DEFAULT_STAT_STAGE + ((stage - DEFAULT_STAT_STAGE) * 2);

        if (stage > MAX_STAT_STAGE) {
            stage = MAX_STAT_STAGE;
        }

        if (stage < MIN_STAT_STAGE) {
            stage = MIN_STAT_STAGE;
        }
    }

    return stage;
}

u8 BattleSystem_CompareBattlerSpeed(BattleSystem *battleSys, BattleContext *battleCtx, int battler1, int battler2, BOOL ignoreQuickClaw);

void BattleSystem_ClearSideExpGain(BattleContext *battleCtx, int battler);

void BattleSystem_FlagBattlerExpGain(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

BOOL BattleSystem_TriggerPrimaryEffect(BattleSystem *battleSys, BattleContext *battleCtx, int *effect);

static inline void SetupSideEffect(BattleContext *battleCtx, int *effect, int source)
{
    *effect = MapSideEffectToSubscript(battleCtx, source, battleCtx->sideEffectIndirectFlags);
    battleCtx->sideEffectIndirectFlags = 0;
}

BOOL BattleSystem_TriggerSecondaryEffect(BattleSystem *battleSys, BattleContext *battleCtx, int *effect);

int BattleSystem_Defender(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, u16 move, BOOL randomize, int inRange);

void BattleSystem_CheckRedirectionAbilities(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, u16 move);

BOOL BattleSystem_TriggerRedirectionAbilities(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleMon_CopyToParty(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void Battler_LockMoveChoice(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void Battler_UnlockMoveChoice(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

enum BattleSubAnimation Battler_StatusCondition(BattleContext *battleCtx, int battler);

enum CheckTrainerMessageState {
    CHECK_TRMSG_START = 0,

    CHECK_TRMSG_FIRST_DAMAGE = CHECK_TRMSG_START,
    CHECK_TRMSG_ACTIVE_BATTLER_HALF_HP,
    CHECK_TRMSG_LAST_BATTLER,
    CHECK_TRMSG_LAST_BATTLER_HALF_HP,

    CHECK_TRMSG_END,
};

BOOL BattleSystem_CheckTrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleContext_Init(BattleContext *battleCtx);

void BattleContext_InitCounters(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleSystem_UpdateAfterSwitch(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleSystem_CleanupFaintedMon(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleSystem_SetupNextTurn(BattleSystem *battleSys, BattleContext *battleCtx);

int BattleSystem_CheckInvalidMoves(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int invalidMoves, int opMask);

BOOL BattleSystem_CanUseMove(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int moveSlot, BattleMessage *msgOut);

int Battler_SlotForMove(BattleMon *mon, u16 move);

/**
 * @brief The type matchup table. This lists the matchups which are deemed to
 * have a Super Effective, Not Very Effective, or Immune result. The table can
 * be read as such:
 *
 *   attacking type, defending type, matchup multiplier
 *
 * The matchup multiplier is assumed to be divided by 10 at a later stage for
 * any computations which make use of it (hence the values 5 and 20).
 */
extern const u8 sTypeMatchupMultipliers[112][3];

/**
 * @brief Check if the basic type multiplier applies.
 *
 * @param battleCtx
 * @param attacker
 * @param defender
 * @param chartEntry    Index of the entry into the type-chart
 * @return TRUE if there are no active effects to override the given chart-entry,
 * FALSE if the chart-entry should be overriden
 */
BOOL BasicTypeMulApplies(BattleContext *battleCtx, int attacker, int defender, int chartEntry);

int BattleSystem_ApplyTypeChart(BattleSystem *battleSys, BattleContext *battleCtx, int move, int inType, int attacker, int defender, int damage, u32 *moveStatusMask);

void BattleSystem_CalcEffectiveness(BattleContext *battleCtx, int move, int inType, int attackerAbility, int defenderAbility, int defenderItemEffect, int defenderType1, int defenderType2, u32 *moveStatusMask);

/**
 * @brief Determines if there are no immunity-overriding effects in play.
 *
 * This only checks for the basic immunity-overriding effects: Iron Ball
 * and Gravity for Ground-type attacks against  Flying-type Pokemon.
 *
 * @param battleCtx
 * @param itemEffect
 * @param chartEntry
 * @return TRUE if immunities should be respected, FALSE if not.
 */
BOOL NoImmunityOverrides(BattleContext *battleCtx, int itemEffect, int chartEntry);

/**
 * @brief Update the given move status mask according to a type multiplier.
 *
 * @param mul
 * @param moveStatusMask
 */
void UpateMoveStatusForTypeMul(int mul, u32 *moveStatusMask);

BOOL BattleContext_MoveFailed(BattleContext *battleCtx, int battler);

u8 BattleSystem_CountAliveBattlers(BattleSystem *battleSys, BattleContext *battleCtx, BOOL sameSide, int defender);

int BattleSystem_NicknameTag(BattleContext *battleSys, int battler);

u16 Battler_SelectedMove(BattleContext *battleCtx, int battler);

int BattleSystem_CountAbility(BattleSystem *battleSys, BattleContext *battleCtx, enum CountAbilityMode mode, int battler, int ability);

BOOL Move_IsMultiTurn(BattleContext *battleCtx, int move);

BOOL BattleSystem_TypeMatchup(BattleSystem *battleSys, int idx, u8 *moveType, u8 *vsType, u8 *multi);

int BattleSystem_TypeMatchupMultiplier(u8 attackingType, u8 defendingType1, u8 defendingType2);

BOOL Move_IsInvoker(u16 move);

BOOL Move_IsGhostCurse(BattleContext *battleCtx, u16 move, int battler);

BOOL BattleSystem_CanStealItem(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

BOOL BattleSystem_NotHoldingMail(BattleContext *battleCtx, int battler);

BOOL BattleSystem_CanWhirlwind(BattleSystem *battleSys, BattleContext *battleCtx);

u8 Battler_Ability(BattleContext *battleCtx, int battler);

BOOL Battler_IgnorableAbility(BattleContext *battleCtx, int attacker, int defender, int ability);

BOOL BattleSystem_AnyReplacementMons(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

BOOL Battler_IsTrappedMsg(BattleSystem *battleSys, BattleContext *battleCtx, int battler, BattleMessage *msgOut);

BOOL Battler_CanEscape(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

BOOL Battler_CheckTruant(BattleContext *battleCtx, int battler);

BOOL Move_Imprisoned(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int move);

BOOL BattleSystem_AnyBattlersWithMoveEffect(BattleSystem *battleSys, BattleContext *battleCtx, int effectMask);

void BattleSystem_SetupLoop(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleSystem_SortMonSpeedOrder(BattleSystem *battleSys, BattleContext *battleCtx);

extern const u16 sMovesAffectedByGravity[6];

BOOL Move_FailsInHighGravity(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int move);

extern const u16 sMovesAffectedByHealBlock[14];

BOOL Move_HealBlocked(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int move);

void BattleSystem_UpdateLastResort(BattleSystem *battleSys, BattleContext *battleCtx);

int Battler_CountMoves(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

extern u16 sSoundMoves[12];

int BattleSystem_TriggerImmunityAbility(BattleContext *battleCtx, int attacker, int defender);

BOOL BattleSystem_TriggerTurnEndAbility(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

int BattleSystem_Divide(int dividend, int divisor);

enum SwitchInCheckState {
    SWITCH_IN_CHECK_STATE_START = 0,

    SWITCH_IN_CHECK_STATE_FIELD_WEATHER = SWITCH_IN_CHECK_STATE_START,
    SWITCH_IN_CHECK_STATE_TRACE,
    SWITCH_IN_CHECK_STATE_WEATHER_ABILITIES,
    SWITCH_IN_CHECK_STATE_INTIMIDATE,
    SWITCH_IN_CHECK_STATE_DOWNLOAD,
    SWITCH_IN_CHECK_STATE_ANTICIPATION,
    SWITCH_IN_CHECK_STATE_FOREWARN,
    SWITCH_IN_CHECK_STATE_FRISK,
    SWITCH_IN_CHECK_STATE_SLOW_START,
    SWITCH_IN_CHECK_STATE_MOLD_BREAKER,
    SWITCH_IN_CHECK_STATE_PRESSURE,
    SWITCH_IN_CHECK_STATE_FORM_CHANGE,
    SWITCH_IN_CHECK_STATE_AMULET_COIN,
    SWITCH_IN_CHECK_STATE_FORBIDDEN_STATUS,
    SWITCH_IN_CHECK_STATE_HELD_ITEM_STATUS,

    SWITCH_IN_CHECK_STATE_DONE,
};

enum SwitchInCheckResult {
    SWITCH_IN_CHECK_RESULT_CONTINUE = 0,
    SWITCH_IN_CHECK_RESULT_BREAK,
    SWITCH_IN_CHECK_RESULT_DONE,
};

int BattleSystem_TriggerEffectOnSwitch(BattleSystem *battleSys, BattleContext *battleCtx);

int BattleSystem_RandomOpponent(BattleSystem *battleSys, BattleContext *battleCtx, int attacker);

BOOL BattleSystem_TriggerAbilityOnHit(BattleSystem *battleSys, BattleContext *battleCtx, int *subscript);

BOOL BattleSystem_RecoverStatusByAbility(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int skipLoad);

BOOL Ability_ForbidsStatus(BattleContext *battleSys, int ability, int status);

BOOL BattleSystem_SynchronizeStatus(BattleSystem *battleSys, BattleContext *battleCtx, int controllerCommand);

BOOL BattleSystem_TriggerHeldItem(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

BOOL BattleSystem_TriggerLeftovers(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

BOOL BattleSystem_TriggerHeldItemOnStatus(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int *subscript);

BOOL BattleSystem_TriggerDetrimentalHeldItem(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

u16 Battler_HeldItem(BattleContext *battleCtx, int battler);

BOOL Battler_MovedThisTurn(BattleContext *battleCtx, int battler);

BOOL BattleSystem_TriggerHeldItemOnHit(BattleSystem *battleSys, BattleContext *battleCtx, int *subscript);

s32 Battler_HeldItemEffect(BattleContext *battleCtx, int battler);

s32 Battler_HeldItemPower(BattleContext *battleCtx, int battler, enum HeldItemPowerOp opcode);

s32 Battler_NaturalGiftPower(BattleContext *battleCtx, int battler);

s32 Battler_NaturalGiftType(BattleContext *battleCtx, int battler);

s32 Battler_ItemPluckEffect(BattleContext *battleCtx, int battler);

s32 Battler_ItemFlingEffect(BattleContext *battleCtx, int battler);

s32 Battler_ItemFlingPower(BattleContext *battleCtx, int battler);

static inline BOOL BattlerIsGrounded(BattleContext *battleCtx, int battler)
{
    return (Battler_Ability(battleCtx, battler) != ABILITY_LEVITATE
               && battleCtx->battleMons[battler].moveEffectsData.magnetRiseTurns == 0
               && MON_IS_NOT_TYPE(battler, TYPE_FLYING))
        || Battler_HeldItemEffect(battleCtx, battler) == HOLD_EFFECT_SPEED_DOWN_GROUNDED
        || (battleCtx->fieldConditionsMask & FIELD_CONDITION_GRAVITY);
}

static inline int CountAbilityTheirSide(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int ability)
{
    return BattleSystem_CountAbility(battleSys, battleCtx, COUNT_ALIVE_BATTLERS_THEIR_SIDE, battler, ability);
}

BOOL Battler_IsTrapped(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

BOOL BattleSystem_PluckBerry(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

BOOL BattleSystem_FlingItem(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleSystem_UpdateMetronomeCount(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleSystem_VerifyMetronomeCount(BattleSystem *battleSys, BattleContext *battleCtx);

enum PokemonCryMod Battler_CryModulation(BattleContext *battleCtx, int battler, int battlerType, BOOL encounter);

BOOL Battler_CanPickCommand(BattleContext *battleSys, int battler);

void BattleSystem_SetPokemonCatchData(BattleSystem *battleSys, BattleContext *battleCtx, Pokemon *mon);

u8 BattleContext_IOBufferVal(BattleContext *battleCtx, int battler);

BOOL Battler_SubstituteWasHit(BattleContext *battleCtx, int battler);

BOOL BattleSystem_TrainerIsOT(BattleSystem *battleSys, BattleContext *battleCtx);

BOOL BattleSystem_PokemonIsOT(BattleSystem *battleSys, Pokemon *mon);

BOOL BattleSystem_TriggerFormChange(BattleSystem *battleSys, BattleContext *battleCtx, int *subscript);

void BattleSystem_InitPartyOrder(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleSystem_SwitchSlots(BattleSystem *battleSys, BattleContext *battleCtx, int battler, int partySlot);

typedef struct ItemEffectTypePair {
    u8 itemEffect;
    u8 type;
} ItemEffectTypePair;

extern const ItemEffectTypePair sTypeBoostingItems[33];

extern const Fraction sStatStageBoosts[13];

extern const u16 sPunchingMoves[15];

typedef struct DamageCalcParams {
    u16 species;
    s16 curHP;
    u16 maxHP;
    u16 _padding06;

    int heldItemEffect;
    int heldItemPower;

    u32 statusMask;

    u8 ability;
    u8 gender;
    u8 type1;
    u8 type2;
} DamageCalcParams;

int BattleSystem_CalcMoveDamage(BattleSystem *battleSys,
    BattleContext *battleCtx,
    int move,
    u32 sideConditions,
    u32 fieldConditions,
    u16 inPower,
    u8 inType,
    u8 attacker,
    u8 defender,
    u8 criticalMul);

int BattleSystem_CalcDamageVariance(BattleSystem *battleSys, BattleContext *battleCtx, int damage);

// each value here is implicitly 1 / N
extern const u8 sCriticalStageRates[5];

int BattleSystem_CalcCriticalMulti(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int criticalStage, u32 sideConditions);

#define FORBIDDEN_BY_MIMIC_DELIM     0xFFFE
#define FORBIDDEN_BY_METRONOME_DELIM 0xFFFF

extern const u16 sCannotMetronomeMoves[27];

BOOL Move_CanBeMimicked(u16 move);

BOOL Move_CanBeMetronomed(BattleSystem *battleSys, BattleContext *battleCtx, int battler, u16 move);

extern const u16 sCannotEncoreMoves[6];

BOOL Move_CanBeEncored(BattleContext *battleCtx, u16 move);

extern const u16 sCannotMeFirstMoves[6];

BOOL Move_MeFirstCanCopy(BattleContext *battleCtx, u16 move);

s32 BattleSystem_GetItemData(BattleContext *battleCtx, u16 item, enum ItemDataParam paramID);

int BattleSystem_SideToBattler(BattleSystem *battleSys, BattleContext *battleCtx, int side);

void BattleSystem_SortMonActionOrder(BattleSystem *battleSys, BattleContext *battleCtx);

extern const enum BattleSubAnimation sEffectsAlwaysShown[10];

BOOL BattleSystem_ShouldShowStatusEffect(BattleContext *battleCtx, int battler, int status);

BOOL BattleSystem_TriggerHeldItemOnPivotMove(BattleSystem *battleSys, BattleContext *battleCtx, int *subscript);

void BattleSystem_DecPPForPressure(BattleContext *battleCtx, int attacker, int defender);

BOOL BattleSystem_IsRecordingStopped(BattleSystem *battleSys, BattleContext *battleCtx);

int BattleContext_Get(BattleSystem *battleSys, BattleContext *battleCtx, enum BattleContextParam paramID, int battler);

void BattleContext_Set(BattleSystem *battleSys, BattleContext *battleCtx, enum BattleContextParam paramID, int battler, int val);

#include "constants/battle.h"

#include "res/battle/scripts/sub_seq.naix"
#define FWD_NEED_GF_AssertFail
#define FWD_NEED_LCRandom
#include "notwin/fwd_decls_dp.h"

// clang-format off
extern const int sSideEffectSubscripts[];
// clang-format on

/**
 * @brief Map the given side effect to an appropriate subscript.
 *
 * @param battleCtx
 * @param type      Type of side effect; see enum BattleSideEffectType
 * @param effect    Effect which should be mapped to a corresponding subscript
 * @return int
 */
int MapSideEffectToSubscript(BattleContext *battleCtx, enum BattleSideEffectType type, u32 effect);

/**
 * @brief Apply the type multiplier to the given damage value and update the
 * move status mask.
 *
 * @param battleCtx
 * @param attacker
 * @param mul
 * @param damage
 * @param update        If TRUE, the move status mask will be updated
 * @param[out] moveStatus
 * @return The resulting damage value after applying type effectiveness
 */
int ApplyTypeMultiplier(BattleContext *battleCtx, int attacker, int mul, int damage, BOOL update, u32 *moveStatus);

/**
 * @brief Checks if a move is on its damaging turn.
 *
 * @param battleCtx
 * @param move
 * @return TRUE if the move is on its damaging turn, FALSE otherwise
 */
BOOL MoveIsOnDamagingTurn(BattleContext *battleCtx, int move);

/**
 * @brief Get the type of the battler (e.g. Normal, Fighting, etc.).
 *
 * An additional layer of logic is applied to Arceus to account for Multitype.
 *
 * @param battleCtx
 * @param battler
 * @param paramID   Either BATTLEMON_TYPE_1 or BATTLEMON_TYPE_2
 * @return The battler's type
 */
u8 Battler_MonType(BattleContext *battleCtx, int battler, enum BattleMonParam paramID);

/**
 * @brief Clear the AI's knowledge of any moves for the given battler.
 *
 * @param battleCtx
 * @param battler
 */
void BattleAI_ClearKnownMoves(BattleContext *battleCtx, u8 battler);

/**
 * @brief Clear the AI's knowledge of the given battler's ability.
 *
 * @param battleCtx
 * @param battler
 */
void BattleAI_ClearKnownAbility(BattleContext *battleCtx, u8 battler);

/**
 * @brief Clear the AI's knowledge of the given battler's held item.
 *
 * @param battleCtx
 * @param battler
 */
void BattleAI_ClearKnownItem(BattleContext *battleCtx, u8 battler);

/**
 * @brief Choose the target for Trace.
 *
 * @param battleSys
 * @param battleCtx
 * @param defender1
 * @param defender2
 * @return Either of defender1 or defender2, if at least one has a Traceable
 * ability, or BATTLER_NONE, if there is no valid Trace target.
 */
int ChooseTraceTarget(BattleSystem *battleSys, BattleContext *battleCtx, int defender1, int defender2);

extern const u16 sMovesCannotTriggerAnticipation[6];

BOOL MoveCannotTriggerAnticipation(BattleContext *battleCtx, int move);

/**
 * @brief Compute the type of a move which has variable typing.
 *
 * This routine is functionally identical to Move_CalcVariableType.
 *
 * @param battleSys
 * @param battleCtx
 * @param item      The attacker's held item. Affects the typing of Natural Gift
 *                  and Judgment.
 * @param move      The move being used.
 * @return The variable-type of the given move.
 */
int CalcMoveType(BattleSystem *battleSys, BattleContext *battleCtx, int item, int move);

int BattleAI_PostKOSwitchIn(BattleSystem *battleSys, int battler);

int BattleAI_SwitchedSlot(BattleSystem *battleSys, int battler);

int Move_CalcVariableType(BattleSystem *battleSys, BattleContext *battleCtx, Pokemon *mon, int move);
// D/P game record index of RECORD_FAILED_ESCAPE (Platinum numbers the records differently)
#define DP_RECORD_FAILED_ESCAPE 71

BOOL Battler_CanEscape(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

BOOL BattleSystem_TriggerSecondaryEffect(BattleSystem *battleSys, BattleContext *battleCtx, int *effect)
{
    BOOL result = FALSE;
    u16 effectChance;

    if (battleCtx->sideEffectIndirectFlags & MOVE_SIDE_EFFECT_ON_HIT) {
        SetupSideEffect(battleCtx, effect, SIDE_EFFECT_TYPE_INDIRECT);

        if ((battleCtx->moveStatusFlags & MOVE_STATUS_NO_EFFECTS) == FALSE) {
            result = TRUE;
        }
    } else if (battleCtx->sideEffectIndirectFlags & MOVE_SIDE_EFFECT_CHECK_SUBSTITUTE) {
        SetupSideEffect(battleCtx, effect, SIDE_EFFECT_TYPE_INDIRECT);

        if (Battler_SubstituteWasHit(battleCtx, battleCtx->sideEffectMon) == FALSE
            && (battleCtx->moveStatusFlags & MOVE_STATUS_NO_EFFECTS) == FALSE) {
            result = TRUE;
        }
    } else if (battleCtx->sideEffectIndirectFlags & MOVE_SIDE_EFFECT_CHECK_HP_AND_SUBSTITUTE) {
        SetupSideEffect(battleCtx, effect, SIDE_EFFECT_TYPE_INDIRECT);

        if (battleCtx->battleMons[battleCtx->sideEffectMon].curHP
            && Battler_SubstituteWasHit(battleCtx, battleCtx->sideEffectMon) == FALSE
            && (battleCtx->moveStatusFlags & MOVE_STATUS_NO_EFFECTS) == FALSE) {
            result = TRUE;
        }
    } else if (battleCtx->sideEffectIndirectFlags & MOVE_SIDE_EFFECT_CHECK_HP) {
        SetupSideEffect(battleCtx, effect, SIDE_EFFECT_TYPE_INDIRECT);

        if (battleCtx->battleMons[battleCtx->sideEffectMon].curHP) {
            result = TRUE;
        }
    } else if (battleCtx->sideEffectIndirectFlags & MOVE_SIDE_EFFECT_PROBABILISTIC) {
        if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_SERENE_GRACE) {
            effectChance = CURRENT_MOVE_DATA.effectChance * 2;
        } else {
            effectChance = CURRENT_MOVE_DATA.effectChance;
        }

        GF_ASSERT(effectChance != 0);

        if (LCRNG_Next() % 100 < effectChance) {
            battleCtx->battleStatusMask |= SYSCTL_APPLY_SECONDARY_EFFECT;
        }

        SetupSideEffect(battleCtx, effect, SIDE_EFFECT_TYPE_INDIRECT);
        if (battleCtx->battleMons[battleCtx->sideEffectMon].curHP == 0) {
            battleCtx->battleStatusMask &= ~SYSCTL_APPLY_SECONDARY_EFFECT;
        }

        result = TRUE;
    } else if (battleCtx->sideEffectIndirectFlags) {
        if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_SERENE_GRACE) {
            effectChance = CURRENT_MOVE_DATA.effectChance * 2;
        } else {
            effectChance = CURRENT_MOVE_DATA.effectChance;
        }

        GF_ASSERT(effectChance != 0);

        if (LCRNG_Next() % 100 < effectChance) {
            SetupSideEffect(battleCtx, effect, SIDE_EFFECT_TYPE_INDIRECT);

            if (battleCtx->battleMons[battleCtx->sideEffectMon].curHP
                && Battler_SubstituteWasHit(battleCtx, battleCtx->sideEffectMon) == FALSE
                && (battleCtx->moveStatusFlags & MOVE_STATUS_NO_EFFECTS) == FALSE) {
                result = TRUE;
            }
        }
    } else if (battleCtx->sideEffectAbilityFlags) {
        *effect = MapSideEffectToSubscript(battleCtx, SIDE_EFFECT_TYPE_ABILITY, battleCtx->sideEffectAbilityFlags);
        battleCtx->sideEffectAbilityFlags = 0;

        if (battleCtx->battleMons[battleCtx->sideEffectMon].curHP) {
            result = TRUE;
        }
    }

    return result;
}

BOOL BattleSystem_PluckBerry(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

BOOL BattleSystem_FlingItem(BattleSystem *battleSys, BattleContext *battleCtx, int battler);

void BattleContext_InitCounters(BattleSystem *battleSys, BattleContext *battleCtx);

int BattleSystem_Defender(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, u16 move, BOOL randomize, int inRange)
{
    int defender = BATTLER_NONE;

    int range;
    if (move) {
        range = MOVE_DATA(move).range;
    } else {
        range = inRange;
    }

    if (range == RANGE_ADJACENT_OPPONENTS) { // e.g., Acid, Blizzard
        int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
        BattlerData *battlerData = BattleSystem_GetBattlerData(battleSys, attacker);
        u8 attackerType = BattlerData_GetBattlerType(battlerData);

        // Assign the first possible living target based on speed order
        for (battleCtx->battlerCounter = 0; battleCtx->battlerCounter < maxBattlers; battleCtx->battlerCounter++) {
            int battler = battleCtx->monSpeedOrder[battleCtx->battlerCounter];

            // Check that this battler is an enemy of the attacker
            if (battleCtx->battleMons[battler].curHP != 0) {
                battlerData = BattleSystem_GetBattlerData(battleSys, battler);
                if (((attackerType & BATTLER_TYPE_SOLO_ENEMY) && (BattlerData_GetBattlerType(battlerData) & BATTLER_TYPE_SOLO_ENEMY) == FALSE)
                    || ((attackerType & BATTLER_TYPE_SOLO_ENEMY) == FALSE) && (BattlerData_GetBattlerType(battlerData) & BATTLER_TYPE_SOLO_ENEMY)) {
                    defender = battler;
                    break;
                }
            }
        }

        if (battleCtx->battlerCounter != maxBattlers) {
            battleCtx->battlerCounter++;
        }
    } else if (range == RANGE_ALL_ADJACENT) { // e.g., Earthquake, Surf
        int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

        // Assign the first possible living target based on speed order
        for (battleCtx->battlerCounter = 0; battleCtx->battlerCounter < maxBattlers; battleCtx->battlerCounter++) {
            int battler = battleCtx->monSpeedOrder[battleCtx->battlerCounter];

            // Only care that this battler is not the attacker
            if (battleCtx->battleMons[battler].curHP != 0 && battler != attacker) {
                defender = battler;
                break;
            }
        }

        if (battleCtx->battlerCounter != maxBattlers) {
            battleCtx->battlerCounter++;
        }
    } else if (range == RANGE_USER_OR_ALLY && randomize == TRUE) { // e.g., Acupressure
        if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES)
            && LCRNG_Next() % 2 == 0) {
            defender = BattleSystem_GetPartner(battleSys, attacker);
            if (battleCtx->battleMons[defender].curHP == 0) {
                defender = attacker;
            }
        } else {
            defender = attacker;
        }
    } else if (range == RANGE_SINGLE_TARGET_ME_FIRST && randomize == TRUE) { // e.g., Me First
        defender = BattleSystem_RandomOpponent(battleSys, battleCtx, attacker);
    } else if (range == RANGE_OPPONENT_SIDE) { // e.g., Spikes, Stealth Rock
        defender = BattleSystem_RandomOpponent(battleSys, battleCtx, attacker);
    } else if (range == RANGE_USER // e.g., Swords Dance
        || range == RANGE_USER_SIDE // e.g., Light Screen, Reflect
        || range == RANGE_SINGLE_TARGET_SPECIAL // e.g., Counter, Mirror Coat
        || range == RANGE_FIELD) { // e.g., Sunny Day
        defender = attacker;
    } else if (range == RANGE_ALLY) { // e.g., Helping Hand
        if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) {
            defender = BattleSystem_GetPartner(battleSys, attacker);
        } else {
            defender = attacker;
        }
    } else if (range == RANGE_USER_OR_ALLY) { // e.g., Acupressure
        if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_DOUBLES) {
            defender = battleCtx->battlerActions[attacker][BATTLE_ACTION_CHOOSE_TARGET];
            if (battleCtx->battleMons[defender].curHP == 0) {
                defender = attacker;
            }
        } else {
            defender = attacker;
        }
    } else if (range == RANGE_RANDOM_OPPONENT || randomize == TRUE) { // e.g., Outrage, Thrash, any other reason the move should be randomly targeted
        int opponents[2];
        int battleType = BattleSystem_GetBattleType(battleSys);
        int enemySide = BattleSystem_GetBattlerSide(battleSys, attacker) ^ 1;

        opponents[0] = BattleSystem_GetEnemyInSlot(battleSys, attacker, ENEMY_IN_SLOT_RIGHT);
        opponents[1] = BattleSystem_GetEnemyInSlot(battleSys, attacker, ENEMY_IN_SLOT_LEFT);

        if (battleType & BATTLE_TYPE_DOUBLES) {
            if (battleCtx->sideConditions[enemySide].followMe
                && battleCtx->battleMons[battleCtx->sideConditions[enemySide].followMeUser].curHP) {
                // If Follow Me is active and the user is still alive, re-point all targets toward them
                defender = battleCtx->sideConditions[enemySide].followMeUser;
            } else if (battleCtx->battleMons[opponents[0]].curHP
                && battleCtx->battleMons[opponents[1]].curHP) {
                defender = opponents[LCRNG_Next() & 1];
            } else if (battleCtx->battleMons[opponents[0]].curHP) {
                defender = opponents[0];
            } else if (battleCtx->battleMons[opponents[1]].curHP) {
                defender = opponents[1];
            }
        } else if (battleCtx->battleMons[attacker ^ 1].curHP) {
            defender = attacker ^ 1;
        }
    } else { // the usual single-target moves, e.g., Flamethrower, Thunderbolt
        int enemySide = BattleSystem_GetBattlerSide(battleSys, attacker) ^ 1;
        int target = battleCtx->battlerActions[attacker][BATTLE_ACTION_CHOOSE_TARGET];
        int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

        if (battleCtx->sideConditions[enemySide].followMe
            && battleCtx->battleMons[battleCtx->sideConditions[enemySide].followMeUser].curHP) {
            // If Follow Me is active and the user is still alive, re-point all targets toward them
            defender = battleCtx->sideConditions[enemySide].followMeUser;
        } else if (battleCtx->battleMons[target].curHP) {
            defender = target;
        } else {
            // If the original target is no longer alive, try to target their partner instead
            target = BattleSystem_RandomOpponent(battleSys, battleCtx, attacker);
            if (battleCtx->battleMons[target].curHP) {
                defender = target;
            }
        }
    }

    return defender;
}
