#include "pch/global_pch.h"
#define BattleSystem_LoadScript ov11_022431DC
#define ErrorHandling_AssertFail GF_AssertFail
#define FlagIndex MaskOfFlagNo
#define LCRNG_Next LCRandom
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
#define FWD_NEED_GF_AssertFail
#include "notwin/fwd_decls_dp.h"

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

BOOL BattleControllerPlayer_CheckStatusDisruption(BattleSystem *battleSys, BattleContext *battleCtx);

int BattleControllerPlayer_CheckMoveHitAccuracy(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int move);

int BattleControllerPlayer_CheckMoveHitOverrides(BattleSystem *battleSys, BattleContext *battleCtx, int attacker, int defender, int move);

void BattleControllerPlayer_UpdateHP(BattleSystem *battleSys, BattleContext *battleCtx)
{
    if (battleCtx->moveStatusFlags & MOVE_STATUS_ONE_HIT_KO) {
        battleCtx->damage = DEFENDING_MON.maxHP * -1;
    }

    if (battleCtx->damage) {
        int itemEffect = Battler_HeldItemEffect(battleCtx, battleCtx->defender);
        int itemPower = Battler_HeldItemPower(battleCtx, battleCtx->defender, 0);

        GF_ASSERT(battleCtx->damage < 0);

        if (BattleSystem_GetBattlerSide(battleSys, battleCtx->attacker) == BattleSystem_GetBattlerSide(battleSys, battleCtx->defender)) {
            BattleController_EmitIncrementRecord(battleSys, battleCtx->attacker, 0, 70); // D/P RECORD_ATTACKED_ALLY
        }

        battleCtx->lastHitByBattler[battleCtx->defender] = battleCtx->attacker;

        if ((DEFENDING_MON.statusVolatile & VOLATILE_CONDITION_SUBSTITUTE) && battleCtx->damage < 0) {
            if (DEFENDING_MON.moveEffectsData.substituteHP + battleCtx->damage <= 0) {
                ATTACKER_SELF_TURN_FLAGS.shellBellDamageDealt += DEFENDING_MON.moveEffectsData.substituteHP * -1;
                DEFENDING_MON.statusVolatile &= ~VOLATILE_CONDITION_SUBSTITUTE;
                battleCtx->hitDamage = DEFENDING_MON.moveEffectsData.substituteHP * -1;
                DEFENDING_MON.moveEffectsData.substituteHP = 0;
            } else {
                ATTACKER_SELF_TURN_FLAGS.shellBellDamageDealt += battleCtx->damage;
                DEFENDING_MON.moveEffectsData.substituteHP += battleCtx->damage;
                battleCtx->hitDamage = battleCtx->damage;
            }

            DEFENDER_SELF_TURN_FLAGS.statusFlags |= SELF_TURN_FLAG_SUBSTITUTE_HIT;
            battleCtx->msgBattlerTemp = battleCtx->defender;

            LOAD_SUBSEQ(subscript_hit_substitute);
            battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
            battleCtx->commandNext = BATTLE_CONTROL_AFTER_MOVE_MESSAGE;

            return;
        }

        if (CURRENT_MOVE_DATA.effect == BATTLE_EFFECT_LEAVE_WITH_1_HP
            && DEFENDING_MON.curHP + battleCtx->damage <= 0) {
            battleCtx->damage = (DEFENDING_MON.curHP - 1) * -1;
        }

        if (DEFENDER_TURN_FLAGS.enduring == 0) {
            if (itemEffect == HOLD_EFFECT_MAYBE_ENDURE && (LCRNG_Next() % 100) < itemPower) {
                DEFENDER_SELF_TURN_FLAGS.focusItemActivated = TRUE;
            }

            if (itemEffect == HOLD_EFFECT_ENDURE && DEFENDING_MON.curHP == DEFENDING_MON.maxHP) {
                DEFENDER_SELF_TURN_FLAGS.focusItemActivated = TRUE;
            }
        }

        if ((DEFENDER_TURN_FLAGS.enduring || DEFENDER_SELF_TURN_FLAGS.focusItemActivated)
            && DEFENDING_MON.curHP + battleCtx->damage <= 0) {
            battleCtx->damage = (DEFENDING_MON.curHP - 1) * -1;

            if (DEFENDER_TURN_FLAGS.enduring) {
                battleCtx->moveStatusFlags |= MOVE_STATUS_ENDURED;
            } else {
                battleCtx->moveStatusFlags |= MOVE_STATUS_ENDURED_ITEM;
            }
        }

        battleCtx->storedDamage[battleCtx->defender] += battleCtx->damage;

        if (battleCtx->battleMons[battleCtx->defender].timesDamaged < 0xFF) {
            battleCtx->battleMons[battleCtx->defender].timesDamaged++;
        }

        if (CURRENT_MOVE_DATA.class == CLASS_PHYSICAL) {
            DEFENDER_TURN_FLAGS.physicalDamageTakenFrom[battleCtx->attacker] = battleCtx->damage;
            DEFENDER_TURN_FLAGS.physicalDamageLastAttacker = battleCtx->attacker;
            DEFENDER_TURN_FLAGS.physicalDamageAttackerMask |= FlagIndex(battleCtx->attacker);
            DEFENDER_SELF_TURN_FLAGS.physicalDamageTaken = battleCtx->damage;
            DEFENDER_SELF_TURN_FLAGS.physicalDamageLastAttacker = battleCtx->attacker;
        } else if (CURRENT_MOVE_DATA.class == CLASS_SPECIAL) {
            DEFENDER_TURN_FLAGS.specialDamageTakenFrom[battleCtx->attacker] = battleCtx->damage;
            DEFENDER_TURN_FLAGS.specialDamageLastAttacker = battleCtx->attacker;
            DEFENDER_TURN_FLAGS.specialDamageAttackerMask |= FlagIndex(battleCtx->attacker);
            DEFENDER_SELF_TURN_FLAGS.specialDamageTaken = battleCtx->damage;
            DEFENDER_SELF_TURN_FLAGS.specialDamageLastAttacker = battleCtx->attacker;
        }

        if (DEFENDING_MON.curHP + battleCtx->damage <= 0) {
            ATTACKER_SELF_TURN_FLAGS.shellBellDamageDealt += DEFENDING_MON.curHP * -1;
        } else {
            ATTACKER_SELF_TURN_FLAGS.shellBellDamageDealt += battleCtx->damage;
        }

        DEFENDER_TURN_FLAGS.lastDamageTaken = battleCtx->damage;
        DEFENDER_TURN_FLAGS.lastAttacker = battleCtx->attacker;
        battleCtx->msgBattlerTemp = battleCtx->defender;
        battleCtx->hpCalcTemp = battleCtx->damage;

        LOAD_SUBSEQ(subscript_update_hp);
        battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
        battleCtx->commandNext = BATTLE_CONTROL_AFTER_MOVE_MESSAGE;
        battleCtx->battleStatusMask |= SYSCTL_MOVE_HIT;
    } else {
        battleCtx->command = BATTLE_CONTROL_AFTER_MOVE_MESSAGE;
    }
}

