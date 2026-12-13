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

void UndergroundRecords_DrawCheckFlagsScreen(Window *window, MessageLoader *loader, TrainerInfo *trainerInfo, const UndergroundRecord *undergroundRecord, const Underground *underground);

#define DP_TEXT_BANK_UNDERGROUND_PC 580 // Platinum: 639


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


RecordScreenContext *UndergroundRecords_ShowCheckFlagsScreen(BgConfig *bgConfig, TrainerInfo *trainerInfo, Underground *underground, ExitRecordScreenCallback exitCallback, void *exitCallbackArg)
{
    RecordScreenContext *ctx = Heap_Alloc(HEAP_ID_FIELD1, sizeof(RecordScreenContext));

    MI_CpuClear8(ctx, sizeof(RecordScreenContext));

    ctx->exitCallback = exitCallback;
    ctx->exitCallbackArg = exitCallbackArg;

    Window_Add(bgConfig, &ctx->window, BG_LAYER_MAIN_3, 4, 2, 24, 19, 13, 1);
    Window_DrawStandardFrame(&ctx->window, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);

    MessageLoader *loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_PC, HEAP_ID_FIELD1);
    Window_FillTilemap(&ctx->window, 15);

    UndergroundRecord *undergroundRecord = recordsEnv->record;
    UndergroundRecords_DrawCheckFlagsScreen(&ctx->window, loader, trainerInfo, undergroundRecord, underground);

    Sound_PlayEffect(SEQ_SE_DP_WIN_OPEN_sseq);
    Window_ScheduleCopyToVRAM(&ctx->window);
    MessageLoader_Free(loader);

    return ctx;
}
