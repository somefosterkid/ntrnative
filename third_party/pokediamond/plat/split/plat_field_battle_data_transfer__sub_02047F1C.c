#include "field_battle_data_transfer.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/overworld_weather.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/items.h"
#include "generated/species.h"

#include "struct_defs/chatot_cry.h"
#include "struct_defs/player_data.h"
#include "struct_defs/trainer.h"

#include "applications/pokemon_summary_screen/main.h"
#include "field/field_system.h"
#include "savedata/save_table.h"

#include "appearance.h"
#include "bag.h"
#include "battle_regulation.h"
#include "charcode_util.h"
#include "chatot_cry.h"
#include "comm_manager.h"
#include "communication_system.h"
#include "field_overworld_state.h"
#include "game_options.h"
#include "game_records.h"
#include "heap.h"
#include "journal.h"
#include "map_header.h"
#include "map_tile_behavior.h"
#include "message.h"
#include "pal_pad.h"
#include "party.h"
#include "player_avatar.h"
#include "pokedex.h"
#include "pokemon.h"
#include "poketch.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "system.h"
#include "system_data.h"
#include "system_flags.h"
#include "system_vars.h"
#include "terrain_collision_manager.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "unk_0203266C.h"
#include "unk_020559DC.h"
#include "vars_flags.h"

#include "res/text/bank/location_names.h"

int CalcTerrain(const FieldSystem *fieldSystem, enum BattleBackground background);
void SetBackgroundAndTerrain(FieldBattleDTO *dto, const FieldSystem *fieldSystem);

FieldBattleDTO *FieldBattleDTO_New(enum HeapID heapID, u32 battleType);

FieldBattleDTO *FieldBattleDTO_NewSafari(enum HeapID heapID, int countSafariBalls);

FieldBattleDTO *FieldBattleDTO_NewPalPark(enum HeapID heapID, int countParkBalls);

FieldBattleDTO *FieldBattleDTO_NewCatchingTutorial(enum HeapID heapID, const FieldSystem *fieldSystem);

void FieldBattleDTO_Free(FieldBattleDTO *dto);

void FieldBattleDTO_AddPokemonToBattler(FieldBattleDTO *dto, Pokemon *src, int battler);

void FieldBattleDTO_CopyPartyToBattler(FieldBattleDTO *dto, const Party *src, int battler);

void FieldBattleDTO_CopyTrainerInfoToBattler(FieldBattleDTO *dto, const TrainerInfo *src, int battler);

void FieldBattleDTO_CopyChatotCryToBattler(FieldBattleDTO *dto, const ChatotCry *src, int battler);

void FieldBattleDTO_InitFromGameState(FieldBattleDTO *dto, const FieldSystem *fieldSystem);

void FieldBattleDTO_Init(FieldBattleDTO *dto, const FieldSystem *fieldSystem);

void FieldBattleDTO_InitWithNormalizedMonLevels(FieldBattleDTO *dto, const FieldSystem *fieldSystem, int level);

void FieldBattleDTO_InitWithPartyOrder(FieldBattleDTO *dto, const FieldSystem *fieldSystem, const Party *party, const u8 *partyOrder);

void FieldBattleDTO_InitWithPartyOrderFromSave(FieldBattleDTO *dto, const FieldSystem *fieldSystem, const u8 *partyOrder)
{
    FieldBattleDTO_InitWithPartyOrder(dto, fieldSystem, SaveData_GetParty(fieldSystem->saveData), partyOrder);
}

void FieldBattleDTO_UpdateFieldSystem(const FieldBattleDTO *dto, FieldSystem *fieldSystem)
{
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    Party *party = SaveData_GetParty(fieldSystem->saveData);
    Bag *bag = SaveData_GetBag(fieldSystem->saveData);
    Pokedex *pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    u16 *fieldSysSafariBalls = FieldOverworldState_GetSafariBallCount(SaveData_GetFieldOverworldState(fieldSystem->saveData));

    TrainerInfo_Copy(dto->trainerInfo[BATTLER_PLAYER_1], trainerInfo);
    Party_Copy(dto->parties[BATTLER_PLAYER_1], party);
    Bag_Copy(dto->bag, bag);
    Pokedex_Copy(dto->pokedex, pokedex);

    *fieldSysSafariBalls = dto->countSafariBalls;
}

void FieldBattleDTO_UpdatePokedex(const FieldBattleDTO *dto, FieldSystem *fieldSystem)
{
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    Party *party = SaveData_GetParty(fieldSystem->saveData);
    Bag *bag = SaveData_GetBag(fieldSystem->saveData);
    Pokedex *pokedex = SaveData_GetPokedex(fieldSystem->saveData);

    Pokedex_Copy(dto->pokedex, pokedex);
}

extern const enum BattleTerrain sTerrainForBackground[];

int CalcTerrain(const FieldSystem *fieldSystem, enum BattleBackground background);

void SetBackgroundAndTerrain(FieldBattleDTO *dto, const FieldSystem *fieldSystem);

void FieldBattleDTO_SetWaterTerrain(FieldBattleDTO *dto);

BOOL CheckPlayerWonBattle(u32 battleResult);

BOOL CheckPlayerLostBattle(u32 battleResult);

BOOL CheckPlayerDidNotCaptureWildMon(u32 battleResult);

void FieldBattleDTO_CopyPlayerInfoToTrainerData(FieldBattleDTO *dto);
