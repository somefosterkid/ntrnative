/* BattleSystem_TriggerTurnEndAbility: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_controller_player.h"
#include "battle/btlcmd.h"
#include "constants/battle/battle_script.h"
#include "constants/battle/condition.h"
#include "constants/narc.h"
#include "generated/abilities.h"
#include "generated/battle_move_subscript_ptrs.h"
#include "generated/battle_side_effect_types.h"
#include "generated/battle_stats.h"
#include "math_util.h"
#include "nitro/fs/file.h"

int ov11_02246D1C(BattleContext *battleCtx, int battler);
void ov11_022431DC(BattleContext *battleCtx, int narc, int script);

#include "res/battle/scripts/sub_seq.naix"

BOOL BattleSystem_TriggerTurnEndAbility(BattleContext *battleCtx, int battler)
{
    BOOL result = FALSE;
    int subscript;

    switch (ov11_02246D1C(battleCtx, battler)) {
    case ABILITY_SPEED_BOOST:
        if (battleCtx->battleMons[battler].curHP
            && battleCtx->battleMons[battler].statBoosts[BATTLE_STAT_SPEED] < MAX_STAT_STAGE
            && battleCtx->battleMons[battler].moveEffectsData.fakeOutTurnNumber != battleCtx->totalTurns + 1) {
            battleCtx->sideEffectParam = MOVE_SUBSCRIPT_PTR_SPEED_UP_1_STAGE;
            battleCtx->sideEffectType = SIDE_EFFECT_TYPE_ABILITY;
            battleCtx->sideEffectMon = battler;
            subscript = subscript_update_stat_stage;
            result = TRUE;
        }
        break;

    case ABILITY_SHED_SKIN:
        if ((battleCtx->battleMons[battler].status & MON_CONDITION_ANY)
            && battleCtx->battleMons[battler].curHP
            && LCRNG_Next() % 10 < 3) {
            if (battleCtx->battleMons[battler].status & MON_CONDITION_SLEEP) {
                battleCtx->msgTemp = MSGCOND_SLEEP;
            } else if (battleCtx->battleMons[battler].status & MON_CONDITION_ANY_POISON) {
                battleCtx->msgTemp = MSGCOND_POISON;
            } else if (battleCtx->battleMons[battler].status & MON_CONDITION_BURN) {
                battleCtx->msgTemp = MSGCOND_BURN;
            } else if (battleCtx->battleMons[battler].status & MON_CONDITION_PARALYSIS) {
                battleCtx->msgTemp = MSGCOND_PARALYSIS;
            } else {
                battleCtx->msgTemp = MSGCOND_FREEZE;
            }

            battleCtx->msgBattlerTemp = battler;
            subscript = subscript_ability_restore_status;
            result = TRUE;
        }
        break;
    }

    if (result == TRUE) {
        ov11_022431DC(battleCtx, NARC_INDEX_BATTLE__SKILL__SUB_SEQ, subscript);
        battleCtx->commandNext = battleCtx->command;
        battleCtx->command = BATTLE_CONTROL_EXEC_SCRIPT;
    }

    return result;
}
