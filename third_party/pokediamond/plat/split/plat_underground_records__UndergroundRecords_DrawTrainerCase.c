#include "pch/global_pch.h"
#include "underground/records.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "constants/heap.h"

#include "underground/manager.h"
#include "underground/text_printer.h"

#include "bg_window.h"
#include "comm_player_manager.h"
#include "communication_system.h"
#include "game_records.h"
#include "heap.h"
#include "list_menu.h"
#include "message.h"
#include "render_window.h"
#include "savedata.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "underground.h"

#include "res/text/bank/underground_pc.h"
#include "res/text/bank/underground_records.h"

typedef int (*GetRecordEntryFunc)(const UndergroundRecord *);

typedef struct RecordsEnv {
    RecordScreenContext *trainerCaseCtx;
    SysTask *trainerCaseTask;
    SaveData *saveData;
    UndergroundRecord *record;
    UndergroundRecord *linkRecord;
    MATHRandContext32 dummy;
    u8 linkRecordReceived;
} RecordsEnv;

typedef struct RecordBuffer {
    u8 netID;
    u8 undergroundRecord[sizeof(UndergroundRecord)];
} RecordBuffer;

#define RECORD_ENTRY_MESSAGES_START UndergroundRecords_Text_Score

#define NUM_TRAINER_CASE_ENTRIES 7

#define DECORATION_MESSAGES_START UndergroundRecords_Text_SomethingWrittenTotalScore
#define DECORATION_MESSAGES_MAX   UndergroundRecords_Text_SomethingWrittenFlagsRegistered

#define ENTRIES_BASE_X            2
#define ENTRIES_BASE_Y            39
#define ID_X_OFFSET               130
#define NAME_RANK_X_OFFSET        55
#define FLAG_RANK_Y_OFFSET        17
#define TRAINER_CASE_LINE_HEIGHT  16
#define FLAGS_SCREEN_LINE_HEIGHT  17
#define TRAINER_CASE_NUM_X_OFFSET 146
#define FLAGS_SCREEN_NUM_X_OFFSET 100

extern RecordsEnv *recordsEnv;
void UndergroundRecords_ExitTrainerCase(SysTask *sysTask, void *data);


extern GetRecordEntryFunc sGetRecordEntryFuncs[14];

void UndergroundRecords_DrawTrainerCase(Window *window, MessageLoader *loader, TrainerInfo *trainerInfo, const UndergroundRecord *undergroundRecord)
{
    StringTemplate *template = StringTemplate_Default(HEAP_ID_FIELD1);
    String *string = String_Init(30, HEAP_ID_FIELD1);
    String *formattedString = String_Init(30, HEAP_ID_FIELD1);

    MessageLoader_GetString(loader, UndergroundRecords_Text_Name, string);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X, 1, TEXT_SPEED_NO_TRANSFER, NULL);

    MessageLoader_GetString(loader, UndergroundRecords_Text_BaseFlag, string);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X, FLAG_RANK_Y_OFFSET, TEXT_SPEED_NO_TRANSFER, NULL);

    MessageLoader_GetString(loader, UndergroundRecords_Text_Colon_Unused, string); // D/P only
    Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X + NAME_RANK_X_OFFSET, 1, TEXT_SPEED_NO_TRANSFER, NULL);

    MessageLoader_GetString(loader, UndergroundRecords_Text_ID, string);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X + ID_X_OFFSET, 1, TEXT_SPEED_NO_TRANSFER, NULL);

    MessageLoader_GetString(loader, UndergroundRecords_Text_Colon_Unused, string); // D/P only
    Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X + NAME_RANK_X_OFFSET, FLAG_RANK_Y_OFFSET, TEXT_SPEED_NO_TRANSFER, NULL);

    StringTemplate_SetNumber(template, 6, TrainerInfo_ID_LowHalf(trainerInfo), 5, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    MessageLoader_GetString(loader, UndergroundRecords_Text_IDTemplate, string);
    StringTemplate_Format(template, formattedString, string);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, formattedString, ENTRIES_BASE_X + TRAINER_CASE_NUM_X_OFFSET, 1, TEXT_SPEED_NO_TRANSFER, NULL);

    StringTemplate_SetPlayerName(template, 0, trainerInfo);
    MessageLoader_GetString(loader, UndergroundRecords_Text_NameTemplate, string);
    StringTemplate_Format(template, formattedString, string);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, formattedString, ENTRIES_BASE_X + NAME_RANK_X_OFFSET, 1, TEXT_SPEED_NO_TRANSFER, NULL);

    int i = UndergroundRecord_GetFlagRank(undergroundRecord);
    MessageLoader_GetString(loader, UndergroundRecords_Text_NormalFlag + i, string);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X + NAME_RANK_X_OFFSET, FLAG_RANK_Y_OFFSET, TEXT_SPEED_NO_TRANSFER, NULL);

    for (i = 0; i < NUM_TRAINER_CASE_ENTRIES; i++) {
        MessageLoader_GetString(loader, RECORD_ENTRY_MESSAGES_START + i, string);
        Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X, ENTRIES_BASE_Y + TRAINER_CASE_LINE_HEIGHT * i, TEXT_SPEED_NO_TRANSFER, NULL);
    }

    for (i = 0; i < NUM_TRAINER_CASE_ENTRIES; i++) {
        GetRecordEntryFunc getEntry = sGetRecordEntryFuncs[i];

        int entry = getEntry(undergroundRecord);
        StringTemplate_SetNumber(template, 6, entry, 6, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        MessageLoader_GetString(loader, UndergroundRecords_Text_EntryTemplate, string);
        StringTemplate_Format(template, formattedString, string);
        Text_AddPrinterWithParams(window, FONT_SYSTEM, formattedString, ENTRIES_BASE_X + TRAINER_CASE_NUM_X_OFFSET, ENTRIES_BASE_Y + TRAINER_CASE_LINE_HEIGHT * i, TEXT_SPEED_NO_TRANSFER, NULL);
    }

    String_Free(string);
    String_Free(formattedString);
    StringTemplate_Free(template);
}
