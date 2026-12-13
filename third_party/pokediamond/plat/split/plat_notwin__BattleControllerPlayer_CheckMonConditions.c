/* BattleControllerPlayer_CheckMonConditions: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/naming_screen_dp.h"
#include "battle/battle_context.h"
#include "battle/battle_controller.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "battle/common.h"
#include "constants/battle.h"
#include "constants/battle/condition.h"
#include "constants/battle/moves.h"
#include "constants/battle/system_control.h"
#include "flags.h"
#include "generated/abilities.h"
#include "generated/battle_side_effect_types.h"
#include "generated/moves.h"
#include "struct_defs/battle_system.h"

BOOL BattleSystem_TriggerTurnEndAbility_DP(BattleContext *battleCtx, int battler);
BOOL BattleControllerPlayer_AnyExpPayout(BattleContext *battleCtx, int nextCmd, int nextCmdNoExp);
BOOL BattleControllerPlayer_AnyFainted(BattleContext *battleCtx, int nextCmd, int nextCmdNoFainted, BOOL onlyFaint);
BOOL BattleControllerPlayer_CheckBattleOver(BattleSystem *battleSys, BattleContext *battleCtx);

#include "res/battle/scripts/sub_seq.naix"

enum BattleControllerState {
    STATE_PROCESSING = 0,
    STATE_BREAK_OUT,
    STATE_DONE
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

void BattleControllerPlayer_CheckMonConditions(BattleSystem *battleSys, BattleContext *battleCtx)
{
    u8 state = STATE_PROCESSING;
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    // Explicit `== TRUE` is needed to match on these.
    if (BattleControllerPlayer_AnyFainted(battleCtx, battleCtx->command, battleCtx->command, 1) == TRUE
        || BattleControllerPlayer_AnyExpPayout(battleCtx, battleCtx->command, battleCtx->command) == TRUE
        || BattleControllerPlayer_CheckBattleOver(battleSys, battleCtx) == TRUE) {
        return;
    }

    int i, battler;
    while (battleCtx->monConditionCheckTemp < maxBattlers) {
        battler = battleCtx->monSpeedOrder[battleCtx->monConditionCheckTemp];

        if (battleCtx->battlersSwitchingMask & FlagIndex(battler)) {
            battleCtx->monConditionCheckTemp++;
            continue;
        }

        switch (battleCtx->monConditionCheckState) {
        case MON_COND_CHECK_STATE_INGRAIN:
            if ((battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_INGRAIN)
                && battleCtx->battleMons[battler].curHP != battleCtx->battleMons[battler].maxHP
                && battleCtx->battleMons[battler].curHP) {
                if (battleCtx->battleMons[battler].moveEffectsData.healBlockTurns) {
                    battleCtx->msgBattlerTemp = battler;
                    LOAD_SUBSEQ(subscript_cannot_heal);
                } else {
                    battleCtx->msgBattlerTemp = battler;
                    LOAD_SUBSEQ(subscript_ingrain_heal);
                }

                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_AQUA_RING:
            if ((battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_AQUA_RING)
                && battleCtx->battleMons[battler].curHP != battleCtx->battleMons[battler].maxHP
                && battleCtx->battleMons[battler].curHP) {
                if (battleCtx->battleMons[battler].moveEffectsData.healBlockTurns) {
                    battleCtx->msgBattlerTemp = battler;
                    LOAD_SUBSEQ(subscript_cannot_heal);
                } else {
                    battleCtx->msgBattlerTemp = battler;
                    battleCtx->msgMoveTemp = MOVE_AQUA_RING;
                    battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP, 16);
                    LOAD_SUBSEQ(subscript_aqua_ring_heal);
                }

                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;
        case MON_COND_CHECK_STATE_ABILITY:
            if (BattleSystem_TriggerTurnEndAbility_DP(battleCtx, battler) == TRUE) {
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_USE_ITEM:
            if (BattleSystem_TriggerHeldItem(battleSys, battleCtx, battler) == TRUE) {
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_LEFTOVERS:
            if (BattleSystem_TriggerLeftovers(battleSys, battleCtx, battler) == TRUE) {
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_LEECH_SEED:
            if ((battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_LEECH_SEED)
                && battleCtx->battleMons[battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_LEECH_SEED_RECIPIENT].curHP
                && Battler_Ability(battleCtx, battler) != ABILITY_MAGIC_GUARD
                && battleCtx->battleMons[battler].curHP) {
                battleCtx->msgAttacker = battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_LEECH_SEED_RECIPIENT;
                battleCtx->msgDefender = battler;

                LOAD_SUBSEQ(subscript_leech_seed_effect);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_POISON:
            if ((battleCtx->battleMons[battler].status & MON_CONDITION_POISON) && battleCtx->battleMons[battler].curHP) {
                battleCtx->msgBattlerTemp = battler;
                battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP * -1, 8);

                LOAD_SUBSEQ(subscript_poison_damage);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_TOXIC:
            if ((battleCtx->battleMons[battler].status & MON_CONDITION_TOXIC) && battleCtx->battleMons[battler].curHP) {
                battleCtx->msgBattlerTemp = battler;
                battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP, 16);

                // If we're not already at the maximum Toxic stage, increment the counter
                if ((battleCtx->battleMons[battler].status & MON_CONDITION_TOXIC_COUNTER) != MON_CONDITION_TOXIC_COUNTER) {
                    battleCtx->battleMons[battler].status += MON_CONDITION_TOXIC_COUNT_INC;
                }

                battleCtx->hpCalcTemp *= ((battleCtx->battleMons[battler].status & MON_CONDITION_TOXIC_COUNTER) >> 8);
                battleCtx->hpCalcTemp *= -1;

                LOAD_SUBSEQ(subscript_poison_damage);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_BURN:
            if ((battleCtx->battleMons[battler].status & MON_CONDITION_BURN) && battleCtx->battleMons[battler].curHP) {
                battleCtx->msgBattlerTemp = battler;

                LOAD_SUBSEQ(subscript_burn_damage);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_NIGHTMARE:
            if ((battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_NIGHTMARE) && battleCtx->battleMons[battler].curHP) {
                if (battleCtx->battleMons[battler].status & MON_CONDITION_SLEEP) {
                    battleCtx->msgBattlerTemp = battler;

                    LOAD_SUBSEQ(subscript_nightmare_effect);
                    battleCtx->commandNext = battleCtx->command;
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                    state = STATE_BREAK_OUT;
                } else {
                    battleCtx->battleMons[battler].statusVolatile &= ~VOLATILE_CONDITION_NIGHTMARE;
                }
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_CURSE:
            if ((battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_CURSE) && battleCtx->battleMons[battler].curHP) {
                battleCtx->msgBattlerTemp = battler;

                LOAD_SUBSEQ(subscript_curse_damage);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_BIND:
            if ((battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_BIND) && battleCtx->battleMons[battler].curHP) {
                battleCtx->battleMons[battler].statusVolatile -= (1 << VOLATILE_CONDITION_BIND_SHIFT);

                if (battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_BIND) {
                    battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP * -1, 16);
                    LOAD_SUBSEQ(subscript_bind_effect);
                } else {
                    LOAD_SUBSEQ(subscript_bind_end);
                }

                battleCtx->msgMoveTemp = battleCtx->battleMons[battler].moveEffectsData.bindingMove;
                battleCtx->msgBattlerTemp = battler;
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_BAD_DREAMS:
            battleCtx->scriptTemp = BattleSystem_CountAbility(battleSys, battleCtx, COUNT_ALIVE_BATTLERS_THEIR_SIDE_FLAG, battler, ABILITY_BAD_DREAMS);

            if ((battleCtx->battleMons[battler].status & MON_CONDITION_SLEEP)
                && Battler_Ability(battleCtx, battler) != ABILITY_MAGIC_GUARD
                && battleCtx->battleMons[battler].curHP
                && battleCtx->scriptTemp) {
                battleCtx->hpCalcTemp = BattleSystem_Divide(battleCtx->battleMons[battler].maxHP * -1, 8);

                LOAD_SUBSEQ(subscript_bad_dreams);
                battleCtx->battleStatusMask |= SYSCTL_SKIP_SPRITE_BLINK;
                battleCtx->msgBattlerTemp = battler;
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_UPROAR:
            if (battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_UPROAR) {
                u8 j;
                for (j = 0; j < maxBattlers; j++) {
                    if ((battleCtx->battleMons[j].status & MON_CONDITION_SLEEP)
                        && Battler_Ability(battleCtx, j) != ABILITY_SOUNDPROOF) {
                        battleCtx->msgBattlerTemp = j;
                        LOAD_SUBSEQ(subscript_wake_up);
                        battleCtx->commandNext = battleCtx->command;
                        battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                        break;
                    }
                }

                if (j != maxBattlers) {
                    state = STATE_DONE;
                    break;
                }

                battleCtx->battleMons[battler].statusVolatile -= (1 << VOLATILE_CONDITION_UPROAR_SHIFT);

                if (BattleContext_MoveFailed(battleCtx, battler)) {
                    i = subscript_uproar_end;
                    battleCtx->battleMons[battler].statusVolatile &= ~VOLATILE_CONDITION_UPROAR;
                    battleCtx->fieldConditionsMask &= ((FlagIndex(battler) << FIELD_CONDITION_UPROAR_SHIFT) ^ 0xFFFFFFFF);
                } else if (battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_UPROAR) {
                    i = subscript_uproar_continues;
                } else {
                    i = subscript_uproar_end;
                    battleCtx->battleMons[battler].statusVolatile &= ~VOLATILE_CONDITION_UPROAR;
                    battleCtx->fieldConditionsMask &= ((FlagIndex(battler) << FIELD_CONDITION_UPROAR_SHIFT) ^ 0xFFFFFFFF);
                }

                battleCtx->msgBattlerTemp = battler;
                LOAD_SUBSEQ(i);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            if (state != STATE_DONE) {
                battleCtx->monConditionCheckState++;
            }
            break;

        case MON_COND_CHECK_STATE_THRASH:
            if (battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_THRASH) {
                battleCtx->battleMons[battler].statusVolatile -= (1 << VOLATILE_CONDITION_THRASH_SHIFT);

                if (BattleContext_MoveFailed(battleCtx, battler)) {
                    battleCtx->battleMons[battler].statusVolatile &= ~VOLATILE_CONDITION_THRASH;
                } else if ((battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_THRASH) == FALSE
                    && (battleCtx->battleMons[battler].statusVolatile & VOLATILE_CONDITION_CONFUSION) == FALSE) {
                    battleCtx->sideEffectMon = battler;

                    LOAD_SUBSEQ(subscript_thrash_end);
                    battleCtx->commandNext = battleCtx->command;
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                    state = STATE_BREAK_OUT;
                }
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_DISABLE:
            if (battleCtx->battleMons[battler].moveEffectsData.disabledMove) {
                for (i = 0; i < MAX_BATTLERS; i++) {
                    if (battleCtx->battleMons[battler].moveEffectsData.disabledMove == battleCtx->battleMons[battler].moves[i]) {
                        break;
                    }
                }

                if (i == MAX_BATTLERS) {
                    battleCtx->battleMons[battler].moveEffectsData.disabledTurns = 0;
                }

                if (battleCtx->battleMons[battler].moveEffectsData.disabledTurns) {
                    battleCtx->battleMons[battler].moveEffectsData.disabledTurns--;
                } else {
                    battleCtx->battleMons[battler].moveEffectsData.disabledMove = 0;
                    battleCtx->msgBattlerTemp = battler;

                    LOAD_SUBSEQ(subscript_disable_end);
                    battleCtx->commandNext = battleCtx->command;
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                    state = STATE_BREAK_OUT;
                }
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_ENCORE:
            if (battleCtx->battleMons[battler].moveEffectsData.encoredMove) {
                for (i = 0; i < MAX_BATTLERS; i++) {
                    if (battleCtx->battleMons[battler].moveEffectsData.encoredMove == battleCtx->battleMons[battler].moves[i]) {
                        break;
                    }
                }

                // this chain is kind of ugly, but it does not match unless it is structured this way
                if (i == MAX_BATTLERS || (i != MAX_BATTLERS && battleCtx->battleMons[battler].ppCur[i] == 0)) {
                    battleCtx->battleMons[battler].moveEffectsData.encoredTurns = 0;
                }

                if (battleCtx->battleMons[battler].moveEffectsData.encoredTurns) {
                    battleCtx->battleMons[battler].moveEffectsData.encoredTurns--;
                } else {
                    battleCtx->battleMons[battler].moveEffectsData.encoredMove = 0;
                    battleCtx->msgBattlerTemp = battler;

                    LOAD_SUBSEQ(subscript_encore_end);
                    battleCtx->commandNext = battleCtx->command;
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                    state = STATE_BREAK_OUT;
                }
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_LOCK_ON:
            if (battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_LOCK_ON) {
                battleCtx->battleMons[battler].moveEffectsMask -= (1 << MOVE_EFFECT_LOCK_ON_SHIFT);
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_CHARGE:
            if (battleCtx->battleMons[battler].moveEffectsData.chargedTurns
                && --battleCtx->battleMons[battler].moveEffectsData.chargedTurns == 0) {
                battleCtx->battleMons[battler].moveEffectsMask &= ~MOVE_EFFECT_CHARGE;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_TAUNT:
            if (battleCtx->battleMons[battler].moveEffectsData.tauntedTurns
                && --battleCtx->battleMons[battler].moveEffectsData.tauntedTurns == 0) {
                battleCtx->msgBattlerTemp = battler;

                LOAD_SUBSEQ(subscript_taunt_end);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_MAGNET_RISE:
            if (battleCtx->battleMons[battler].moveEffectsData.magnetRiseTurns
                && --battleCtx->battleMons[battler].moveEffectsData.magnetRiseTurns == 0) {
                battleCtx->msgBattlerTemp = battler;

                LOAD_SUBSEQ(subscript_magnet_rise_end);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_HEAL_BLOCK:
            if (battleCtx->battleMons[battler].moveEffectsData.healBlockTurns
                && --battleCtx->battleMons[battler].moveEffectsData.healBlockTurns == 0) {
                battleCtx->msgBattlerTemp = battler;

                LOAD_SUBSEQ(subscript_heal_block_end);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_EMBARGO:
            if (battleCtx->battleMons[battler].moveEffectsData.embargoTurns
                && --battleCtx->battleMons[battler].moveEffectsData.embargoTurns == 0) {
                battleCtx->msgBattlerTemp = battler;

                LOAD_SUBSEQ(subscript_embargo_end);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_YAWN:
            if (battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_YAWN) {
                battleCtx->battleMons[battler].moveEffectsMask -= (1 << MOVE_EFFECT_YAWN_SHIFT);

                if ((battleCtx->battleMons[battler].moveEffectsMask & MOVE_EFFECT_YAWN) == FALSE) {
                    battleCtx->sideEffectMon = battler;
                    battleCtx->sideEffectType = SIDE_EFFECT_TYPE_MOVE_EFFECT;

                    LOAD_SUBSEQ(subscript_fall_asleep);
                    battleCtx->commandNext = battleCtx->command;
                    battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                    state = STATE_BREAK_OUT;
                }
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_ITEM_CONDITION:
            int nextSeq;
            if (BattleSystem_TriggerHeldItemOnStatus(battleSys, battleCtx, battler, &nextSeq) == TRUE) {
                battleCtx->msgBattlerTemp = battler;

                LOAD_SUBSEQ(nextSeq);
                battleCtx->commandNext = battleCtx->command;
                battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_STATE_ITEM_DETRIMENTAL_EFFECT:
            if (BattleSystem_TriggerDetrimentalHeldItem(battleSys, battleCtx, battler) == TRUE) {
                state = STATE_BREAK_OUT;
            }

            battleCtx->monConditionCheckState++;
            break;

        case MON_COND_CHECK_END:
            battleCtx->monConditionCheckState = MON_COND_CHECK_START;
            battleCtx->monConditionCheckTemp++;
            break;
        }

        if (state) {
            BattleController_EmitClearMessageBox(battleSys);
            return;
        }
    }

    battleCtx->monConditionCheckState = MON_COND_CHECK_START;
    battleCtx->monConditionCheckTemp = 0;
    battleCtx->command = BATTLE_CONTROL_CHECK_SIDE_CONDITIONS;
}
