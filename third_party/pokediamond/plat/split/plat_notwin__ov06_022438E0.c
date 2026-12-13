/* ov06_022438E0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_defs/battle_tower.h"
#include "unk_0206B9D8.h"

u16 ov06_022438E0(BattleTower *battleTower) {
    battleTower->currentBattle += 1;
    battleTower->rng = BattleTower_RngNext(battleTower->rng);
    battleTower->nextOpponentNum += 1;
    return (u16) battleTower->nextOpponentNum;
}
