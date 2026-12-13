#include "pch/global_pch.h"
#define BattleSystem_CalcMoveDamage ov11_0224B310
#define BattleSystem_LoadScript ov11_022431DC
#define Battler_Ability ov11_02246D1C
#define LCRNG_Next LCRandom
#define LowestBit LowestFlagNo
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

u16 LCRandom(void);

enum BattleControllerState {
    STATE_PROCESSING = 0,
    STATE_BREAK_OUT,
    STATE_DONE
};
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

void BattleControllerPlayer_InitCommandSelection(BattleSystem *battleSys, BattleContext *battleCtx);

int BattleControllerPlayer_CheckObedience(BattleSystem *battleSys, BattleContext *battleCtx, int *nextSeq);

BOOL BattleControllerPlayer_CheckStatusDisruption(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int moveEffect = battleCtx->aiContext.moveTable[battleCtx->moveCur].effect;
    int result = CHECK_STATUS_LOOP_BACK;

    do {
        switch (battleCtx->statusCheckState) {
        case CHECK_STATUS_START:
            ATTACKING_MON.statusVolatile &= ~VOLATILE_CONDITION_DESTINY_BOND;
            ATTACKING_MON.moveEffectsMask &= ~MOVE_EFFECT_GRUDGE;
            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_SLEEP:
            if (ATTACKING_MON.status & MON_CONDITION_SLEEP) {
                if ((battleCtx->fieldConditionsMask & FIELD_CONDITION_UPROAR)
                    && Battler_Ability(battleCtx, battleCtx->attacker) != ABILITY_SOUNDPROOF) {
                    battleCtx->msgBattlerTemp = battleCtx->attacker;

                    LOAD_SUBSEQ(subscript_wake_up);
                    battleCtx->commandNext = battleCtx->command;
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                    result = CHECK_STATUS_GO_TO_SCRIPT;
                } else if ((battleCtx->moveCur != MOVE_SLEEP_TALK && battleCtx->moveTemp == MOVE_SLEEP_TALK) == FALSE) {
                    int sleepDec;
                    if (Battler_Ability(battleCtx, battleCtx->attacker) == ABILITY_EARLY_BIRD) {
                        sleepDec = 2;
                    } else {
                        sleepDec = 1;
                    }

                    if ((ATTACKING_MON.status & MON_CONDITION_SLEEP) < sleepDec) {
                        ATTACKING_MON.status &= ~MON_CONDITION_SLEEP;
                    } else {
                        ATTACKING_MON.status -= sleepDec;
                    }

                    if (ATTACKING_MON.status & MON_CONDITION_SLEEP) {
                        if (battleCtx->moveCur != MOVE_SNORE && battleCtx->moveTemp != MOVE_SLEEP_TALK) {
                            LOAD_SUBSEQ(subscript_sleeping);

                            battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                            battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                            result = CHECK_STATUS_GO_TO_SCRIPT;
                        }
                    } else {
                        battleCtx->msgBattlerTemp = battleCtx->attacker;

                        LOAD_SUBSEQ(subscript_wake_up);
                        battleCtx->commandNext = battleCtx->command;
                        battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                        result = CHECK_STATUS_GO_TO_SCRIPT;
                    }
                }
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_FREEZE:
            if (ATTACKING_MON.status & MON_CONDITION_FREEZE) {
                if (LCRNG_Next() % 5 != 0) {
                    if (moveEffect != BATTLE_EFFECT_THAW_AND_BURN_HIT
                        && moveEffect != BATTLE_EFFECT_RECOIL_BURN_HIT) {
                        LOAD_SUBSEQ(subscript_frozen);
                        battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                        battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                        result = CHECK_STATUS_DISRUPT_MOVE;
                    }
                } else {
                    battleCtx->msgBattlerTemp = battleCtx->attacker;

                    LOAD_SUBSEQ(subscript_thaw_out);
                    battleCtx->commandNext = battleCtx->command;
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                    result = CHECK_STATUS_GO_TO_SCRIPT;
                }
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_TRUANT:
            if (Battler_CheckTruant(battleCtx, battleCtx->attacker) == TRUE) {
                LOAD_SUBSEQ(subscript_loafing_around);
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                result = CHECK_STATUS_DISRUPT_MOVE;
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_RECHARGING:
            if (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_RECHARGING) {
                ATTACKING_MON.statusVolatile &= ~VOLATILE_CONDITION_RECHARGING;

                LOAD_SUBSEQ(subscript_recharging);
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                result = CHECK_STATUS_DISRUPT_MOVE;
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_FLINCH:
            if (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_FLINCH) {
                ATTACKING_MON.statusVolatile &= ~VOLATILE_CONDITION_FLINCH;
                battleCtx->moveFailFlags[battleCtx->attacker].flinched = TRUE;

                LOAD_SUBSEQ(subscript_flinched);
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                result = CHECK_STATUS_DISRUPT_MOVE;
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_DISABLE:
            if (ATTACKING_MON.moveEffectsData.disabledMove == battleCtx->moveTemp) {
                battleCtx->moveFailFlags[battleCtx->attacker].disabled = TRUE;

                LOAD_SUBSEQ(subscript_move_is_disabled);
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                result = CHECK_STATUS_DISRUPT_MOVE;
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_TAUNT:
            if (ATTACKING_MON.moveEffectsData.tauntedTurns
                && battleCtx->aiContext.moveTable[battleCtx->moveCur].power == 0) {
                battleCtx->moveFailFlags[battleCtx->attacker].taunted = TRUE;

                LOAD_SUBSEQ(subscript_move_fail_taunted);
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                result = CHECK_STATUS_DISRUPT_MOVE;
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_IMPRISON:
            if (Move_Imprisoned(battleSys, battleCtx, battleCtx->attacker, battleCtx->moveCur)) {
                battleCtx->moveFailFlags[battleCtx->attacker].imprisoned = TRUE;

                LOAD_SUBSEQ(subscript_move_is_imprisoned);
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                result = CHECK_STATUS_DISRUPT_MOVE;
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_GRAVITY:
            if (Move_FailsInHighGravity(battleSys, battleCtx, battleCtx->attacker, battleCtx->moveCur)) {
                battleCtx->moveFailFlags[battleCtx->attacker].gravity = TRUE;

                LOAD_SUBSEQ(subscript_move_fail_gravity);
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                result = CHECK_STATUS_DISRUPT_MOVE;
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_HEAL_BLOCK:
            if (Move_HealBlocked(battleSys, battleCtx, battleCtx->attacker, battleCtx->moveCur)) {
                battleCtx->moveFailFlags[battleCtx->attacker].healBlocked = TRUE;

                LOAD_SUBSEQ(subscript_move_is_heal_blocked);
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                result = CHECK_STATUS_DISRUPT_MOVE;
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_CONFUSION:
            battleCtx->statusCheckState++;

            if (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_CONFUSION) {
                ATTACKING_MON.statusVolatile -= (1 << VOLATILE_CONDITION_CONFUSION_SHIFT);

                if (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_CONFUSION) {
                    if (LCRNG_Next() & 1) {
                        LOAD_SUBSEQ(subscript_confused);
                        battleCtx->commandNext = battleCtx->command;
                        battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                        result = CHECK_STATUS_GO_TO_SCRIPT;
                    } else {
                        battleCtx->moveFailFlags[battleCtx->attacker].confused = TRUE;
                        battleCtx->defender = battleCtx->attacker;
                        battleCtx->msgBattlerTemp = battleCtx->defender;

                        battleCtx->hpCalcTemp = CALC_SELF_HIT(MOVE_STRUGGLE, 40);
                        battleCtx->hpCalcTemp = ov11_0224BF10(battleCtx, battleCtx->hpCalcTemp);
                        battleCtx->hpCalcTemp *= -1;

                        LOAD_SUBSEQ(subscript_hurt_self_in_confusion);
                        battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                        battleCtx->commandNext = BATTLE_CONTROL_LOOP_FAINTED;

                        result = CHECK_STATUS_DISRUPT_MOVE;
                    }
                } else {
                    LOAD_SUBSEQ(subscript_snap_out_of_confusion);
                    battleCtx->commandNext = battleCtx->command;
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                    result = CHECK_STATUS_GO_TO_SCRIPT;
                }
            }
            break;

        case CHECK_STATUS_STATE_PARALYSIS:
            if ((ATTACKING_MON.status & MON_CONDITION_PARALYSIS)
                && Battler_Ability(battleCtx, battleCtx->attacker) != ABILITY_MAGIC_GUARD) {
                if (LCRNG_Next() % 4 == 0) {
                    battleCtx->moveFailFlags[battleCtx->attacker].paralyzed = TRUE;

                    LOAD_SUBSEQ(subscript_fully_paralyzed);
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                    battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                    result = CHECK_STATUS_DISRUPT_MOVE;
                }
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_ATTRACT:
            if (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_ATTRACT) {
                battleCtx->msgBattlerTemp = LowestBit(
                    (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_ATTRACT) >> VOLATILE_CONDITION_ATTRACT_SHIFT);

                if (LCRNG_Next() & 1) {
                    LOAD_SUBSEQ(subscript_infatuated);
                    battleCtx->commandNext = battleCtx->command;
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                    result = CHECK_STATUS_GO_TO_SCRIPT;
                } else {
                    battleCtx->moveFailFlags[battleCtx->attacker].infatuated = TRUE;

                    LOAD_SUBSEQ(subscript_immobilized_by_love);
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                    battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;

                    result = CHECK_STATUS_DISRUPT_MOVE;
                }
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_STATE_BIDE:
            battleCtx->statusCheckState++;

            if (ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_BIDE) {
                ATTACKING_MON.statusVolatile -= (1 << VOLATILE_CONDITION_BIDE_SHIFT);

                if ((ATTACKING_MON.statusVolatile & VOLATILE_CONDITION_BIDE) == FALSE
                    && battleCtx->storedDamage[battleCtx->attacker]) {
                    battleCtx->damage = battleCtx->storedDamage[battleCtx->attacker] * 2;

                    if (battleCtx->battleMons[battleCtx->lastHitByBattler[battleCtx->attacker]].curHP) {
                        battleCtx->defender = battleCtx->lastHitByBattler[battleCtx->attacker];
                    } else {
                        battleCtx->defender = BattleSystem_RandomOpponent(battleSys, battleCtx, battleCtx->attacker);

                        if (DEFENDING_MON.curHP == 0) {
                            LOAD_SUBSEQ(subscript_bide_no_target);
                            battleCtx->commandNext = BATTLE_CONTROL_UPDATE_MOVE_BUFFERS;
                            battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                            result = CHECK_STATUS_GO_TO_SCRIPT;
                            break;
                        }
                    }
                }

                LOAD_SUBSEQ(subscript_bide_end);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                result = CHECK_STATUS_GO_TO_SCRIPT;
            }
            break;

        case CHECK_STATUS_STATE_SELF_THAW:
            if ((ATTACKING_MON.status & MON_CONDITION_FREEZE)
                && (moveEffect == BATTLE_EFFECT_THAW_AND_BURN_HIT || moveEffect == BATTLE_EFFECT_RECOIL_BURN_HIT)) {
                LOAD_SUBSEQ(subscript_defrosted_by_move);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                result = CHECK_STATUS_GO_TO_SCRIPT;
            }

            battleCtx->statusCheckState++;
            break;

        case CHECK_STATUS_END:
            battleCtx->statusCheckState = CHECK_STATUS_START;
            result = CHECK_STATUS_DONE;
            break;
        }
    } while (result == CHECK_STATUS_LOOP_BACK);

    BattleMon_CopyToParty(battleSys, battleCtx, battleCtx->attacker);

    if (result == CHECK_STATUS_DISRUPT_MOVE) {
        battleCtx->battleStatusMask |= SYSCTL_CHECK_LOOP_ONLY_ONCE;
        battleCtx->moveStatusFlags |= MOVE_STATUS_NO_MORE_WORK;
    }

    return result != CHECK_STATUS_DONE;
}

int BattleControllerPlayer_CheckMoveHitAccuracy(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int move);

int BattleControllerPlayer_CheckMoveHitOverrides(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int move);

void BattleControllerPlayer_UpdateHP(BattleSystem *battleSys, BattleContext *battleCtx);

void BattleControllerPlayer_AfterMoveMessage(BattleSystem *battleSys, BattleContext *battleCtx);

