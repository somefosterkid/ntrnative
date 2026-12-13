/* BtlCmd_CalcWeightBasedPower: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_context.h"
#include "battle/common.h"
#include "struct_defs/battle_system.h"

extern const u16 ov11_0225DCA8[][2];
extern const u16 ov11_0225DCAA[][2];
void BattleScript_Iter(BattleContext *battleCtx, int count);

BOOL BtlCmd_CalcWeightBasedPower(BattleSystem *battleSys, BattleContext *battleCtx)
{
    BattleScript_Iter(battleCtx, 1);

    int i = 0;
    int monWeight = DEFENDING_MON.weight;

    do {
        if (ov11_0225DCA8[i][0] >= monWeight) {
            break;
        }
        i++;
    } while (ov11_0225DCA8[i][0] != 0xFFFF);

    if (ov11_0225DCA8[i][0] != 0xFFFF) {
        battleCtx->movePower = ov11_0225DCAA[i][0];
    } else {
        battleCtx->movePower = 120;
    }

    return FALSE;
}
