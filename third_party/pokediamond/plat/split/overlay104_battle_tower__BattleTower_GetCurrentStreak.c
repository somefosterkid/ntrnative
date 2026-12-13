#include "overlay104/battle_tower.h"

#include <nitro.h>

#include "generated/battle_tower_modes.h"

#include "struct_defs/battle_tower.h"

#include "overlay104/battle_tower_helpers.h"
#include "overlay104/frontier_opponents.h"

#include "savedata.h"
#include "unk_0206B9D8.h"

u16 BattleTower_GetObjectIDFromOpponentIDInFrontierScript(BattleTower *battleTower, u16 opponentID);
void BattleTower_SetBeatPalmer(BattleTower *battleTower, u16 value);
u16 BattleTower_GetCurrentStreak(BattleTower *battleTower);

void BattleTower_CreateOpponentParties(BattleTower *battleTower, SaveData *saveData);

u16 BattleTower_GetObjectIDFromOpponentIDInFrontierScript(BattleTower *battleTower, u16 opponentID);

void BattleTower_SetBeatPalmer(BattleTower *battleTower, u16 value);

u16 BattleTower_IncrementCurrentBattle(BattleTower *battleTower);

u16 BattleTower_GetCurrentStreak(BattleTower *battleTower)
{
    if ((u32)battleTower->startingStreak + battleTower->currentBattle > 0xFFFF) {
        return 0xFFFF;
    } else {
        return battleTower->startingStreak + battleTower->currentBattle;
    }
}