void BattleControllerPlayer_AfterMoveMessage(BattleSystem *battleSys, BattleContext *battleCtx)
{
    switch (battleCtx->afterMoveMessageType) {
    case AFTER_MOVE_MESSAGE_ONE_HIT:
        switch (battleCtx->afterMoveMessageState) {
        case ONE_HIT_CRITICAL:
            battleCtx->afterMoveMessageState++;
            if (BattleControllerPlayer_CriticalMessage(battleSys, battleCtx) == TRUE) {
                return;
            }

        case ONE_HIT_STATUS:
            battleCtx->afterMoveMessageState++;
            if (BattleControllerPlayer_FollowupMessage(battleSys, battleCtx) == TRUE) {
                return;
            }

        case ONE_HIT_TRIGGER_SECONDARY:
            int secondaryEffSeq;

            battleCtx->afterMoveMessageState++;
            if (BattleSystem_TriggerSecondaryEffect(battleSys, battleCtx, &secondaryEffSeq) == TRUE
                && (battleCtx->moveStatusFlags & MOVE_STATUS_DID_NOT_HIT) == FALSE) {
                LOAD_SUBSEQ(secondaryEffSeq);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                return;
            }

        case ONE_HIT_RAGE:
            battleCtx->afterMoveMessageState++;
            if (BattleControllerPlayer_RageBuilding(battleSys, battleCtx) == TRUE) {
                return;
            }

        case ONE_HIT_TRIGGER_ABILITY:
            int abilitySeq;

            battleCtx->afterMoveMessageState++;
            if (BattleSystem_TriggerAbilityOnHit(battleSys, battleCtx, &abilitySeq) == TRUE) {
                LOAD_SUBSEQ(abilitySeq);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                return;
            }

        case ONE_HIT_EXTRA_FLINCH:
            battleCtx->afterMoveMessageState++;
            if (BattleControllerPlayer_CheckExtraFlinch(battleSys, battleCtx) == TRUE) {
                return;
            }

        default:
            break;
        }
        break;

    case AFTER_MOVE_MESSAGE_MULTI_HIT:
        switch (battleCtx->afterMoveMessageState) {
        case MULTI_HIT_CRITICAL:
            battleCtx->afterMoveMessageState++;
            if (BattleControllerPlayer_CriticalMessage(battleSys, battleCtx) == TRUE) {
                return;
            }

        case MULTI_HIT_TRIGGER_SECONDARY:
            int secondaryEffSeq;

            battleCtx->afterMoveMessageState++;
            if (BattleSystem_TriggerSecondaryEffect(battleSys, battleCtx, &secondaryEffSeq) == TRUE
                && (battleCtx->moveStatusFlags & MOVE_STATUS_DID_NOT_HIT) == FALSE) {
                LOAD_SUBSEQ(secondaryEffSeq);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                return;
            }

        case MULTI_HIT_RAGE:
            battleCtx->afterMoveMessageState++;
            if (BattleControllerPlayer_RageBuilding(battleSys, battleCtx) == TRUE) {
                return;
            }

        case MULTI_HIT_TRIGGER_ABILITY:
            int abilitySeq;

            battleCtx->afterMoveMessageState++;
            if (BattleSystem_TriggerAbilityOnHit(battleSys, battleCtx, &abilitySeq) == TRUE) {
                LOAD_SUBSEQ(abilitySeq);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                return;
            }

        case MULTI_HIT_STATUS:
            battleCtx->afterMoveMessageState++;
            if (BattleControllerPlayer_FollowupMessage(battleSys, battleCtx) == TRUE) {
                return;
            }

        case MULTI_HIT_EXTRA_FLINCH:
            battleCtx->afterMoveMessageState++;
            if (BattleControllerPlayer_CheckExtraFlinch(battleSys, battleCtx) == TRUE) {
                return;
            }

        default:
            break;
        }
        break;
    }

    battleCtx->afterMoveMessageState = AFTER_MOVE_MESSAGE_START;
    battleCtx->command = BATTLE_CONTROL_AFTER_MOVE_EFFECT;
}

