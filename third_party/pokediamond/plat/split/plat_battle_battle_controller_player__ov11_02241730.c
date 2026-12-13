#include "battle/battle_controller_player.h"

#include "nitro/types.h"
#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/game_options.h"
#include "constants/heap.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/narc.h"
#include "constants/pokemon.h"
#include "constants/species.h"
#include "generated/abilities.h"
#include "generated/game_records.h"
#include "generated/trainer_classes.h"

#include "struct_decls/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/trainer.h"

#include "battle/ai_context.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_display.h"
#include "battle/battle_lib.h"
#include "battle/battle_main.h"
#include "battle/battle_script.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/message_defs.h"

#include "bag.h"
#include "communication_system.h"
#include "flags.h"
#include "heap.h"
#include "item.h"
#include "move_table.h"
#include "party.h"
#include "pokemon.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "trainer_info.h"

#include "res/battle/scripts/sub_seq.naix"

enum BattleControllerState {
    STATE_PROCESSING = 0,
    STATE_BREAK_OUT,
    STATE_DONE
};

typedef void (*BattleControlFunc)(BattleSystem *, BattleContext *);

void BattleControllerPlayer_InitBattleMons(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_StartEncounter(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_TrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_ShowBattleMon(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_InitCommandSelection(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_CommandSelectionInput(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_CalcTurnOrder(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_CheckPreMoveActions(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_BranchActions(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_CheckFieldConditions(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_CheckMonConditions(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_CheckSideConditions(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_TurnEnd(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_FightCommand(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_ItemCommand(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_SwitchCommand(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_FleeCommand(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_SafariBallCommand(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_SafariBaitCommand(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_SafariRockCommand(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_SafariFleeCommand(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_ExecScript(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_BeforeMove(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_TryMove(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_PrimaryEffect(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_CheckMoveFailure(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_UseMove(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_UpdateHP(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_AfterMoveMessage(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_LeftoverState29(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_AfterMoveEffects(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_LoopMultiHit(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_LeftoverState32(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_LoopWhileFainted(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_LoopSpreadMoves(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_FaintAfterSelfdestruct(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_TriggerAfterHitEffects(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_LeftoverState37(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_UpdateMoveBuffers(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_MoveEnd(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_CheckAnyFainted(BattleSystem *battleSys, BattleContext *battleCtx);
static void BattleControllerPlayer_HandleResult(BattleSystem *battleSys, BattleContext *battleCtx);
static void BattleControllerPlayer_HandleResult(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_EndFight(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_EndWait(BattleSystem *battleSys, BattleContext *battleCtx);

int BattleControllerPlayer_CheckObedience(BattleSystem *battleSys, BattleContext *battleCtx, int *nextSeq);
BOOL BattleControllerPlayer_DecrementPP(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_HasNoTarget(BattleSystem *battleSys, BattleContext *battleCtx);
int BattleControllerPlayer_CheckTypeChart(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_CheckStatusDisruption(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_TriggerImmunityAbilities(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_LoadQuickClawCheck(BattleSystem *battleSys, BattleContext *battleCtx);
int BattleControllerPlayer_CheckMoveHitAccuracy(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int move);
int BattleControllerPlayer_CheckMoveHitOverrides(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int move);
BOOL BattleControllerPlayer_MoveStolen(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_ReplaceFainted(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_CheckBattleOver(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_MustSelectTarget(BattleSystem *battleSys, BattleContext *battleCtx, u8 battler, u32 battleType, int *range, int moveSlot, u32 *target);
void BattleControllerPlayer_ClearFlags(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_AnyFainted(BattleContext *battleCtx, int nextCmd, int nextCmdNoFainted, BOOL onlyFaint);
BOOL BattleControllerPlayer_AnyExpPayout(BattleContext *battleCtx, int nextCmd, int nextCmdNoExp);
void BattleControllerPlayer_UpdateFlagsWhenHit(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_TriggerAfterMoveHitEffects(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_CriticalMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_FollowupMessage(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_RageBuilding(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_CheckExtraFlinch(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL BattleControllerPlayer_ToggleSemiInvulnMons(BattleSystem *battleSys, BattleContext *battleCtx);
static void BattleControllerPlayer_InitAI(BattleSystem *battleSys, BattleContext *battleCtx);
static void BattleSystem_RecordCommand(BattleSystem *battleSys, BattleContext *battleCtx);

extern u32 gTrainerAITable[];

extern const BattleControlFunc sBattleControlCommands[];

void *BattleContext_New(BattleSystem *battleSys);

BOOL BattleContext_Main(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleContext_Free(BattleContext *battleCtx);

void BattleControllerPlayer_CheckMoveHit(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int move);

void BattleControllerPlayer_InitBattleMons(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_StartEncounter(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_TrainerMessage(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_ShowBattleMon(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_InitCommandSelection(BattleSystem *battleSys, BattleContext *battleCtx);

enum CommandSelectionState {
    COMMAND_SELECTION_INIT = 0,
    COMMAND_SELECTION_SELECT,
    COMMAND_SELECTION_SELECT2,
    COMMAND_SELECTION_MOVE_SELECT_INIT,
    COMMAND_SELECTION_MOVE_SELECT,
    COMMAND_SELECTION_TARGET_SELECT_INIT,
    COMMAND_SELECTION_TARGET_SELECT,
    COMMAND_SELECTION_ITEM_SELECT_INIT,
    COMMAND_SELECTION_ITEM_SELECT,
    COMMAND_SELECTION_PARTY_SELECT_INIT,
    COMMAND_SELECTION_PARTY_SELECT,
    COMMAND_SELECTION_RUN_SELECT_INIT,
    COMMAND_SELECTION_RUN_SELECT,
    COMMAND_SELECTION_WAIT,
    COMMAND_SELECTION_END,
    COMMAND_SELECTION_ALERT_MESSAGE_WAIT,
    COMMAND_SELECTION_STRUGGLE_MESSAGE,
    COMMAND_SELECTION_CLEAR_TOUCH_SCREEN,
};

static inline BOOL SingleControllerForSide(BattleContext *battleCtx, int battler, int side)
{
    return battler == side + 2 && battleCtx->curCommandState[side] != COMMAND_SELECTION_END;
}

void BattleControllerPlayer_CommandSelectionInput(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_CalcTurnOrder(BattleSystem *battleSys, BattleContext *battleCtx);

enum PreMoveActionState {
    PRE_MOVE_ACTION_START = 0,

    PRE_MOVE_ACTION_STATE_TIGHTEN_FOCUS = PRE_MOVE_ACTION_START,
    PRE_MOVE_ACTION_STATE_CHECK_RAGE_FLAG,
    PRE_MOVE_ACTION_STATE_SPEED_RNG,

    PRE_MOVE_ACTION_END
};

void BattleControllerPlayer_CheckPreMoveActions(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_BranchActions(BattleSystem *battleSys, BattleContext *battleCtx);

enum FieldCondCheckState {
    FIELD_COND_CHECK_START = 0,

    FIELD_COND_CHECK_STATE_REFLECT = FIELD_COND_CHECK_START,
    FIELD_COND_CHECK_STATE_LIGHT_SCREEN,
    FIELD_COND_CHECK_STATE_MIST,
    FIELD_COND_CHECK_STATE_SAFEGUARD,
    FIELD_COND_CHECK_STATE_TAILWIND,
    FIELD_COND_CHECK_STATE_LUCKY_CHANT,
    FIELD_COND_CHECK_STATE_WISH,
    FIELD_COND_CHECK_STATE_RAINING,
    FIELD_COND_CHECK_STATE_SANDSTORM,
    FIELD_COND_CHECK_STATE_SUNNY,
    FIELD_COND_CHECK_STATE_HAILING,
    FIELD_COND_CHECK_STATE_DEEP_FOG,
    FIELD_COND_CHECK_STATE_GRAVITY,

    FIELD_COND_CHECK_END
};

static inline void PrepareSubroutineSequence(BattleContext *battleCtx, int script)
{
    LOAD_SUBSEQ(script);
    battleCtx->commandNext = battleCtx->command;
    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
}

static inline void StepFieldConditionCheck(BattleContext *battleCtx, int state)
{
    if (state == STATE_PROCESSING) {
        battleCtx->fieldConditionCheckState++;
        battleCtx->fieldConditionCheckTemp = 0;
    }
}

void BattleControllerPlayer_CheckFieldConditions(BattleSystem *battleSys, BattleContext *battleCtx);

enum MonCondCheckState {
    MON_COND_CHECK_START = 0,

    MON_COND_CHECK_STATE_INGRAIN = MON_COND_CHECK_START,
    MON_COND_CHECK_STATE_AQUA_RING,
    MON_COND_CHECK_STATE_ABILITY,
    MON_COND_CHECK_STATE_USE_ITEM,
    MON_COND_CHECK_STATE_LEFTOVERS,
    MON_COND_CHECK_STATE_LEECH_SEED,
    MON_COND_CHECK_STATE_POISON,
    MON_COND_CHECK_STATE_TOXIC,
    MON_COND_CHECK_STATE_BURN,
    MON_COND_CHECK_STATE_NIGHTMARE,
    MON_COND_CHECK_STATE_CURSE,
    MON_COND_CHECK_STATE_BIND,
    MON_COND_CHECK_STATE_BAD_DREAMS,
    MON_COND_CHECK_STATE_UPROAR,
    MON_COND_CHECK_STATE_THRASH,
    MON_COND_CHECK_STATE_DISABLE,
    MON_COND_CHECK_STATE_ENCORE,
    MON_COND_CHECK_STATE_LOCK_ON,
    MON_COND_CHECK_STATE_CHARGE,
    MON_COND_CHECK_STATE_TAUNT,
    MON_COND_CHECK_STATE_MAGNET_RISE,
    MON_COND_CHECK_STATE_HEAL_BLOCK,
    MON_COND_CHECK_STATE_EMBARGO,
    MON_COND_CHECK_STATE_YAWN,
    MON_COND_CHECK_STATE_ITEM_CONDITION,
    MON_COND_CHECK_STATE_ITEM_DETRIMENTAL_EFFECT,

    MON_COND_CHECK_END
};

void BattleControllerPlayer_CheckMonConditions(BattleSystem *battleSys, BattleContext *battleCtx);

enum SideCondCheckState {
    SIDE_COND_CHECK_START = 0,

    SIDE_COND_CHECK_STATE_FUTURE_SIGHT = SIDE_COND_CHECK_START,
    SIDE_COND_CHECK_STATE_PERISH_SONG,
    SIDE_COND_CHECK_STATE_TRICK_ROOM,

    SIDE_COND_CHECK_END
};

void BattleControllerPlayer_CheckSideConditions(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_TurnEnd(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_FightCommand(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_ItemCommand(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_SwitchCommand(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_FleeCommand(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_SafariBallCommand(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_SafariBaitCommand(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_SafariRockCommand(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_SafariFleeCommand(BattleSystem *battleSys, BattleContext *battleCtx);

enum ObedienceCheckResult {
    OBEY_CHECK_SUCCESS = 0,
    OBEY_CHECK_DO_NOTHING,
    OBEY_CHECK_DIFFERENT_MOVE,
    OBEY_CHECK_HIT_SELF
};

/**
 * @brief Check if the attacking battler obeys its trainer.
 *
 * If the obedience check is failed, then nextSeq will be populated with an
 * interjecting subroutine sequence that should be invoked instead of the
 * move that its trainer chose.
 *
 * @param battleSys
 * @param battleCtx
 * @param[out] nextSeq  A subroutine sequence to override the chosen move
 * @return A value from enum ObedienceCheckResult describing the check result
 */
int BattleControllerPlayer_CheckObedience(BattleSystem *battleSys, BattleContext *battleCtx, int *nextSeq);

/**
 * @brief Determine the PP cost for a particular move (depending on its target(s))
 * and decucts that amount from the used move.
 *
 * @param battleSys
 * @param battleCtx
 * @return Always FALSE.
 */
BOOL BattleControllerPlayer_DecrementPP(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Determine if the currently-used move still has a valid target.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if the move should now fail due to having no target; FALSE otherwise.
 */
BOOL BattleControllerPlayer_HasNoTarget(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Invoke the type-effectiveness chart to determine the current move's
 * effectiveness on its target.
 *
 * Note: Levitate is included in the type-effectiveness chart as a functional
 * immunity to Ground-type attacks.
 *
 * @param battleSys
 * @param battleCtx
 * @return Always 0.
 */
int BattleControllerPlayer_CheckTypeChart(BattleSystem *battleSys, BattleContext *battleCtx);

enum CheckStatusState {
    CHECK_STATUS_START = 0,

    CHECK_STATUS_STATE_SLEEP,
    CHECK_STATUS_STATE_FREEZE,
    CHECK_STATUS_STATE_TRUANT,
    CHECK_STATUS_STATE_RECHARGING,
    CHECK_STATUS_STATE_FLINCH,
    CHECK_STATUS_STATE_DISABLE,
    CHECK_STATUS_STATE_TAUNT,
    CHECK_STATUS_STATE_IMPRISON,
    CHECK_STATUS_STATE_GRAVITY,
    CHECK_STATUS_STATE_HEAL_BLOCK,
    CHECK_STATUS_STATE_CONFUSION,
    CHECK_STATUS_STATE_PARALYSIS,
    CHECK_STATUS_STATE_ATTRACT,
    CHECK_STATUS_STATE_BIDE,
    CHECK_STATUS_STATE_SELF_THAW,

    CHECK_STATUS_END,
};

enum CheckStatusAction {
    CHECK_STATUS_LOOP_BACK = 0,
    CHECK_STATUS_DISRUPT_MOVE, // wholly disrupt the move; attacker does not get a turn
    CHECK_STATUS_GO_TO_SCRIPT, // execute a given script, then proceed with the chosen move
    CHECK_STATUS_DONE,
};

/**
 * @brief Determine if status should disrupt the attacker's current turn.
 *
 * "Disruption" is defined as the attacker functionally wasting a turn, e.g.,
 * continuing to sleep, or being fully paralyzed. Some status conditions have a
 * "partial disruption," where an interjecting subroutine will be run before
 * the attacker executes its move, e.g. confusion or infatuation.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if there is a disruption effect to apply or an interjecting
 * script to invoke before the attacker executes its move for turn.
 */
BOOL BattleControllerPlayer_CheckStatusDisruption(BattleSystem *battleSys, BattleContext *battleCtx);

enum ImmunityAbilityState {
    IMMUNITY_ABILITY_STATE_START = 0,

    IMMUNITY_ABILITY_STATE_CHECK = IMMUNITY_ABILITY_STATE_START,

    IMMUNITY_ABILITY_STATE_END
};

/**
 * @brief Trigger any applicable immunity abilities.
 *
 * Immunity abilities include (but are not limited to) those similar to:
 * - Volt Absorb
 * - Flash Fire
 * - Soundproof
 *
 * Of note: Levitate is *not* checked here; it is checked as part of the type-
 * effectiveness chart.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if there is an interjecting subroutine to execute instead of
 * the rest of the user's move.
 */
BOOL BattleControllerPlayer_TriggerImmunityAbilities(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Load the Quick Claw effect subroutine sequence.
 *
 * Activation checks are all handled within the loaded subroutine sequence.
 *
 * @param battleSys
 * @param battleCtx
 * @return Always TRUE.
 */
BOOL BattleControllerPlayer_LoadQuickClawCheck(BattleSystem *battleSys, BattleContext *battleCtx);

#include "data/hit_rate_stages.h"

static inline int CalcMoveType(BattleContext *battleCtx, int attacker, int move)
{
    if (Battler_Ability(battleCtx, attacker) == ABILITY_NORMALIZE) {
        return TYPE_NORMAL;
    } else if (battleCtx->moveType) {
        return battleCtx->moveType;
    }

    return MOVE_DATA(move).type;
}

/**
 * @brief Check if an attacker's specified move will hit a defender.
 *
 * This is the basic Accuracy formula. It does NOT handle special cases such as:
 * - OHKO moves
 * - perfectly-accurate moves (e.g. Aerial Ace, Vital Throw)
 * - moves which become perfectly-accurate in certain weather conditions
 * - effects which override the standard accuracy formula (e.g. No Guard)
 *
 * If the move is deemed to miss its target, then the move status flags will be
 * updated with MOVE_STATUS_MISSED.
 *
 * @param battleSys
 * @param battleCtx
 * @param attacker  The attacking battler
 * @param defender  The defending battler
 * @param move      The attacker's move
 * @return Always 0.
 */
int BattleControllerPlayer_CheckMoveHitAccuracy(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int move);

/**
 * @brief Check if any effects will override an attacker's move hitting its
 * target.
 *
 * This is where the following effects are checked:
 * - Protect
 * - Lock-On / Mind Reader
 * - No Guard
 * - Thunder / Blizzard (in rain / hail, respectively)
 * - Semi-invulnerability (Fly, Bounce, Dig, Dive, Shadow Force)
 *
 * @param battleSys
 * @param battleCtx
 * @param attacker  The attacking battler
 * @param defender  The defending battler
 * @param move      The attacker's move
 * @return Always 0.
 */
int BattleControllerPlayer_CheckMoveHitOverrides(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int move);

/**
 * @brief Check if the attacker's move for the turn has been stolen.
 *
 * A move can be stolen either by targeting a battler which used Magic Coat
 * or by using a move which can be affected by Snatch. If a move is stolen
 * in this way, then an interjecting subroutine will be loaded into the
 * sequence buffer for execution.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if the move should be stolen and its targets updated, FALSE
 * otherwise.
 */
BOOL BattleControllerPlayer_MoveStolen(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_ExecScript(BattleSystem *battleSys, BattleContext *battleCtx);

enum BeforeMoveState {
    BEFORE_MOVE_START = 0,

    BEFORE_MOVE_STATE_QUICK_CLAW = BEFORE_MOVE_START,
    BEFORE_MOVE_STATE_STATUS_DISRUPTION,
    BEFORE_MOVE_STATE_CHECK_OBEDIENCE,
    BEFORE_MOVE_STATE_DECREMENT_PP,
    BEFORE_MOVE_STATE_CHECK_TARGET_EXISTS,
    BEFORE_MOVE_STATE_CHECK_STOLEN,
    BEFORE_MOVE_STATE_REDIRECT_TARGET,

    BEFORE_MOVE_END,
};

void BattleControllerPlayer_BeforeMove(BattleSystem *battleSys, BattleContext *battleCtx);

enum TryMoveState {
    TRY_MOVE_START = 0,

    TRY_MOVE_STATE_CHECK_VALID_TARGET = TRY_MOVE_START,
    TRY_MOVE_STATE_TRIGGER_REDIRECTION_ABILITIES,
    TRY_MOVE_STATE_CHECK_MOVE_HITS,
    TRY_MOVE_STATE_CHECK_MOVE_HIT_OVERRIDES,
    TRY_MOVE_STATE_CHECK_TYPE_CHART,
    TRY_MOVE_STATE_TRIGGER_IMMUNITY_ABILITIES,

    TRY_MOVE_END,
};

void BattleControllerPlayer_TryMove(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_PrimaryEffect(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_CheckMoveFailure(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_UseMove(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_UpdateHP(BattleSystem *battleSys, BattleContext *battleCtx);

enum AfterMoveMessageState {
    AFTER_MOVE_MESSAGE_START = 0,

    ONE_HIT_CRITICAL = 0,
    ONE_HIT_STATUS,
    ONE_HIT_TRIGGER_SECONDARY,
    ONE_HIT_FORM_CHANGE,
    ONE_HIT_RAGE,
    ONE_HIT_TRIGGER_ABILITY,
    ONE_HIT_EXTRA_FLINCH,

    MULTI_HIT_CRITICAL = 0,
    MULTI_HIT_TRIGGER_SECONDARY,
    MULTI_HIT_FORM_CHANGE,
    MULTI_HIT_RAGE,
    MULTI_HIT_TRIGGER_ABILITY,
    MULTI_HIT_STATUS,
    MULTI_HIT_EXTRA_FLINCH,
};

void BattleControllerPlayer_AfterMoveMessage(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_LeftoverState29(BattleSystem *battleSys, BattleContext *battleCtx);

static inline int CalcCurrentMoveType(BattleContext *battleCtx)
{
    if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_NORMALIZE) {
        return TYPE_NORMAL;
    } else if (battleCtx->moveType) {
        return battleCtx->moveType;
    }

    return CURRENT_MOVE_DATA.type;
}

enum AfterMoveEffectState {
    AFTER_MOVE_EFFECT_START = 0,

    AFTER_MOVE_EFFECT_TOGGLE_VANISH_FLAG = AFTER_MOVE_EFFECT_START,
    AFTER_MOVE_EFFECT_SYNCHRONIZE_STATUS,
    AFTER_MOVE_EFFECT_TRIGGER_SWITCH_IN_EFFECTS,
    AFTER_MOVE_EFFECT_ATTACKER_ITEM,
    AFTER_MOVE_EFFECT_DEFENDER_ITEM,
    AFTER_MOVE_EFFECT_TRIGGER_ITEMS_ON_HIT,
    AFTER_MOVE_EFFECT_THAW_DEFENDER,
    AFTER_MOVE_EFFECT_HELD_ITEM_STATUS,

    AFTER_MOVE_EFFECT_END
};

void BattleControllerPlayer_AfterMoveEffects(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_LeftoverState32(BattleSystem *battleSys, BattleContext *battleCtx)
{
    return;
}

void BattleControllerPlayer_LoopMultiHit(BattleSystem *battleSys, BattleContext *battleCtx)
{
    if (battleCtx->multiHitNumHits) {
        if (battleCtx->faintedMon == BATTLER_NONE
            && (ATTACKING_MON.status & MON_CONDITION_SLEEP) == FALSE // e.g., Effect Spore
            && (battleCtx->moveStatusFlags & MOVE_STATUS_MULTI_HIT_DISRUPTED) == FALSE) {
            if (--battleCtx->multiHitCounter) {
                battleCtx->multiHitLoop = TRUE;
                BattleSystem_SetupLoop(battleSys, battleCtx);

                battleCtx->battleStatusMask &= ~SYSCTL_PLAYED_MOVE_ANIMATION; // force the animation to play again
                battleCtx->multiHitCheckFlags = battleCtx->multiHitAccuracyCheck;

                BattleSystem_LoadScript(battleCtx, NARC_INDEX_BATTLE__SKILL__WAZA_SEQ, battleCtx->moveCur); // reload the move's script
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                battleCtx->commandNext = BATTLE_CONTROL_TRY_MOVE;
            } else {
                battleCtx->msgTemp = battleCtx->multiHitNumHits;

                LOAD_SUBSEQ(subscript_hit_x_times);
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                battleCtx->commandNext = BATTLE_CONTROL_LOOP_FAINTED;
            }
        } else {
            if (battleCtx->faintedMon != BATTLER_NONE || (ATTACKING_MON.status & MON_CONDITION_SLEEP)) {
                // If an effect (such as Effect Spore) puts the attacker to sleep or the target faints
                // during the multi-hit loop, immediately terminate it.
                battleCtx->msgTemp = battleCtx->multiHitNumHits - battleCtx->multiHitCounter + 1;
            } else {
                battleCtx->msgTemp = battleCtx->multiHitNumHits - battleCtx->multiHitCounter;
            }

            LOAD_SUBSEQ(subscript_hit_x_times);
            battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
            battleCtx->commandNext = BATTLE_CONTROL_LOOP_FAINTED;
        }

        BattleController_EmitClearMessageBox(battleSys);
    } else {
        battleCtx->command = BATTLE_CONTROL_LOOP_FAINTED;
    }
}

void BattleControllerPlayer_LoopWhileFainted(BattleSystem *battleSys, BattleContext *battleCtx)
{
    if (battleCtx->battleStatusMask & SYSCTL_MON_FAINTED) {
        BattleControllerPlayer_AnyFainted(battleCtx, BATTLE_CONTROL_LOOP_FAINTED, BATTLE_CONTROL_LOOP_FAINTED, FALSE);
    } else {
        battleCtx->command = BATTLE_CONTROL_LOOP_SPREAD_MOVES;
    }
}

void BattleControllerPlayer_LoopSpreadMoves(BattleSystem *battleSys, BattleContext *battleCtx)
{
    if (battleCtx->battleStatusMask2 & SYSCTL_MAGIC_COAT_REFLECTED) {
        battleCtx->battleStatusMask2 &= ~SYSCTL_MAGIC_COAT_REFLECTED;
        battleCtx->defender = battleCtx->attacker;
        battleCtx->attacker = battleCtx->magicCoatMon;
    }

    BattleControllerPlayer_UpdateFlagsWhenHit(battleSys, battleCtx);

    if (CURRENT_MOVE_DATA.range == RANGE_ADJACENT_OPPONENTS
        && (battleCtx->battleStatusMask & SYSCTL_CHECK_LOOP_ONLY_ONCE) == FALSE
        && battleCtx->battlerCounter < BattleSystem_GetMaxBattlers(battleSys)) {
        battleCtx->multiHitCheckFlags = SYSCTL_HIT_MULTIPLE_TARGETS;

        int maxBattlers = BattleSystem_GetMaxBattlers(battleSys); // unused, but must stay to match
        BattlerData *battlerData = BattleSystem_GetBattlerData(battleSys, battleCtx->attacker);
        u8 battlerType = BattlerData_GetBattlerType(battlerData);

        do {
            int battler = battleCtx->monSpeedOrder[battleCtx->battlerCounter++];
            if ((battleCtx->battlersSwitchingMask & FlagIndex(battler)) == FALSE && battleCtx->battleMons[battler].curHP) {
                battlerData = BattleSystem_GetBattlerData(battleSys, battler);

                // Loop back to the start of the move if battlers are on opposite sides
                if (((battlerType & BATTLER_THEM) && (BattlerData_GetBattlerType(battlerData) & BATTLER_THEM) == FALSE)
                    || ((battlerType & BATTLER_THEM) == FALSE && (BattlerData_GetBattlerType(battlerData) & BATTLER_THEM))) {
                    BattleSystem_SetupLoop(battleSys, battleCtx);
                    battleCtx->defender = battler;
                    battleCtx->command = BATTLE_CONTROL_BEFORE_MOVE;
                    break;
                }
            }
        } while (battleCtx->battlerCounter < BattleSystem_GetMaxBattlers(battleSys));

        BattleController_EmitClearMessageBox(battleSys);
    } else if (CURRENT_MOVE_DATA.range == RANGE_ALL_ADJACENT
        && (battleCtx->battleStatusMask & SYSCTL_CHECK_LOOP_ONLY_ONCE) == FALSE
        && battleCtx->battlerCounter < BattleSystem_GetMaxBattlers(battleSys)) {
        battleCtx->multiHitCheckFlags = SYSCTL_HIT_MULTIPLE_TARGETS;
        int maxBattlers = BattleSystem_GetMaxBattlers(battleSys); // unused, but must stay to match.

        do {
            int battler = battleCtx->monSpeedOrder[battleCtx->battlerCounter++];
            if ((battleCtx->battlersSwitchingMask & FlagIndex(battler)) == FALSE
                && battleCtx->battleMons[battler].curHP
                && battler != battleCtx->attacker) {
                BattleSystem_SetupLoop(battleSys, battleCtx);
                battleCtx->defender = battler;
                battleCtx->command = BATTLE_CONTROL_BEFORE_MOVE;
                break;
            }
        } while (battleCtx->battlerCounter < BattleSystem_GetMaxBattlers(battleSys));

        BattleController_EmitClearMessageBox(battleSys);
    } else {
        battleCtx->command = BATTLE_CONTROL_FAINT_AFTER_SELFDESTRUCT;
    }
}

void BattleControllerPlayer_FaintAfterSelfdestruct(BattleSystem *battleSys, BattleContext *battleCtx)
{
    if (battleCtx->battleStatusMask & SYSCTL_MON_SELFDESTRUCTED) {
        battleCtx->faintedMon = LowestBit((battleCtx->battleStatusMask & SYSCTL_MON_SELFDESTRUCTED) >> SYSCTL_MON_SELFDESTRUCTED_SHIFT);
        battleCtx->battleStatusMask &= ~SYSCTL_MON_SELFDESTRUCTED;

        LOAD_SUBSEQ(subscript_after_selfdestruct);
        battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
        battleCtx->commandNext = BATTLE_CONTROL_TRIGGER_AFTER_HIT_EFFECTS;
    } else {
        battleCtx->command = BATTLE_CONTROL_TRIGGER_AFTER_HIT_EFFECTS;
    }
}

void BattleControllerPlayer_TriggerAfterHitEffects(BattleSystem *battleSys, BattleContext *battleCtx)
{
    if (BattleControllerPlayer_TriggerAfterMoveHitEffects(battleSys, battleCtx) == TRUE) {
        return;
    }

    battleCtx->command = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;
}

void BattleControllerPlayer_LeftoverState37(BattleSystem *battleSys, BattleContext *battleCtx)
{
    return;
}

void BattleControllerPlayer_UpdateMoveBuffers(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_MoveEnd(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_CheckAnyFainted(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_HandleResult(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_HandleResult(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_EndFight(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_EndWait(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Try to replace any and all fainted battlers.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if an interjecting subroutine should be executed.
 */
BOOL BattleControllerPlayer_ReplaceFainted(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if the battle is over.
 *
 * Battle result flags will be updated as part of this routine according to the
 * final state. Additionally, victory music will be loaded according to the
 * defeated trainer's class.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if the battle is over (regardless of the result); FALSE if the
 * battle is still in-progress.
 */
BOOL BattleControllerPlayer_CheckBattleOver(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Determine if the battler must select its target according to the move
 * selected.
 *
 * @param battleSys
 * @param battleCtx
 * @param battler       The battler choosing its move.
 * @param battleType
 * @param[out] range    Outputs the range of the move being used.
 * @param moveSlot      The slot in the battler's move-pool.
 * @param[out] target   Outputs where to initialize the target selection cursor.
 * @return TRUE if the user must select a target for its move; FALSE otherwise.
 */
BOOL BattleControllerPlayer_MustSelectTarget(BattleSystem *battleSys, BattleContext *battleCtx, u8 battler, u32 battleType, int *range, int moveSlot, u32 *target);

/**

 * condition flags as requested.
 *
 * @param battleSys
 * @param battleCtx
 */
void BattleControllerPlayer_ClearFlags(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if there are any fainted battlers and load the appropriate
 * subroutine.
 *
 * If a battler is fainted, then its command will be re-assigned so as to flag
 * it as functionally done for the turn.
 *
 * @param battleCtx
 * @param nextCmd           The next command to queue if a battler has fainted.
 * @param nextCmdNoFainted  The next command to queue if no battler has fainted.
 * @param onlyFaint         If TRUE, then standard FAINT_MON subroutine will be
 *                          loaded if any battler has fainted. If FALSE, then the
 *                          subroutine which checks for on-faint triggers will be
 *                          loaded instead (e.g., Destiny Bond, Grudge).
 * @return TRUE if any battler has fainted; FALSE if none have fainted.
 */
BOOL BattleControllerPlayer_AnyFainted(BattleContext *battleCtx, int nextCmd, int nextCmdNoFainted, BOOL onlyFaint);

/**
 * @brief Check if any battlers should be paid experience points and load the
 * appropriate subroutine.
 *
 * @param battleCtx
 * @param nextCmd       The next command to queue if a battler has fainted.
 * @param nextCmdNoExp  The next command to queue if no battler has fainted.
 * @return TRUE if the exp payout subroutine should be invoked; FALSE otherwise.
 */
BOOL BattleControllerPlayer_AnyExpPayout(BattleContext *battleCtx, int nextCmd, int nextCmdNoExp);

/**
 * @brief Update any and all flags appropriate to being hit by a move.
 *
 * @param battleSys
 * @param battleCtx
 */
void BattleControllerPlayer_UpdateFlagsWhenHit(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Load the Critical Hit message subroutine.
 *
 * @param battleSys
 * @param battleCtx
 * @return Always TRUE.
 */
BOOL BattleControllerPlayer_CriticalMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Load the follow-up message subroutine.
 *
 * This subroutine is responsible for displaying messages such as the "But
 * nothing happened!" message for Splash, "It's a one-hit KO!" for OHKO moves,
 * and the effectiveness-messages that display after a move hits.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if the follow-up subroutine should be executed; FALSE otherwise.
 */
BOOL BattleControllerPlayer_FollowupMessage(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Load the Rage Is Building subroutine sequence, if applicable.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if the subroutine was loaded for execution; FALSE otherwise.
 */
BOOL BattleControllerPlayer_RageBuilding(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Check if an additional flinch effect should be applied due to King's
 * Rock.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if the flinch should be applied; FALSE otherwise.
 */
BOOL BattleControllerPlayer_CheckExtraFlinch(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Toggles the visibility of a semi-invulnerable battler off.
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if a semi-invulnerable battler should be made visible; FALSE
 * otherwise.
 */
BOOL BattleControllerPlayer_ToggleSemiInvulnMons(BattleSystem *battleSys, BattleContext *battleCtx);

enum AfterMoveHitState {
    AFTER_MOVE_HIT_START = 0,

    AFTER_MOVE_HIT_STATE_RAGE = AFTER_MOVE_HIT_START,
    AFTER_MOVE_HIT_STATE_SHELL_BELL,
    AFTER_MOVE_HIT_STATE_LIFE_ORB,

    AFTER_MOVE_HIT_STATE_END
};

/**
 * @brief Trigger effects which apply after a move hits its target.
 *
 * This handles:
 * - turning off the Rage flag if the attacker did not use Rage again
 * - granting Shell Bell HP restoration
 * - deducting HP due to Life Orb
 *
 * @param battleSys
 * @param battleCtx
 * @return TRUE if any interjecting subroutine must be executed; FALSE otherwise.
 */
BOOL BattleControllerPlayer_TriggerAfterMoveHitEffects(BattleSystem *battleSys, BattleContext *battleCtx);

/**
 * @brief Initialize the battle AI with appropriate items from loaded trainer
 * data.
 *
 * @param battleSys
 * @param battleCtx
 */
void BattleControllerPlayer_InitAI(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleSystem_RecordCommand(BattleSystem *battleSys, BattleContext *battleCtx);
