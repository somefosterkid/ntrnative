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

static void sub_02052F28(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
static void sub_02052FA8(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
void sub_02053028(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct, int saveResult);
static void ClearGame_FreeStringDestroyDialClearWindow(ClearGameStruct *clearGameStruct);
static void ClearGame_FreeStringRemoveWindowFreeTilemapBuffer(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
static BOOL ClearGame_FieldMessageFinishedPrinting(ClearGameStruct *clearGameStruct);

void ClearGame_AddHallOfFameEntry(FieldSystem *fieldSystem, BOOL gameCompleted);

BOOL FieldTask_DoClearGameSequence(FieldTask *task);

void ClearGame(FieldTask *task);

void sub_02052F28(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);

void sub_02052FA8(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);

BOOL ClearGame_FieldMessageFinishedPrinting(ClearGameStruct *clearGameStruct);

void ClearGame_FreeStringDestroyDialClearWindow(ClearGameStruct *clearGameStruct);

void sub_02053028(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct, int saveResult)
{
    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0xc7, HEAP_ID_FIELD1);

    if (saveResult == SAVE_RESULT_OK) {
        StringTemplate *strTemplate = StringTemplate_Default(HEAP_ID_FIELD1);
        StringTemplate_SetPlayerName(strTemplate, 0, SaveData_GetTrainerInfo(fieldSystem->saveData));
        clearGameStruct->string = MessageUtil_ExpandedString(strTemplate, msgLoader, CommonStrings_Text_PlayerSavedTheGame, HEAP_ID_FIELD1);
        StringTemplate_Free(strTemplate);
    } else {
        clearGameStruct->string = MessageLoader_GetNewString(msgLoader, CommonStrings_Text_SaveError);
    }

    MessageLoader_Free(msgLoader);
    clearGameStruct->printerID = FieldMessage_Print(&clearGameStruct->window, clearGameStruct->string, SaveData_GetOptions(fieldSystem->saveData), 1);
}

void ClearGame_FreeStringRemoveWindowFreeTilemapBuffer(FieldSystem *fieldSystem, ClearGameStruct *clearGameStruct);
