/* BtlCmd_TryProtection: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "math_util.h"

extern u16 ov11_0225DC34[];
s32 BattleSystem_NicknameTag(void *, s32);
s32 ov11_0223A404(void *);
s32 ov11_0223A424(void *, s32);

s32 BtlCmd_TryProtection(BattleSystem *battleSys, BattleContext *battleCtx) {
    s32 jumpOnFail;
    s32 waiting, i, more;

    ov11_0223A424(battleCtx, 1);
    jumpOnFail = ov11_0223A404(battleCtx);

    if (battleCtx->moveProtect[battleCtx->attacker] != 0xB6 && battleCtx->moveProtect[battleCtx->attacker] != 0xC5 && battleCtx->moveProtect[battleCtx->attacker] != 0xCB) {
        battleCtx->battleMons[battleCtx->attacker].moveEffectsData.protectSuccessTurns = 0;
    }

    waiting = 0;
    for (i = 0; i < BattleSystem_GetMaxBattlers(battleSys); i++) {
        if (battleCtx->battlerActions[i][0] != 0x27) {
            waiting++;
        }
    }
    if (waiting == 1) {
        more = 0;
    } else {
        more = 1;
    }

    if (ov11_0225DC34[battleCtx->battleMons[battleCtx->attacker].moveEffectsData.protectSuccessTurns] >= LCRNG_Next() && more) {
        if (battleCtx->aiContext.moveTable[battleCtx->moveCur].effect == 0x6F) {
            battleCtx->turnFlags[battleCtx->attacker].protecting = 1;
            battleCtx->msgBuffer.id = 0x11A;
        }
        if (battleCtx->aiContext.moveTable[battleCtx->moveCur].effect == 0x74) {
            battleCtx->turnFlags[battleCtx->attacker].enduring = 1;
            battleCtx->msgBuffer.id = 0x1BA;
        }
        battleCtx->msgBuffer.tags = 2;
        battleCtx->msgBuffer.params[0] = BattleSystem_NicknameTag(battleCtx, battleCtx->attacker);
        if (battleCtx->battleMons[battleCtx->attacker].moveEffectsData.protectSuccessTurns < 3) {
            battleCtx->battleMons[battleCtx->attacker].moveEffectsData.protectSuccessTurns++;
        }
    } else {
        battleCtx->battleMons[battleCtx->attacker].moveEffectsData.protectSuccessTurns = 0;
        ov11_0223A424(battleCtx, jumpOnFail);
    }
    return 0;
}
