#include "pch/global_pch.h"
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

#define DP_MON_DATA_LEVEL 160 /* D/P: MON_DATA ids >= NICKNAME are one lower than Platinum */

void FieldBattleDTO_InitFromGameState(FieldBattleDTO *dto, const FieldSystem *fieldSystem)
{
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    Party *party = SaveData_GetParty(fieldSystem->saveData);
    Bag *bag = SaveData_GetBag(fieldSystem->saveData);
    Pokedex *pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    ChatotCry *chatotCry = SaveData_GetChatotCry(fieldSystem->saveData);
    Options *options = SaveData_GetOptions(fieldSystem->saveData);
    FieldOverworldState *fieldOverworldState = SaveData_GetFieldOverworldState(fieldSystem->saveData);

    SetBackgroundAndTerrain(dto, fieldSystem);
    FieldBattleDTO_CopyTrainerInfoToBattler(dto, trainerInfo, BATTLER_PLAYER_1);
    FieldBattleDTO_CopyPartyToBattler(dto, party, BATTLER_PLAYER_1);
    Bag_Copy(bag, dto->bag);
    Pokedex_Copy(pokedex, dto->pokedex);
    Options_Copy(options, dto->options);
    FieldBattleDTO_CopyChatotCryToBattler(dto, chatotCry, BATTLER_PLAYER_1);

    dto->pcBoxes = SaveData_GetPCBoxes(fieldSystem->saveData);
    dto->mapLabelTextID = MapHeader_GetMapLabelTextID(fieldSystem->location->mapHeaderID);
    dto->timeOfDay = FieldSystem_GetTimeOfDay(fieldSystem);
    dto->mapEvolutionMethod = MapHeader_GetMapEvolutionMethod(fieldSystem->location->mapHeaderID);
    dto->visitedContestHall = PokemonSummaryScreen_ShowContestData(fieldSystem->saveData);
    dto->metBebe = SystemFlag_CheckMetBebe(SaveData_GetVarsFlags(fieldSystem->saveData));
    dto->fieldWeather = FieldOverworldState_GetWeather(fieldOverworldState);
    dto->bagCursor = fieldSystem->bagCursor;
    dto->poketch = SaveData_GetPoketch(fieldSystem->saveData);
    dto->wiFiHistory = SaveData_WiFiHistory(fieldSystem->saveData);
    dto->records = SaveData_GetGameRecords(fieldSystem->saveData);
    dto->journalEntry = fieldSystem->journalEntry;
    dto->palPad = SaveData_GetPalPad(fieldSystem->saveData);
    dto->mapHeaderID = fieldSystem->location->mapHeaderID;
}

void FieldBattleDTO_Init(FieldBattleDTO *dto, const FieldSystem *fieldSystem)
{
    FieldBattleDTO_InitFromGameState(dto, fieldSystem);
    FieldBattleDTO_CopyPlayerInfoToTrainerData(dto);
}

void FieldBattleDTO_InitWithNormalizedMonLevels(FieldBattleDTO *dto, const FieldSystem *fieldSystem, int level)
{
    int i;
    u32 levelBaseExp;
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    Party *party = SaveData_GetParty(fieldSystem->saveData);
    Bag *bag = SaveData_GetBag(fieldSystem->saveData);
    Pokedex *pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    ChatotCry *chatotCry = SaveData_GetChatotCry(fieldSystem->saveData);
    Options *options = SaveData_GetOptions(fieldSystem->saveData);

    dto->background = BACKGROUND_INDOORS_1;
    dto->terrain = TERRAIN_BUILDING;

    FieldBattleDTO_CopyTrainerInfoToBattler(dto, trainerInfo, BATTLER_PLAYER_1);

    Pokemon *mon = Pokemon_New(HEAP_ID_FIELD2);
    Party_InitWithCapacity(dto->parties[BATTLER_PLAYER_1], Party_GetCurrentCount(party));
    for (i = 0; i < Party_GetCurrentCount(party); i++) {
        Pokemon_Copy(Party_GetPokemonBySlotIndex(party, i), mon);

        if (Pokemon_GetValue(mon, DP_MON_DATA_LEVEL, NULL) != level && level != 0) {
            levelBaseExp = Pokemon_GetSpeciesBaseExpAt(Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL), level);
            Pokemon_SetValue(mon, MON_DATA_EXPERIENCE, &levelBaseExp);
            Pokemon_CalcLevelAndStats(mon);
        }

        FieldBattleDTO_AddPokemonToBattler(dto, mon, BATTLER_PLAYER_1);
    }
    Heap_Free(mon);

    Bag_Copy(bag, dto->bag);
    Pokedex_Copy(pokedex, dto->pokedex);
    Options_Copy(options, dto->options);
    FieldBattleDTO_CopyChatotCryToBattler(dto, chatotCry, BATTLER_PLAYER_1);

    dto->pcBoxes = SaveData_GetPCBoxes(fieldSystem->saveData);
    dto->timeOfDay = FieldSystem_GetTimeOfDay(fieldSystem);
    dto->bagCursor = fieldSystem->bagCursor;
    dto->poketch = SaveData_GetPoketch(fieldSystem->saveData);
    dto->wiFiHistory = SaveData_WiFiHistory(fieldSystem->saveData);
    dto->records = SaveData_GetGameRecords(fieldSystem->saveData);
    dto->journalEntry = fieldSystem->journalEntry;
    dto->palPad = SaveData_GetPalPad(fieldSystem->saveData);
    dto->mapHeaderID = fieldSystem->location->mapHeaderID;

    FieldBattleDTO_CopyPlayerInfoToTrainerData(dto);
}

