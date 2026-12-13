#include "pch/global_pch.h"
#define BattleController_EmitPrintLinkWaitMessage ov11_022564CC
#define BattleSystem_GetPartner ov11_022302BC
#define FlagIndex MaskOfFlagNo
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
#include "data/hit_rate_stages.h"

enum BattleControllerState {
    STATE_PROCESSING = 0,
    STATE_BREAK_OUT,
    STATE_DONE
};
enum CommandSelectionState {
    COMMAND_SELECTION_INIT = 0,
    COMMAND_SELECTION_SELECT,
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
enum PreMoveActionState {
    PRE_MOVE_ACTION_START = 0,

    PRE_MOVE_ACTION_STATE_TIGHTEN_FOCUS = PRE_MOVE_ACTION_START,
    PRE_MOVE_ACTION_STATE_CHECK_RAGE_FLAG,
    PRE_MOVE_ACTION_STATE_SPEED_RNG,

    PRE_MOVE_ACTION_END
};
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
enum SideCondCheckState {
    SIDE_COND_CHECK_START = 0,

    SIDE_COND_CHECK_STATE_FUTURE_SIGHT = SIDE_COND_CHECK_START,
    SIDE_COND_CHECK_STATE_PERISH_SONG,
    SIDE_COND_CHECK_STATE_TRICK_ROOM,

    SIDE_COND_CHECK_END
};
enum ObedienceCheckResult {
    OBEY_CHECK_SUCCESS = 0,
    OBEY_CHECK_DO_NOTHING,
    OBEY_CHECK_DIFFERENT_MOVE,
    OBEY_CHECK_HIT_SELF
};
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
enum ImmunityAbilityState {
    IMMUNITY_ABILITY_STATE_START = 0,

    IMMUNITY_ABILITY_STATE_CHECK = IMMUNITY_ABILITY_STATE_START,

    IMMUNITY_ABILITY_STATE_END
};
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
enum AfterMoveMessageState {
    AFTER_MOVE_MESSAGE_START = 0,

    ONE_HIT_CRITICAL = 0,
    ONE_HIT_STATUS,
    ONE_HIT_TRIGGER_SECONDARY,
    ONE_HIT_RAGE,
    ONE_HIT_TRIGGER_ABILITY,
    ONE_HIT_EXTRA_FLINCH,

    MULTI_HIT_CRITICAL = 0,
    MULTI_HIT_TRIGGER_SECONDARY,
    MULTI_HIT_RAGE,
    MULTI_HIT_TRIGGER_ABILITY,
    MULTI_HIT_STATUS,
    MULTI_HIT_EXTRA_FLINCH,
};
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
enum AfterMoveHitState {
    AFTER_MOVE_HIT_START = 0,

    AFTER_MOVE_HIT_STATE_RAGE = AFTER_MOVE_HIT_START,
    AFTER_MOVE_HIT_STATE_SHELL_BELL,
    AFTER_MOVE_HIT_STATE_LIFE_ORB,

