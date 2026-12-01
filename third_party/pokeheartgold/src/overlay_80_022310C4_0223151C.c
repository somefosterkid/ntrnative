#include "global.h"
#include "overlay_12_field_battle_dto.h"
#include "overlay_80_frontier_opponent.h"
#include "constants/heap.h"
#include "save.h"
#include "pokemon_types_def.h"
#include "save_frontier.h"
#include "overlay_80_battle_hall.h"

struct BattleHall;
struct BattleHallSave;
struct FieldBattleDTO;
struct FrontierOpponent;
struct FrontierPokemon;
struct FrontierTrainer;
struct Party;
struct Pokemon;
struct SaveData;
enum BattleFrontierStatsIndex sub_0205C0F4(u8 challengeType);
enum BattleFrontierStatsIndex sub_0205C11C(u8 challengeType);
enum BattleFrontierStatsIndex sub_0205C144(u8 challengeType);
int sub_0205C268(u32 statIndex);
BOOL sub_020313C4(SaveData *saveData, enum BattleFrontierStatsIndex recordIndex, enum BattleFrontierStatsIndex speciesIndex, int hostFriendID, int challengeType, enum HeapID heapID, int *resultCode, int *saveResult);

void ov80_0223151C(BattleHall *battleHall, u16 *updated);

void ov80_0223151C(BattleHall *battleHall, u16 *updated) {
    int unused, unused2;

    if (battleHall->challengeType != 3) {
        *updated = sub_020313C4(battleHall->saveData, sub_0205C0F4(battleHall->challengeType), sub_0205C11C(battleHall->challengeType), sub_0205C268(sub_0205C0F4(battleHall->challengeType)), sub_0205C144(battleHall->challengeType), HEAP_ID_FIELD2, &unused, &unused2);
    } else {
        *updated = 0;
    }
}
