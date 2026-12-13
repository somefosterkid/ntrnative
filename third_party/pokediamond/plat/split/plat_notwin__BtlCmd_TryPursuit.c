/* BtlCmd_TryPursuit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"

s32 Battler_CheckTruant(BattleContext *, s32);
s32 Battler_SelectedMove(BattleContext *, s32);
s32 Battler_SlotForMove(BattleMon *, u16);
s32 ov11_02246D1C(BattleContext *, s32);
s32 Battler_HeldItemEffect(BattleContext *, s32);
s32 Battler_HeldItemPower(BattleContext *, s32, s32);
void BattleSystem_SetupLoop(BattleSystem *, BattleContext *);
s32 ov11_0223A404(void *);
s32 ov11_0223A424(void *, s32);

s32 BtlCmd_TryPursuit(BattleSystem *battleSys, BattleContext *battleCtx) {
    s32 jumpIfNoTrigger;
    s32 i;
    s32 maxBattlers;
    s32 move;
    s32 moveSlot;

    ov11_0223A424(battleCtx, 1);
    jumpIfNoTrigger = ov11_0223A404(battleCtx);
    maxBattlers = BattleSystem_GetMaxBattlers(battleSys);

    for (i = 0; i < maxBattlers; i++) {
        if (battleCtx->battlerActions[i][0] != 0x27
            && battleCtx->battleMons[i].curHP
            && (battleCtx->battleMons[i].status & 0x27) == 0
            && Battler_CheckTruant(battleCtx, i) == 0
            && BattleSystem_GetBattlerSide(battleSys, i) != BattleSystem_GetBattlerSide(battleSys, battleCtx->switchedMon)) {
            if (battleCtx->battleMons[i].moveEffectsData.encoredMove
                && battleCtx->battleMons[i].moveEffectsData.encoredMove == battleCtx->battleMons[i].moves[battleCtx->battleMons[i].moveEffectsData.encoredMoveSlot]) {
                move = battleCtx->battleMons[i].moveEffectsData.encoredMove;
            } else {
                move = Battler_SelectedMove(battleCtx, i);
            }

            if (move) {
                moveSlot = Battler_SlotForMove(&battleCtx->battleMons[i], move);

                if (battleCtx->aiContext.moveTable[move].effect == 0x80 && battleCtx->battleMons[i].ppCur[moveSlot]) {
                    battleCtx->battleMons[i].ppCur[moveSlot]--;

                    if (ov11_02246D1C(battleCtx, battleCtx->switchedMon) == 0x2E && battleCtx->battleMons[i].ppCur[moveSlot]) {
                        battleCtx->battleMons[i].ppCur[moveSlot]--;
                    }

                    BattleSystem_SetupLoop(battleSys, battleCtx);
                    battleCtx->attacker = i;
                    battleCtx->defender = battleCtx->switchedMon;
                    battleCtx->powerMul = 0x14;
                    battleCtx->moveCur = move;
                    battleCtx->movePrevByBattler[i] = move;
                    battleCtx->battlerActions[i][0] = 0x27;
                    break;
                }
            }
        }
    }

    if (i == maxBattlers) {
        ov11_0223A424(battleCtx, jumpIfNoTrigger);
    } else {
        s32 effect = Battler_HeldItemEffect(battleCtx, battleCtx->attacker);
        s32 power = Battler_HeldItemPower(battleCtx, battleCtx->attacker, 0);

        if (effect == 0x36 || effect == 0x72 || effect == 0x7C) {
            battleCtx->battleMons[battleCtx->attacker].moveEffectsData.choiceLockedMove = move;
        }
    }
    return 0;
}
