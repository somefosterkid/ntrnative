/* BtlCmd_Metronome: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/battle_lib.h"
#include "constants/moves.h"
#include "math_util.h"
#include "struct_defs/battle_system.h"

void BattleScript_Iter(BattleContext *battleCtx, int i);

BOOL BtlCmd_Metronome(BattleSystem *battleSys, BattleContext *battleCtx)
{
    int i;
    u16 move;

    BattleScript_Iter(battleCtx, 1);

    do {
        do {
            move = (LCRNG_Next() % 467) + 1;

            for (i = 0; i < LEARNED_MOVES_MAX; i++) {
                if (move == battleCtx->battleMons[battleCtx->attacker].moves[i]) {
                    break;
                }
            }
        } while (i != LEARNED_MOVES_MAX);
    } while (Move_CanBeMimicked(move) == FALSE);

    battleCtx->msgMoveTemp = move;
    return FALSE;
}
