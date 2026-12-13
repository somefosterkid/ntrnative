#include "pch/global_pch.h"
#define FieldOverworldState_GetExitLocation LocalFieldData_GetSpecialSpawnWarpPtr
#define FieldOverworldState_GetSpecialLocation LocalFieldData_GetDynamicWarp
#define FieldSystem_RecordFirstCompletion Script_SavRTC_DateTimeTox2C
#define FieldTask_GetFieldSystem TaskManager_GetFieldSystem
#define FieldTask_InitCall TaskManager_Call
#define GameRecords_IncrementRecordValue GameStats_Inc
#define Party_GiveChampionRibbons GiveAllMonsTheSinnohChampRibbon
#define SaveData_GetFieldOverworldState Save_LocalFieldData_Get
#define SaveData_GetGameRecords Save_GameStats_Get
#define SaveData_GetParty SaveArray_Party_Get
#define SaveData_GetPlayTime Save_PlayerData_GetIGTAddr
#define SaveData_GetPokedex Save_Pokedex_Get
#define SaveData_GetTrainerInfo Save_PlayerData_GetProfile
#define SaveData_GetVarsFlags Save_VarsFlags_Get
#define SystemFlag_SetCommunicationClubAccessible sub_0205F154
#define SystemFlag_SetGameCompleted sub_0205ECFC
#define TrainerInfo_Gender PlayerProfile_GetTrainerGender
#define TrainerInfo_SetMainStoryCleared PlayerProfile_SetGameClearFlag
#define DP_RECORD_TIMES_ENTERED_HALL_OF_FAME 46 // D/P game record index (Platinum: RECORD_TIMES_ENTERED_HALL_OF_FAME)
#include "clear_game.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "generated/game_records.h"
#include "generated/text_banks.h"

#include "struct_defs/clear_game_player_info.h"
#include "struct_defs/hall_of_fame_display_data.h"

#include "field/field_system.h"
#include "savedata/save_table.h"

#include "bg_window.h"
#include "field_message.h"
#include "field_overworld_state.h"
#include "field_task.h"
#include "game_options.h"
#include "game_records.h"
#include "gx_layers.h"
#include "hall_of_fame_entries.h"
#include "heap.h"
#include "item_use_pokemon.h"
#include "location.h"
#include "main.h"
#include "message.h"
#include "message_util.h"
#include "party.h"
#include "pokedex.h"
#include "render_window.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "system_flags.h"
#include "trainer_info.h"
#include "unk_0203D1B8.h"
#include "unk_02054884.h"
#include "unk_020559DC.h"
#include "vars_flags.h"

#include "res/text/bank/common_strings.h"

typedef struct ClearGameStruct {
    BOOL gameCompleted;
    HallOfFameDisplayData displayData;
    ClearGamePlayerInfo playerInfo;
    Window window;
    String *string;
    void *dial;
    int printerID;
    int delay;
} ClearGameStruct;

void sub_02052F28(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
void sub_02052FA8(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
void sub_02053028(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct, int saveResult);
void ClearGame_FreeStringDestroyDialClearWindow(ClearGameStruct *clearGameStruct);
void ClearGame_FreeStringRemoveWindowFreeTilemapBuffer(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
BOOL ClearGame_FieldMessageFinishedPrinting(ClearGameStruct *clearGameStruct);

void ClearGame_AddHallOfFameEntry(FieldSystem *fieldSystem, BOOL gameCompleted);

BOOL FieldTask_DoClearGameSequence(FieldTask *task);

void CallTask_GameClear(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    Location *startLocation, *firstRespawnLocation;
    VarsFlags *varsFlags;
    TrainerInfo *trainerInfo;
    ClearGameStruct *clearGameStruct = Heap_Alloc(HEAP_ID_FIELD3, sizeof(ClearGameStruct));
    GameRecords *gameRecords;
    Party *party;

    varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);
    trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    startLocation = FieldOverworldState_GetSpecialLocation(SaveData_GetFieldOverworldState(fieldSystem->saveData));
    firstRespawnLocation = FieldOverworldState_GetExitLocation(SaveData_GetFieldOverworldState(fieldSystem->saveData));

    clearGameStruct->gameCompleted = SystemFlag_CheckGameCompleted(varsFlags);
    clearGameStruct->displayData.trainerInfo = SaveData_GetTrainerInfo(fieldSystem->saveData);
    clearGameStruct->displayData.party = SaveData_GetParty(fieldSystem->saveData);
    clearGameStruct->displayData.playTime = SaveData_GetPlayTime(fieldSystem->saveData);
    clearGameStruct->playerInfo.gender = TrainerInfo_Gender(SaveData_GetTrainerInfo(fieldSystem->saveData));
    clearGameStruct->playerInfo.gameCompleted = SystemFlag_CheckGameCompleted(varsFlags);
    clearGameStruct->playerInfo.pokedex = SaveData_GetPokedex(fieldSystem->saveData);

    if (SystemFlag_CheckGameCompleted(varsFlags) == FALSE) {
        FieldSystem_RecordFirstCompletion(fieldSystem);
    }

    party = SaveData_GetParty(fieldSystem->saveData);

    Party_GiveChampionRibbons(party);
    SetPlayerStartLocation(startLocation);
    SetPlayerFirstRespawnLocation(firstRespawnLocation);
    SystemFlag_SetCommunicationClubAccessible(varsFlags);
    SystemFlag_SetGameCompleted(varsFlags);
    TrainerInfo_SetMainStoryCleared(trainerInfo);

    gameRecords = SaveData_GetGameRecords(fieldSystem->saveData);

    GameRecords_IncrementRecordValue(gameRecords, DP_RECORD_TIMES_ENTERED_HALL_OF_FAME);
    FieldTask_InitCall(task, FieldTask_DoClearGameSequence, clearGameStruct);
}

void sub_02052F28(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);

void sub_02052FA8(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);

BOOL ClearGame_FieldMessageFinishedPrinting(ClearGameStruct *clearGameStruct);

void ClearGame_FreeStringDestroyDialClearWindow(ClearGameStruct *clearGameStruct);

void sub_02053028(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct, int saveResult);

void ClearGame_FreeStringRemoveWindowFreeTilemapBuffer(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
