/* BattleTower_GetOpponentTrainerID: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "dwc.h"
#include "battle_tower.h"
#include "struct_defs/battle_tower.h"

extern const u16 ov06_02250C70[7][2];
extern const u16 ov06_02250C90[7][2];

u16 BattleTower_GetOpponentTrainerID(BattleTower *battleTower, u8 roomNum, u8 opponentNum, int challengeMode)
{
    u16 min, max;

    if (challengeMode == 0) {
        if (roomNum == 2 && opponentNum == 6) {
            return 0x131;
        }
        if (roomNum == 6 && opponentNum == 6) {
            return 0x132;
        }
    }

    if (roomNum < 7) {
        if (opponentNum == 6) {
            min = ov06_02250C90[roomNum][0];
            max = ov06_02250C90[roomNum][1];
            return min + BattleTower_GetRandom(battleTower) % (u16)(max - min + 1);
        }
        min = ov06_02250C70[roomNum][0];
        max = ov06_02250C70[roomNum][1];
        return min + BattleTower_GetRandom(battleTower) % (u16)(max - min + 1);
    }
    return BattleTower_GetRandom(battleTower) % 100 + 200;
}
