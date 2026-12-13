/* BattleTower_SetupBattle: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum body, D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/battle.h"
#include "constants/heap.h"
#include "field/field_system.h"
#include "field_battle_data_transfer.h"
#include "generated/battle_tower_modes.h"
#include "heap.h"
#include "inlines.h"
#include "overlay104/frontier_opponents.h"
#include "party.h"
#include "pokemon.h"
#include "struct_defs/battle_tower.h"
#include "struct_defs/pokemon.h"

s32 ov06_02244528(u32 arg0);
void ov06_02244D04(FieldBattleDTO *battleDTO, FrontierOpponent *opponent, int numMons, int battlerId, enum HeapID heapID);
#define BT_MON_DATA_SPECIES 5
#define BT_MON_DATA_EXPERIENCE 8
#define BT_MON_DATA_LEVEL 160
#define BT_BACKGROUND_BATTLE_TOWER 6
#define BT_TERRAIN_BATTLE_TOWER 9

FieldBattleDTO *BattleTower_SetupBattle(BattleTower *battleTower, FieldSystem *fieldSystem)
{
    int i;

    FieldBattleDTO *dto = FieldBattleDTO_New(battleTower->heapID, ov06_02244528(battleTower->challengeMode));
    Party *party = SaveData_GetParty(fieldSystem->saveData);

    FieldBattleDTO_InitFromGameState(dto, fieldSystem);

    dto->background = BT_BACKGROUND_BATTLE_TOWER;
    dto->terrain = BT_TERRAIN_BATTLE_TOWER;

    Pokemon *mon = Pokemon_New(battleTower->heapID);
    u8 level = 50;

    Party_InitWithCapacity(dto->parties[BATTLER_PLAYER_1], battleTower->partySize);

    for (i = 0; i < battleTower->partySize; i++) {
        Pokemon_Copy(Party_GetPokemonBySlotIndex(party, battleTower->partySlots[i]), mon);

        if (Pokemon_GetValue(mon, BT_MON_DATA_LEVEL, NULL) > level) {
            u32 exp = Pokemon_GetSpeciesBaseExpAt(Pokemon_GetValue(mon, BT_MON_DATA_SPECIES, NULL), level);

            Pokemon_SetValue(mon, BT_MON_DATA_EXPERIENCE, &exp);
            Pokemon_CalcLevelAndStats(mon);
        }

        FieldBattleDTO_AddPokemonToBattler(dto, mon, BATTLER_PLAYER_1);
    }

    Heap_Free(mon);
    FieldBattleDTO_CopyPlayerInfoToTrainerData(dto);

    ov06_02244D04(dto, &(battleTower->opponents[0]), battleTower->partySize, BATTLER_ENEMY_1, battleTower->heapID);

    switch (battleTower->challengeMode) {
    case BATTLE_TOWER_MODE_MULTI:
        ov06_02244D04(dto, &(battleTower->partners[battleTower->partnerID]), battleTower->partySize, BATTLER_PLAYER_2, battleTower->heapID);
        // fall through
    case BATTLE_TOWER_MODE_LINK_MULTI:
        ov06_02244D04(dto, &(battleTower->opponents[1]), battleTower->partySize, BATTLER_ENEMY_2, battleTower->heapID);
        break;
    default:
        break;
    }

    return dto;
}
