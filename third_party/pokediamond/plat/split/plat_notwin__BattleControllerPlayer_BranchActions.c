/* BattleControllerPlayer_BranchActions: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_controller_player.h"
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "generated/battle_actions.h"
#include "struct_defs/battle_system.h"

void BattleControllerPlayer_BranchActions(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    BattleSystem_SortMonSpeedOrder(battleSys, battleCtx);
    if (battleCtx->turnOrderCounter == maxBattlers) {
        battleCtx->turnOrderCounter = 0;
        battleCtx->command = BATTLE_CONTROL_CHECK_FIELD_CONDITIONS;
    } else {
        battleCtx->command = battleCtx->battlerActions[battleCtx->battlerActionOrder[battleCtx->turnOrderCounter]][BATTLE_ACTION_PICK_COMMAND];
    }
}
