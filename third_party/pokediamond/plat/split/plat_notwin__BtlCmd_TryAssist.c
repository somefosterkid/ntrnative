/* BtlCmd_TryAssist: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "generated/pokemon_data_params.h"
#include "math_util.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"
#include "dp_mon_data.h"

BOOL Move_IsInvoker(u16 move);
s32 ov11_0223A404(void *);
s32 ov11_0223A424(void *, s32);

s32 BtlCmd_TryAssist(BattleSystem *battleSys, BattleContext *battleCtx) {
    s32 jumpOnFail;
    u16 moves[24], move;
    s32 i, j;
    s32 partyCount;
    s32 numMoves;
    Pokemon *mon;

    ov11_0223A424(battleCtx, 1);
    jumpOnFail = ov11_0223A404(battleCtx);
    numMoves = 0;
    partyCount = BattleSystem_GetPartyCount(battleSys, battleCtx->attacker);

    for (i = 0; i < partyCount; i++) {
        if (i == battleCtx->selectedPartySlot[battleCtx->attacker]) {
            continue;
        }
        mon = BattleSystem_GetPartyPokemon(battleSys, battleCtx->attacker, i);
        if (Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != 0 && Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL) != 0x1EE) {
            for (j = 0; j < 4; j++) {
                move = Pokemon_GetValue(mon, MON_DATA_MOVE1 + j, NULL);
                if (Move_IsInvoker(move) == 0 && Move_CanBeMimicked(move) == 1) {
                    moves[numMoves] = move;
                    numMoves++;
                }
            }
        }
    }

    if (numMoves) {
        battleCtx->msgMoveTemp = moves[LCRNG_Next() % numMoves];
    } else {
        ov11_0223A424(battleCtx, jumpOnFail);
    }
    return 0;
}