    AFTER_MOVE_HIT_STATE_END
};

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
void BattleControllerPlayer_HandleResult(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_ScreenWipe(BattleSystem *battleSys, BattleContext *battleCtx);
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
void BattleControllerPlayer_InitAI(BattleSystem *battleSys, BattleContext *battleCtx);
void BattleControllerPlayer_UpdateFlagsWhenHit(BattleSystem *battleSys, BattleContext *battleCtx);

BOOL BattleControllerPlayer_HasNoTarget(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_UpdateMoveBuffers(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_HandleResult(BattleSystem *battleSys, BattleContext *battleCtx);

static inline int CalcMoveType(BattleContext *battleCtx, int attacker, int move)
{
    if (Battler_Ability(battleCtx, attacker) == ABILITY_NORMALIZE) {
        return TYPE_NORMAL;
    } else if (battleCtx->moveType) {
        return battleCtx->moveType;
    }

    return MOVE_DATA(move).type;
}

int ov11_0224BF10(BattleContext *battleCtx, int damage); // D/P BattleSystem_CalcDamageVariance: no battleSys (LCRNG_Next)

static inline void PrepareSubroutineSequence(BattleContext *battleCtx, int script)
{
    LOAD_SUBSEQ(script);
    battleCtx->commandNext = battleCtx->command;
    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
}

static inline BOOL SingleControllerForSide(BattleContext *battleCtx, int battler, int side)
{
    return battler == side + 2 && battleCtx->curCommandState[side] != COMMAND_SELECTION_END;
}

void BattleControllerPlayer_CommandSelectionInput(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);
    int battleType = BattleSystem_GetBattleType(battleSys);
    int battlersDone = 0;
    int i;
    BattleMessage msg;

    for (i = 0; i < maxBattlers; i++) {
        switch (battleCtx->curCommandState[i]) {
        case COMMAND_SELECTION_INIT:
            // No need to reinitialize if the same controller acts for both battlers on a side.
            if ((battleType & BATTLE_TYPE_DOUBLES)
                && (battleType & BATTLE_TYPE_2vs2) == FALSE
                && (SingleControllerForSide(battleCtx, i, BATTLE_SIDE_PLAYER)
                    || SingleControllerForSide(battleCtx, i, BATTLE_SIDE_ENEMY))) {
                break;
            }

            if (battleCtx->battlersSwitchingMask & FlagIndex(i)) {
                battleCtx->curCommandState[i] = COMMAND_SELECTION_WAIT;
                battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_MOVE_END;
                break;
            } else if (Battler_CanPickCommand(battleCtx, i) == FALSE) {
                battleCtx->turnFlags[i].ppDecremented = TRUE;
                battleCtx->curCommandState[i] = COMMAND_SELECTION_WAIT;
                battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_FIGHT;
                break;
            }

            BattleController_EmitSetCommandSelection(battleSys, battleCtx, i, battleCtx->selectedPartySlot[i]);
            battleCtx->curCommandState[i] = COMMAND_SELECTION_SELECT;

            // fall-through
        case COMMAND_SELECTION_SELECT:
            if (BattleContext_IOBufferVal(battleCtx, i)) {
                battleCtx->battlerActions[i][BATTLE_ACTION_SELECTED_COMMAND] = battleCtx->ioBuffer[i][0];

                if (battleType & BATTLE_TYPE_PAL_PARK) {
                    switch (BattleContext_IOBufferVal(battleCtx, i)) {
                    case PLAYER_INPUT_PAL_PARK_BALL:
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_CLEAR_TOUCH_SCREEN;
                        battleCtx->nextCommandState[i] = COMMAND_SELECTION_WAIT;
                        battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_SAFARI_BALL;
                        break;

                    case PLAYER_INPUT_PAL_PARK_RUN:
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_CLEAR_TOUCH_SCREEN;
                        battleCtx->nextCommandState[i] = COMMAND_SELECTION_WAIT;
                        battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_RUN;
                        break;
                    }

                    break;
                } else if (battleType & BATTLE_TYPE_SAFARI) {
                    switch (BattleContext_IOBufferVal(battleCtx, i)) {
                    case PLAYER_INPUT_SAFARI_BALL:
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_CLEAR_TOUCH_SCREEN;
                        battleCtx->nextCommandState[i] = COMMAND_SELECTION_WAIT;
                        battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_SAFARI_BALL;
                        break;

                    case PLAYER_INPUT_SAFARI_BAIT:
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_CLEAR_TOUCH_SCREEN;
                        battleCtx->nextCommandState[i] = COMMAND_SELECTION_WAIT;
                        battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_SAFARI_BAIT;
                        break;

                    case PLAYER_INPUT_SAFARI_ROCK:
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_CLEAR_TOUCH_SCREEN;
                        battleCtx->nextCommandState[i] = COMMAND_SELECTION_WAIT;
                        battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_SAFARI_ROCK;
                        break;

                    case PLAYER_INPUT_SAFARI_RUN:
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_CLEAR_TOUCH_SCREEN;
                        battleCtx->nextCommandState[i] = COMMAND_SELECTION_WAIT;
                        battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_RUN;
                        break;

                    case PLAYER_INPUT_SAFARI_WAIT:
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_CLEAR_TOUCH_SCREEN;
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_WAIT;
                        battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_SAFARI_WAIT;
                        break;
                    }

                    break;
                }


                switch (BattleContext_IOBufferVal(battleCtx, i)) {
                case PLAYER_INPUT_FIGHT:
                    if (BattleSystem_CheckInvalidMoves(battleSys, battleCtx, i, 0, CHECK_INVALID_ALL) == STRUGGLING_ALL) {
                        // Don't let the player select a move if they are out of PP on all moves

                        battleCtx->curCommandState[i] = COMMAND_SELECTION_CLEAR_TOUCH_SCREEN;
                        battleCtx->nextCommandState[i] = COMMAND_SELECTION_STRUGGLE_MESSAGE;
                    } else if (battleCtx->battleMons[i].moveEffectsData.encoredMove) {
                        // Don't let the player select a move if they are under the effect of Encore
                        battleCtx->moveSlot[i] = battleCtx->battleMons[i].moveEffectsData.encoredMoveSlot;
                        battleCtx->moveSelected[i] = battleCtx->battleMons[i].moveEffectsData.encoredMove;
                        battleCtx->battlerActions[i][BATTLE_ACTION_TEMP_VALUE] = 0;

                        battleCtx->curCommandState[i] = COMMAND_SELECTION_CLEAR_TOUCH_SCREEN;
                        battleCtx->nextCommandState[i] = COMMAND_SELECTION_WAIT;
                    } else {
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_MOVE_SELECT_INIT;
                    }

                    battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_FIGHT;
                    break;

                case PLAYER_INPUT_ITEM:
                    if (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_FRONTIER_LINK) {
                        msg.id = 593;
                        msg.tags = TAG_NONE;
                        BattleController_EmitSetAlertMessage(battleSys, i, msg);

                        battleCtx->curCommandState[i] = COMMAND_SELECTION_ALERT_MESSAGE_WAIT;
                        battleCtx->nextCommandState[i] = COMMAND_SELECTION_INIT;
                    } else {
                        battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_ITEM;
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_ITEM_SELECT_INIT;
                    }
                    break;

                case PLAYER_INPUT_PARTY:
                    battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_PARTY;
                    battleCtx->curCommandState[i] = COMMAND_SELECTION_PARTY_SELECT_INIT;
                    break;

                case PLAYER_INPUT_RUN:
                    battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_RUN;
                    battleCtx->curCommandState[i] = COMMAND_SELECTION_RUN_SELECT_INIT;
                    break;

                case PLAYER_INPUT_CANCEL:
                    if (battleType & BATTLE_TYPE_LINK) {
                        BattleController_EmitStopGaugeAnimation(battleSys, i);
                        battleCtx->curCommandState[i] = BATTLE_CONTROL_GET_BATTLE_MON;
                        battleCtx->curCommandState[BattleSystem_GetPartner(battleSys, i)] = BATTLE_CONTROL_GET_BATTLE_MON;
                    } else if ((battleType & BATTLE_TYPE_DOUBLES) && i == BATTLER_PLAYER_2) {
                        BattleController_EmitStopGaugeAnimation(battleSys, i);
                        battleCtx->curCommandState[BATTLER_PLAYER_1] = BATTLE_CONTROL_GET_BATTLE_MON;
                        battleCtx->curCommandState[BATTLER_PLAYER_2] = BATTLE_CONTROL_GET_BATTLE_MON;
                    }

                    break;
                }
            }
            break;

        case COMMAND_SELECTION_MOVE_SELECT_INIT:
            BattleController_EmitShowMoveSelectMenu(battleSys, battleCtx, i);
            battleCtx->curCommandState[i] = COMMAND_SELECTION_MOVE_SELECT;
            // fall-through

        case COMMAND_SELECTION_MOVE_SELECT:
            if (BattleContext_IOBufferVal(battleCtx, i) == PLAYER_INPUT_CANCEL) {
                battleCtx->curCommandState[i] = COMMAND_SELECTION_INIT;
            } else if (BattleContext_IOBufferVal(battleCtx, i)) {
                if ((battleCtx->ioBuffer[i][0] - 1) == 4) {
                    battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] = BATTLE_CONTROL_RUN;
                    battleCtx->curCommandState[i] = COMMAND_SELECTION_RUN_SELECT_INIT;
                    break;
                } else if (BattleSystem_CanUseMove(battleSys, battleCtx, i, battleCtx->ioBuffer[i][0] - 1, &msg) == FALSE) {
                    BattleController_EmitSetAlertMessage(battleSys, i, msg);
                    battleCtx->curCommandState[i] = COMMAND_SELECTION_ALERT_MESSAGE_WAIT;
                    battleCtx->nextCommandState[i] = COMMAND_SELECTION_MOVE_SELECT_INIT;
                } else {
                    battleCtx->battlerActions[i][2] = battleCtx->ioBuffer[i][0];
                    battleCtx->moveSlot[i] = battleCtx->ioBuffer[i][0] - 1;
                    battleCtx->moveSelected[i] = battleCtx->battleMons[i].moves[battleCtx->moveSlot[i]];
                    battleCtx->curCommandState[i] = COMMAND_SELECTION_TARGET_SELECT_INIT;
                }
            }
            break;

        case COMMAND_SELECTION_TARGET_SELECT_INIT:
            int target;
            if (BattleControllerPlayer_MustSelectTarget(battleSys, battleCtx, i, battleType, &target, battleCtx->moveSlot[i], &battleCtx->battlerActions[i][1])) {
                BattleCommand_EmitShowTargetSelectMenu(battleSys, battleCtx, target, i);
                battleCtx->curCommandState[i] = COMMAND_SELECTION_TARGET_SELECT;
            } else {
                battleCtx->curCommandState[i] = COMMAND_SELECTION_WAIT;
            }
            break;

        case COMMAND_SELECTION_TARGET_SELECT:
            if (BattleContext_IOBufferVal(battleCtx, i) == PLAYER_INPUT_CANCEL) {
                battleCtx->curCommandState[i] = COMMAND_SELECTION_MOVE_SELECT_INIT;
            } else if (BattleContext_IOBufferVal(battleCtx, i)) {
                battleCtx->battlerActions[i][1] = battleCtx->ioBuffer[i][0] - 1;
                battleCtx->curCommandState[i] = COMMAND_SELECTION_WAIT;

            }
            break;

        case COMMAND_SELECTION_ITEM_SELECT_INIT:
            BattleController_EmitShowBagMenu(battleSys, battleCtx, i);
            battleCtx->curCommandState[i] = COMMAND_SELECTION_ITEM_SELECT;
            // fall-through

        case COMMAND_SELECTION_ITEM_SELECT:
            if (BattleContext_IOBufferVal(battleCtx, i) == PLAYER_INPUT_CANCEL) {
                battleCtx->curCommandState[i] = COMMAND_SELECTION_INIT;
            } else if (BattleContext_IOBufferVal(battleCtx, i)) {
                u32 *data = &battleCtx->ioBuffer[i][0];
                battleCtx->battlerActions[i][BATTLE_ACTION_TEMP_VALUE] = *data;
                battleCtx->curCommandState[i] = COMMAND_SELECTION_WAIT;
            }
            break;

        case COMMAND_SELECTION_PARTY_SELECT_INIT:
            BOOL canSwitch;
            int doublesSelection = 6;
            canSwitch = Battler_IsTrapped(battleSys, battleCtx, i);

            // Check the partner's selection in a double battle
            if ((BattleSystem_GetBattlerType(battleSys, i) == BATTLER_TYPE_PLAYER_SIDE_SLOT_2 || BattleSystem_GetBattlerType(battleSys, i) == BATTLER_TYPE_ENEMY_SIDE_SLOT_2)
                && (battleType == BATTLE_TYPE_TRAINER_DOUBLES
                    || battleType == BATTLE_TYPE_LINK_DOUBLES
                    || battleType == BATTLE_TYPE_FRONTIER_DOUBLES
                    || (battleType == BATTLE_TYPE_TAG_DOUBLES && BattleSystem_GetBattlerType(battleSys, i) == BATTLER_TYPE_PLAYER_SIDE_SLOT_2))) {
                int partner = BattleSystem_GetPartner(battleSys, i);

                if (battleCtx->battlerActions[partner][BATTLE_ACTION_PICK_COMMAND] == BATTLE_CONTROL_PARTY) {
                    doublesSelection = battleCtx->battlerActions[partner][2];
                }
            }

            BattleController_EmitShowPartyMenu(battleSys, battleCtx, i, 0, canSwitch, doublesSelection);
            battleCtx->curCommandState[i] = COMMAND_SELECTION_PARTY_SELECT;
            // fall-through

        case COMMAND_SELECTION_PARTY_SELECT:
            if (BattleContext_IOBufferVal(battleCtx, i) == PLAYER_INPUT_CANCEL) {
                battleCtx->curCommandState[i] = COMMAND_SELECTION_INIT;
            } else if (BattleContext_IOBufferVal(battleCtx, i)) {
                battleCtx->battlerActions[i][BATTLE_ACTION_TEMP_VALUE] = battleCtx->ioBuffer[i][0] - 1;
                battleCtx->switchedPartySlot[i] = battleCtx->ioBuffer[i][0] - 1;
                battleCtx->curCommandState[i] = COMMAND_SELECTION_WAIT;
            }
            break;

        case COMMAND_SELECTION_RUN_SELECT_INIT:
            if (battleType & BATTLE_TYPE_FRONTIER) {

                BattleController_EmitShowYesNoMenu(battleSys, battleCtx, i, 955, 0, 0, 0);
                battleCtx->curCommandState[i] = COMMAND_SELECTION_RUN_SELECT;
            } else if ((battleType & BATTLE_TYPE_TRAINER) && (battleType & BATTLE_TYPE_LINK) == FALSE) {
                msg.tags = 0;
                msg.id = 793;
                BattleController_EmitSetAlertMessage(battleSys, i, msg);

                battleCtx->curCommandState[i] = COMMAND_SELECTION_ALERT_MESSAGE_WAIT;
                battleCtx->nextCommandState[i] = COMMAND_SELECTION_INIT;
            } else if (Battler_IsTrappedMsg(battleSys, battleCtx, i, &msg)) {
                BattleController_EmitSetAlertMessage(battleSys, i, msg);
                battleCtx->curCommandState[i] = COMMAND_SELECTION_ALERT_MESSAGE_WAIT;
                battleCtx->nextCommandState[i] = COMMAND_SELECTION_INIT;
            } else {
                battleCtx->curCommandState[i] = COMMAND_SELECTION_RUN_SELECT;
            }
            break;

        case COMMAND_SELECTION_RUN_SELECT:
            if (battleType & BATTLE_TYPE_FRONTIER) {
                if (BattleContext_IOBufferVal(battleCtx, i)) {
                    if (BattleContext_IOBufferVal(battleCtx, i) == PLAYER_INPUT_CANCEL) {
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_INIT;
                    } else {
                        battleCtx->curCommandState[i] = COMMAND_SELECTION_WAIT;
                    }
                }
            } else {
                battleCtx->curCommandState[i] = COMMAND_SELECTION_WAIT;
            }

            if ((battleType & BATTLE_TYPE_DOUBLES)
                && (battleType & BATTLE_TYPE_2vs2) == FALSE
                && (battleCtx->curCommandState[i] == COMMAND_SELECTION_WAIT)) {
                battleCtx->curCommandState[BattleSystem_GetPartner(battleSys, i)] = COMMAND_SELECTION_WAIT;
            }
            break;

        case COMMAND_SELECTION_WAIT:
            BattleController_EmitStopGaugeAnimation(battleSys, i);

            if (battleType == BATTLE_TYPE_LINK_DOUBLES) {
                if (battleCtx->curCommandState[BattleSystem_GetPartner(battleSys, i)] == COMMAND_SELECTION_END) {
                    BattleController_EmitPrintLinkWaitMessage(battleSys, i);
                }
            } else {
                BattleController_EmitPrintLinkWaitMessage(battleSys, i);
            }

            battleCtx->curCommandState[i] = COMMAND_SELECTION_END;
            // fall-through

        case COMMAND_SELECTION_END:
            battlersDone++;
            break;

        case COMMAND_SELECTION_ALERT_MESSAGE_WAIT:
            if (BattleContext_IOBufferVal(battleCtx, i)) {
                BattleIO_ClearBuffer(battleCtx, i);
                battleCtx->curCommandState[i] = battleCtx->nextCommandState[i];
            }
            break;

        case COMMAND_SELECTION_STRUGGLE_MESSAGE:
            msg.tags = TAG_NICKNAME;
            msg.id = 608;
            msg.params[0] = BattleSystem_NicknameTag(battleCtx, i);
            BattleController_EmitSetAlertMessage(battleSys, i, msg);
            battleCtx->turnFlags[i].struggling = TRUE;

            battleCtx->curCommandState[i] = COMMAND_SELECTION_ALERT_MESSAGE_WAIT;
            battleCtx->nextCommandState[i] = COMMAND_SELECTION_WAIT;
            break;

        case COMMAND_SELECTION_CLEAR_TOUCH_SCREEN:
            BattleController_EmitClearTouchScreen(battleSys, i);
            battleCtx->curCommandState[i] = battleCtx->nextCommandState[i];
            break;
        }
    }

    if (battlersDone == maxBattlers) {

        battleCtx->command = BATTLE_CONTROL_CALC_TURN_ORDER;
        for (i = 0; i < maxBattlers; i++) {
            if (battleCtx->battlerActions[i][BATTLE_ACTION_PICK_COMMAND] == BATTLE_CONTROL_PARTY) {
                BattleSystem_SwitchSlots(battleSys, battleCtx, i, battleCtx->switchedPartySlot[i]);
            }
        }
    }
}

