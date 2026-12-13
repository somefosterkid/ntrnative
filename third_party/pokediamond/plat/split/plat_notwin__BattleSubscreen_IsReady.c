/* BattleSubscreen_IsReady: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_subscreen.h"

int ov11_0225B780(BattleSubscreen *btlSubscreen);

BOOL BattleSubscreen_IsReady(BattleSubscreen *btlSubscreen)
{
    if (btlSubscreen->menuTransitionTask == NULL && btlSubscreen->unused_10 == NULL && btlSubscreen->unused_684 == NULL && ov11_0225B780(btlSubscreen) == 1) {
        return TRUE;
    }

    return FALSE;
}
