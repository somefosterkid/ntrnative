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

void FieldBattleDTO_Free(FieldBattleDTO *dto)
{
    int i;
    for (i = 0; i < 4; i++) {
        GF_ASSERT(dto->parties[i] != NULL);
        Heap_Free(dto->parties[i]);
    }

    for (i = 0; i < 4; i++) {
        GF_ASSERT(dto->trainerInfo[i] != NULL);
        Heap_Free(dto->trainerInfo[i]);
    }

    for (i = 0; i < 4; i++) {
        GF_ASSERT(dto->chatotCries[i] != NULL);
        Heap_Free(dto->chatotCries[i]);
    }

    Heap_Free(dto->bag);
    Heap_Free(dto->pokedex);
    Heap_Free(dto->options);
    CaptureAttempt_Free(dto->captureAttempt);
    Heap_Free(dto);
}

void FieldBattleDTO_AddPokemonToBattler(FieldBattleDTO *dto, Pokemon *src, int battler)
{
    GF_ASSERT(battler < MAX_BATTLERS);
    BOOL success = Party_AddPokemon(dto->parties[battler], src);
    GF_ASSERT(success);
}

void FieldBattleDTO_CopyPartyToBattler(FieldBattleDTO *dto, const Party *src, int battler)
{
    GF_ASSERT(battler < MAX_BATTLERS);
    Party_Copy(src, dto->parties[battler]);
}

void FieldBattleDTO_CopyTrainerInfoToBattler(FieldBattleDTO *dto, const TrainerInfo *src, int battler)
{
    GF_ASSERT(battler < MAX_BATTLERS);
    TrainerInfo_Copy(src, dto->trainerInfo[battler]);
}

void FieldBattleDTO_CopyChatotCryToBattler(FieldBattleDTO *dto, const ChatotCry *src, int battler)
{
    ChatotCry_Copy(dto->chatotCries[battler], src);
}

void FieldBattleDTO_InitFromGameState(FieldBattleDTO *dto, const FieldSystem *fieldSystem);

void FieldBattleDTO_Init(FieldBattleDTO *dto, const FieldSystem *fieldSystem);

void FieldBattleDTO_InitWithNormalizedMonLevels(FieldBattleDTO *dto, const FieldSystem *fieldSystem, int level);

void FieldBattleDTO_InitWithPartyOrder(FieldBattleDTO *dto, const FieldSystem *fieldSystem, const Party *party, const u8 *partyOrder);

void FieldBattleDTO_InitWithPartyOrderFromSave(FieldBattleDTO *dto, const FieldSystem *fieldSystem, const u8 *partyOrder);

void FieldBattleDTO_UpdateFieldSystem(const FieldBattleDTO *dto, FieldSystem *fieldSystem);

void FieldBattleDTO_UpdatePokedex(const FieldBattleDTO *dto, FieldSystem *fieldSystem);

extern const enum BattleTerrain sTerrainForBackground[];

int CalcTerrain(const FieldSystem *fieldSystem, enum BattleBackground background);

void SetBackgroundAndTerrain(FieldBattleDTO *dto, const FieldSystem *fieldSystem);

void FieldBattleDTO_SetWaterTerrain(FieldBattleDTO *dto);

BOOL CheckPlayerWonBattle(u32 battleResult);

BOOL CheckPlayerLostBattle(u32 battleResult);

BOOL CheckPlayerDidNotCaptureWildMon(u32 battleResult);

void FieldBattleDTO_CopyPlayerInfoToTrainerData(FieldBattleDTO *dto);
