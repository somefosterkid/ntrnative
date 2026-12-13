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

void RecordsEnv_Init(void *dest, UndergroundRecord *undergroundRecord, SaveData *saveData);

void RecordsEnv_Free(void);

void UndergroundRecords_ForceExitTrainerCase(void);

void UndergroundRecords_Dummy(void);

int RecordsEnv_Size(void);

extern GetRecordEntryFunc sGetRecordEntryFuncs[14];

void UndergroundRecords_DrawTrainerCase(Window *window, MessageLoader *loader, TrainerInfo *trainerInfo, const UndergroundRecord *undergroundRecord);

void UndergroundRecords_ExitTrainerCase(SysTask *sysTask, void *data);

void UndergroundRecords_TrainerCaseTask(SysTask *sysTask, void *data);

void UndergroundRecords_ShowTrainerCase(BgConfig *bgConfig, TrainerInfo *trainerInfo, ExitRecordScreenCallback exitCallback, void *exitCallbackArg, BOOL isCurrentTrainer);

void UndergroundRecords_SendRecord(int targetNetID);

void UndergroundRecords_RetrieveTrainerScore(void);

void UndergroundRecords_SendRecordServer(int unused0, int size, void *data, void *unused3);

void UndergroundRecords_ProcessLinkRecord(int unused0, int size, void *data, void *unused3);

BOOL UndergroundRecords_IsLinkRecordReceived(void);

void UndergroundRecords_ClearLinkRecordReceived(void);

void UndergroundRecords_ResumeFieldSystem(int unused);

void UndergroundRecords_PrintEntryForDecoration(UndergroundRecord *undergroundRecord, int bankEntry);

void UndergroundRecords_DrawCheckFlagsScreen(Window *window, MessageLoader *loader, TrainerInfo *trainerInfo, const UndergroundRecord *undergroundRecord, const Underground *underground)
{
    StringTemplate *template = StringTemplate_Default(HEAP_ID_FIELD1);
    String *string = String_Init(40, HEAP_ID_FIELD1);
    String *formattedString = String_Init(40, HEAP_ID_FIELD1);

    StringTemplate_SetPlayerName(template, 1, trainerInfo);
    MessageLoader_GetString(loader, UndergroundPC_Text_PlayersBase, string);
    StringTemplate_Format(template, formattedString, string);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, formattedString, ENTRIES_BASE_X, 1, TEXT_SPEED_NO_TRANSFER, NULL);

    MessageLoader_GetString(loader, UndergroundPC_Text_FlagsObtained, string);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X, 1 + FLAGS_SCREEN_LINE_HEIGHT, TEXT_SPEED_NO_TRANSFER, NULL);

    StringTemplate_SetNumber(template, 6, UndergroundRecord_GetCapturedFlagCount(undergroundRecord), 6, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    MessageLoader_GetString(loader, UndergroundPC_Text_FlagsObtainedTemplate, string);
    StringTemplate_Format(template, formattedString, string);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, formattedString, ENTRIES_BASE_X + FLAGS_SCREEN_NUM_X_OFFSET, 1 + FLAGS_SCREEN_LINE_HEIGHT, TEXT_SPEED_NO_TRANSFER, NULL);

    MessageLoader_GetString(loader, UndergroundPC_Text_MostRecentFlag, string);
    Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X, 1 + FLAGS_SCREEN_LINE_HEIGHT * 3, TEXT_SPEED_NO_TRANSFER, NULL);

    for (int i = 0; i < MAX_CAPTURED_FLAG_RECORDS; i++) {
        TrainerInfo *flagOwnerInfo = Underground_GetRegisteredFlagOwnerInfo(underground, HEAP_ID_FIELD1, i);

        if (flagOwnerInfo) {
            StringTemplate_SetPlayerName(template, 0, flagOwnerInfo);
            MessageLoader_GetString(loader, UndergroundPC_Text_PlayersFlag, string);
            StringTemplate_Format(template, formattedString, string);
            Text_AddPrinterWithParams(window, FONT_SYSTEM, formattedString, ENTRIES_BASE_X, 1 + FLAGS_SCREEN_LINE_HEIGHT * (4 + i), TEXT_SPEED_NO_TRANSFER, NULL);

            StringTemplate_SetNumber(template, 5, TrainerInfo_ID_LowHalf(flagOwnerInfo), 5, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
            MessageLoader_GetString(loader, UndergroundPC_Text_IDTemplate, string);
            StringTemplate_Format(template, formattedString, string);

            Text_AddPrinterWithParams(window, FONT_SYSTEM, formattedString, ENTRIES_BASE_X + FLAGS_SCREEN_NUM_X_OFFSET, 1 + FLAGS_SCREEN_LINE_HEIGHT * (4 + i), TEXT_SPEED_NO_TRANSFER, NULL);
            Heap_Free(flagOwnerInfo);
        } else {
            MessageLoader_GetString(loader, UndergroundPC_Text_Blank, string);
            Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X, 1 + FLAGS_SCREEN_LINE_HEIGHT * (4 + i), TEXT_SPEED_NO_TRANSFER, NULL);
            MessageLoader_GetString(loader, UndergroundPC_Text_IDBlank, string);
            Text_AddPrinterWithParams(window, FONT_SYSTEM, string, ENTRIES_BASE_X + FLAGS_SCREEN_NUM_X_OFFSET, 1 + FLAGS_SCREEN_LINE_HEIGHT * (4 + i), TEXT_SPEED_NO_TRANSFER, NULL);
        }
    }

    String_Free(string);
    String_Free(formattedString);
    StringTemplate_Free(template);
}

RecordScreenContext *UndergroundRecords_ShowCheckFlagsScreen(BgConfig *bgConfig, TrainerInfo *trainerInfo, Underground *underground, ExitRecordScreenCallback exitCallback, void *exitCallbackArg);

void UndergroundRecords_ExitCheckFlagsScreen(RecordScreenContext *ctx);
