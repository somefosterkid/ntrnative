/* BtlCmd_TryCopycat: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_lib.h"
#include "struct_defs/battle_system.h"

void BattleScript_Iter(BattleContext *battleCtx, int i);
int BattleScript_Read(BattleContext *battleCtx);

BOOL BtlCmd_TryCopycat(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int jump;

    BattleScript_Iter(battleCtx, 1);
    jump = BattleScript_Read(battleCtx);

    if (Move_IsInvoker(battleCtx->movePrev) == FALSE
        && battleCtx->movePrev != 0
        && Move_CanBeMimicked(battleCtx->movePrev) == TRUE) {
        battleCtx->msgMoveTemp = battleCtx->movePrev;
    } else {
        BattleScript_Iter(battleCtx, jump);
    }

    return FALSE;
}
