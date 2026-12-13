#include "struct_defs/battle_tower.h"
#include "unk_0206B9D8.h"

u16 ov06_022441F4(BattleTower *battleTower)
{
    battleTower->rng = BattleTower_RngNext(battleTower->rng);
    return (u16)(battleTower->rng / 65535);
}
