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

void ClearGame_AddHallOfFameEntry(FieldSystem *fieldSystem, BOOL gameCompleted)
{
    Party *party;
    RTCDate date;
    int resultCode;
    HallOfFame *hallOfFame = SaveData_HallOfFame(fieldSystem->saveData, HEAP_ID_FIELD2, &resultCode);

    if (resultCode != LOAD_RESULT_OK || !gameCompleted) {
        HallOfFame_Init(hallOfFame);
    }

    party = SaveData_GetParty(fieldSystem->saveData);

    GetCurrentDate(&date);
    HallOfFame_AddEntry(hallOfFame, party, &date);
    SaveData_SaveHallOfFame(fieldSystem->saveData, hallOfFame);
    Heap_Free(hallOfFame);
}

BOOL FieldTask_DoClearGameSequence(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    ClearGameStruct *clearGameStruct = FieldTask_GetEnv(task);
    int *state = FieldTask_GetState(task);
    HallOfFameDisplayData *displayData = &clearGameStruct->displayData;

    switch (*state) {
    case 0:
        FieldTask_StartHallOfFame(fieldSystem, displayData);
        (*state)++;
        break;
    case 1:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_FIELD1, HEAP_SIZE_FIELD1);
            sub_02052F28(fieldSystem, clearGameStruct);
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 8, 1, HEAP_ID_FIELD3);
            (*state)++;
        }
        break;
    case 2:
        if (IsScreenFadeDone()) {
            if (SaveData_OverwriteCheck(fieldSystem->saveData) == FALSE) {
                sub_02052FA8(fieldSystem, clearGameStruct);
                (*state)++;
            } else {
                (*state) = 7;
            }
        }
        break;
    case 3:
        if (ClearGame_FieldMessageFinishedPrinting(clearGameStruct)) {
            (*state)++;
        }
        break;
    case 4: {
        int saveResult;

        Party_HealAllMembers(SaveData_GetParty(fieldSystem->saveData));
        SaveData_SetFullSaveRequired();
        saveResult = SaveData_Save(fieldSystem->saveData);
        ClearGame_AddHallOfFameEntry(fieldSystem, clearGameStruct->gameCompleted);
        ClearGame_FreeStringDestroyDialClearWindow(clearGameStruct);
        sub_02053028(fieldSystem, clearGameStruct, saveResult);
        (*state)++;
    } break;
    case 5:
        if (ClearGame_FieldMessageFinishedPrinting(clearGameStruct)) {
            Sound_PlayEffect(SEQ_SE_DP_SAVE_sseq);
            clearGameStruct->delay = 18;
            (*state)++;
        }
        break;
    case 6:
        if (clearGameStruct->delay) {
            clearGameStruct->delay--;
        } else {
            (*state)++;
        }
        break;
    case 7:
        StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 8, 1, HEAP_ID_FIELD3);
        (*state)++;
        break;
    case 8:
        if (IsScreenFadeDone()) {
            ClearGame_FreeStringRemoveWindowFreeTilemapBuffer(fieldSystem, clearGameStruct);
            FieldSystem_StartEndCredits(fieldSystem, &(clearGameStruct->playerInfo));
            (*state)++;
        }
        break;
    case 9:
        if (!FieldSystem_IsRunningApplication(fieldSystem)) {
            Heap_Free(clearGameStruct);
            Heap_Destroy(HEAP_ID_FIELD1);
            OS_ResetSystem(RESET_CLEAN);
            return TRUE;
        }
        break;
    }

    return FALSE;
}

void ClearGame(FieldTask *task);

void sub_02052F28(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);

void sub_02052FA8(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);

BOOL ClearGame_FieldMessageFinishedPrinting(ClearGameStruct *clearGameStruct);

void ClearGame_FreeStringDestroyDialClearWindow(ClearGameStruct *clearGameStruct);

void sub_02053028(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct, int saveResult);

void ClearGame_FreeStringRemoveWindowFreeTilemapBuffer(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
