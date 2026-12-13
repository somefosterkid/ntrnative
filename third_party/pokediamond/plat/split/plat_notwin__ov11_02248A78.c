/* ov11_02248A78: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum BattleSystem_SynchronizeStatus, D/P variant)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_controller_player.h"
#include "battle/common.h"
#include "constants/battle.h"
#include "constants/battle/condition.h"
#include "constants/battle/system_control.h"
#include "constants/battle/turn_flags.h"
#include "constants/narc.h"
#include "generated/abilities.h"
#include "generated/battle_side_effect_types.h"
#include "generated/item_hold_effects.h"
#include "nitro/fs/file.h"
#include "struct_defs/battle_system.h"

#include "res/battle/scripts/sub_seq.naix"
int ov11_02246D1C(BattleContext *battleCtx, int battler);
int Battler_HeldItemEffect(BattleContext *battleCtx, int battler);

void ov11_022431DC(BattleContext *battleCtx, int narc, int script);
BOOL BattleSystem_TriggerFormChange_DP(BattleSystem *battleSys, BattleContext *battleCtx);
BOOL ov11_02248A78(BattleSystem *battleSys, BattleContext *battleCtx, int controllerCommand)
{
    BOOL result = FALSE;
    int nextSeq = 0;

    if (ov11_02246D1C(battleCtx, battleCtx->defender) == ABILITY_SYNCHRONIZE
        && battleCtx->defender != BATTLER_NONE
        && battleCtx->defender == battleCtx->sideEffectMon
        && (battleCtx->battleStatusMask & SYSCTL_TRY_SYNCHRONIZE_STATUS)) {
        battleCtx->msgBattlerTemp = battleCtx->defender;
        battleCtx->sideEffectMon = battleCtx->attacker;
        result = TRUE;
    } else if (ov11_02246D1C(battleCtx, battleCtx->attacker) == ABILITY_SYNCHRONIZE
        && battleCtx->attacker == battleCtx->sideEffectMon
        && (battleCtx->battleStatusMask & SYSCTL_TRY_SYNCHRONIZE_STATUS)) {
        battleCtx->msgBattlerTemp = battleCtx->attacker;
        battleCtx->sideEffectMon = battleCtx->defender;
        result = TRUE;
    }

    if (result == TRUE) {
        if (battleCtx->battleMons[battleCtx->msgBattlerTemp].status & MON_CONDITION_ANY_POISON) {
            nextSeq = subscript_poison;
        } else if (battleCtx->battleMons[battleCtx->msgBattlerTemp].status & MON_CONDITION_BURN) {
            nextSeq = subscript_burn;
        } else if (battleCtx->battleMons[battleCtx->msgBattlerTemp].status & MON_CONDITION_PARALYSIS) {
            nextSeq = subscript_paralyze;
        }

        if (nextSeq) {
            battleCtx->sideEffectType = SIDE_EFFECT_TYPE_ABILITY;

            ov11_022431DC(battleCtx, NARC_INDEX_BATTLE__SKILL__SUB_SEQ, nextSeq);
            battleCtx->commandNext = controllerCommand;
            battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

            return result;
        }
    }

    result = BattleSystem_TriggerFormChange_DP(battleSys, battleCtx);
    if (result == TRUE) {
        nextSeq = subscript_form_change;
        ov11_022431DC(battleCtx, NARC_INDEX_BATTLE__SKILL__SUB_SEQ, nextSeq);
        battleCtx->commandNext = controllerCommand;
        battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

        return result;
    }

    if (Battler_HeldItemEffect(battleCtx, battleCtx->defender) == HOLD_EFFECT_RECIPROCATE_INFAT
        && battleCtx->defender != BATTLER_NONE
        && battleCtx->defender == battleCtx->sideEffectMon
        && (DEFENDER_SELF_TURN_FLAGS.statusFlags & SELF_TURN_FLAG_INFATUATED)) {
        battleCtx->msgBattlerTemp = battleCtx->defender;
        battleCtx->sideEffectMon = battleCtx->attacker;
        result = TRUE;
    } else if (Battler_HeldItemEffect(battleCtx, battleCtx->attacker) == HOLD_EFFECT_RECIPROCATE_INFAT
        && battleCtx->attacker == battleCtx->sideEffectMon
        && (ATTACKER_SELF_TURN_FLAGS.statusFlags & SELF_TURN_FLAG_INFATUATED)) {
        battleCtx->msgBattlerTemp = battleCtx->attacker;
        battleCtx->sideEffectMon = battleCtx->defender;
        result = TRUE;
    }

    if (result == TRUE) {
        nextSeq = subscript_infatuate;
        battleCtx->sideEffectType = SIDE_EFFECT_TYPE_HELD_ITEM;

        ov11_022431DC(battleCtx, NARC_INDEX_BATTLE__SKILL__SUB_SEQ, nextSeq);
        battleCtx->commandNext = controllerCommand;
        battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;

        return result;
    }

    return FALSE;
}