void FieldBattleDTO_InitWithPartyOrder(FieldBattleDTO *dto, const FieldSystem *fieldSystem, const Party *party, const u8 *partyOrder)
{
    TrainerInfo *trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    Bag *bag = SaveData_GetBag(fieldSystem->saveData);
    Pokedex *pokedex = SaveData_GetPokedex(fieldSystem->saveData);
    ChatotCry *chatotCry = SaveData_GetChatotCry(fieldSystem->saveData);
    Options *options = SaveData_GetOptions(fieldSystem->saveData);
    const BattleRegulation *regulation = fieldSystem->battleRegulation;
    int i;
    Pokemon *mon;

    dto->background = BACKGROUND_INDOORS_1;
    dto->terrain = TERRAIN_BUILDING;

    FieldBattleDTO_CopyTrainerInfoToBattler(dto, trainerInfo, BATTLER_PLAYER_1);

    if (partyOrder == NULL) {
        FieldBattleDTO_CopyPartyToBattler(dto, party, BATTLER_PLAYER_1);
    } else {
        int numToCopy = 0;
        for (i = 0; i < MAX_PARTY_SIZE; i++) {
            if (partyOrder[i] != 0) {
                numToCopy++;
            }
        }

        if (numToCopy == 0) {
            FieldBattleDTO_CopyPartyToBattler(dto, party, BATTLER_PLAYER_1);
        } else {
            mon = Pokemon_New(HEAP_ID_FIELD2);
            Party_InitWithCapacity(dto->parties[BATTLER_PLAYER_1], numToCopy);
            for (i = 0; i < numToCopy; i++) {
                Pokemon_Copy(Party_GetPokemonBySlotIndex(party, partyOrder[i] - 1), mon);
                FieldBattleDTO_AddPokemonToBattler(dto, mon, BATTLER_PLAYER_1);
            }

            Heap_Free(mon);
        }
    }

    if (regulation) {
        if (BattleRegulation_GetRuleValue(regulation, BATTLE_REGULATION_RULE_MOVE_RESTRICTIONS)) {
            dto->rulesetMask = 1;
        }
    }

    Bag_Copy(bag, dto->bag);
    Pokedex_Copy(pokedex, dto->pokedex);
    Options_Copy(options, dto->options);
    FieldBattleDTO_CopyChatotCryToBattler(dto, chatotCry, BATTLER_PLAYER_1);

    dto->pcBoxes = SaveData_GetPCBoxes(fieldSystem->saveData);
    dto->timeOfDay = FieldSystem_GetTimeOfDay(fieldSystem);
    dto->bagCursor = fieldSystem->bagCursor;
    dto->wiFiHistory = SaveData_WiFiHistory(fieldSystem->saveData);
    dto->records = SaveData_GetGameRecords(fieldSystem->saveData);
    dto->journalEntry = fieldSystem->journalEntry;
    dto->mapHeaderID = fieldSystem->location->mapHeaderID;
    dto->palPad = SaveData_GetPalPad(fieldSystem->saveData);

    if (sub_020326C4(CommManager_GetCommType())) {
        int unionAppearance = TrainerInfo_Appearance(trainerInfo);
        int unionGender = TrainerInfo_Gender(trainerInfo);

        dto->trainer[BATTLER_PLAYER_1].header.trainerType = Appearance_GetData(unionGender, unionAppearance, APPEARANCE_DATA_TRAINER_CLASS_2);
        CharCode_Copy(dto->trainer[BATTLER_PLAYER_1].name, TrainerInfo_Name(dto->trainerInfo[BATTLER_PLAYER_1]));
        dto->trainer[BATTLER_PLAYER_2] = dto->trainer[BATTLER_PLAYER_1];
    } else {
        FieldBattleDTO_CopyPlayerInfoToTrainerData(dto);
    }
}
