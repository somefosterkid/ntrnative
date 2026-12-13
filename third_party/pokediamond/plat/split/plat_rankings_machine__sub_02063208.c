#include "rankings_machine.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "constants/scrcmd.h"

#include "field/field_system.h"
#include "overlay005/sprite_resource_manager.h"

#include "bg_window.h"
#include "field_task.h"
#include "font.h"
#include "game_options.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "rankings.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/rankings_machine.h"

#define PLAYERID_OWN 0xFF

#define VALUE_STRINGS_COUNT               7
#define MAX_RECORDS_PER_MACHINE           6
#define DELETE_INSTRUCTIONS_STRINGS_COUNT 3

#define MANAGED_SPRITE_CURSOR        0
#define MANAGED_SPRITE_DELETE_WINDOW 1

#define RANKINGS_WINDOW_WIDTH     8
#define RANKINGS_WINDOW_HEIGHT    2
#define BASE_TILE_RANKINGS_WINDOW (BASE_TILE_STANDARD_WINDOW_FRAME - MESSAGE_WINDOW_TILE_COUNT - YES_NO_MENU_TILE_COUNT - RANKINGS_WINDOW_WIDTH * RANKINGS_WINDOW_HEIGHT)

typedef struct RankingsMachineText {
    MessageLoader *msgLoader;
    StringTemplate *strTemplate;
    String *strBuffer;
    String *exit;
    String *whichRecord;
    String *deleteRecord;
    String *recordEntryInfo;
    String *values[VALUE_STRINGS_COUNT];
    String *titles[MAX_RECORDS_PER_MACHINE];
    String *explanations[MAX_RECORDS_PER_MACHINE];
    String *deleteInstructions[DELETE_INSTRUCTIONS_STRINGS_COUNT];
} RankingsMachineText;

typedef struct MachineRankingInfo {
    RankingPlayerInfo *playerInfo;
    u16 exists;
    u8 playerID;
} MachineRankingInfo;

typedef struct MachineRankings {
    int rankingsCount;
    MachineRankingInfo rankingsInfo[7];
} MachineRankings;

typedef struct RecordPrintingData {
    u32 maxScore;
    u16 maxDigits;
    u16 valueString;
} RecordPrintingData;

typedef struct RankingsMachineManager {
    enum HeapID heapID;
    int *unused_04;
    int unused_08;
    int deleteState;
    u16 bgMain0Priority;
    u16 bgMain1Priority;
    u16 unused_14;
    u8 category;
    u8 mode;
    u8 statCount;
    u8 firstStat;
    u16 textDelay;
    u16 frame;
    u8 printerID;
    u8 selectedRecordID;
    u8 unused_20;
    u8 lastRankingID;
    u16 startListPos;
    u16 startCursorPos;
    u16 unused_26;
    u16 cursorPos;
    RankingsMachineText text;
    ListMenuTemplate listMenuTemplate;
    ListMenu *listMenu;
    StringList *stringList;
    Menu *menu;
    FieldSystem *fieldSystem;
    BgConfig *bgConfig;
    Window listWindow;
    Window msgBoxWindow;
    Window rankingsWindow;
    Window unused_104[3];
    SpriteResourceManager spriteManager;
    ManagedSprite *managedSprites[2];
    Rankings *rankings;
    RecordPlayersInfo *recordsPlayersInfo[MAX_RECORDS_PER_MACHINE + 1];
    MachineRankings *machineRankings;
    MachineRankingInfo *rankingToDelete;
    u8 rankingIDs[MAX_RANKINGS_ENTRIES];
} RankingsMachineManager;

typedef struct RankingsMachine {
    int state;
    u16 id;
    RankingsMachineManager *manager;
} RankingsMachine;

void RankingsMachine_NewRankings(RankingsMachineManager *machineMan, SaveData *saveData);
void RankingsMachine_FreeRankings(RankingsMachineManager *machineMan);
void RankingsMachine_InitStrings(RankingsMachineManager *machineMan);
void RankingsMachine_FreeStrings(RankingsMachineManager *machineMan);
void RankingsMachine_InitBg(RankingsMachineManager *machineMan);
void RankingsMachine_FreeBg(RankingsMachineManager *machineMan);
void RankingsMachine_InitSprites(RankingsMachineManager *machineMan);
void RankingsMachine_FreeSprites(RankingsMachineManager *machineMan);
void RankingsMachine_ShowRecordsList(RankingsMachineManager *machineMan, u16 startListPos, u16 startCursorPos);
void RankingsMachine_RemoveRecordsList(RankingsMachineManager *machineMan);
void RankingsMachine_SetCursorPos(ListMenu *listMenu, u32 unused, u8 mute);
void RankingsMachine_PrintDeleteInstruction(RankingsMachineManager *machineMan);
void RankingsMachine_PrepareForDeletingRecord(RankingsMachineManager *machineMan);
void RankingsMachine_PrintRecordExplanation(RankingsMachineManager *machineMan);
void RankingsMachine_PrintRecordRankings(RankingsMachineManager *machineMan, BOOL showDeleteScreen);
void RankingsMachine_ShowRankingList(RankingsMachineManager *machineMan, u16 cursorPos);
void RankingsMachine_RemoveRankingList(RankingsMachineManager *machineMan);

enum RankingsMachineState {
    STATE_INIT_MANAGER,
    STATE_INIT,
    STATE_PRINT_RECORD_TITLES,
    STATE_HANDLE_RECORDS_LIST_INPUT,
    STATE_SHOW_RANKINGS_LIST,
    STATE_HANDLE_RANKINGS_LIST_INPUT,
    STATE_HANDLE_DELETE_RANKINGS_INPUT,
    STATE_ASK_DELETE_RANKING,
    STATE_CANT_DELETE_OWN_RANKING,
    STATE_UNUSED,
    STATE_FREE,
    STATE_FREE_MANAGER,
    STATE_FREE_MACHINE,
};

extern const ListMenuTemplate sRankingsMachineListMenuTemplate;

extern const RecordPrintingData sPrintingDataBattleRecords[6];

extern const RecordPrintingData sPrintingDataPokemonRecords[4];

extern const RecordPrintingData sPrintingDataContestRecords[3];

extern const RecordPrintingData *const sRecordsPrintingData[3];

int RankingsMachine_InitManager(RankingsMachine *rankingsMachine, FieldSystem *fieldSystem, u16 machineID);

int RankingsMachine_FreeManager(RankingsMachine *rankingsMachine);

int RankingsMachine_Init(RankingsMachineManager *machineMan, SaveData *saveData);

int RankingsMachine_Free(RankingsMachineManager *machineMan);

int RankingsMachine_StateShowRecordsList(RankingsMachineManager *machineMan);

int RankingsMachine_HandleRecordsListInput(RankingsMachineManager *machineMan);

int RankingsMachine_StateShowRankingList(RankingsMachineManager *machineMan);

int RankingsMachine_HandleRankingListInput(RankingsMachineManager *machineMan);

int RankingsMachine_HandleDeleteRankingInput(RankingsMachineManager *machineMan);

void RankingsMachine_MakeYesNoMenu(RankingsMachineManager *machineMan);

int RankingsMachine_AskDeleteRanking(RankingsMachineManager *machineMan);

int RankingsMachine_CantDeleteOwnRanking(RankingsMachineManager *machineMan);

void RankingsMachine_NewRankings(RankingsMachineManager *machineMan, SaveData *saveData);

void RankingsMachine_FreeRankings(RankingsMachineManager *machineMan);

void RankingsMachine_InitStrings(RankingsMachineManager *machineMan);

void RankingsMachine_FreeStrings(RankingsMachineManager *machineMan);

void RankingsMachine_InitBg(RankingsMachineManager *machineMan);

void RankingsMachine_FreeBg(RankingsMachineManager *machineMan);

void RankingsMachine_InitSprites(RankingsMachineManager *machineMan);

void RankingsMachine_FreeSprites(RankingsMachineManager *machineMan);

void RankingsMachine_ShowRecordsList(RankingsMachineManager *machineMan, u16 startListPos, u16 startCursorPos);

void RankingsMachine_RemoveRecordsList(RankingsMachineManager *machineMan);

void RankingsMachine_SetCursorPos(ListMenu *listMenu, u32 unused, u8 mute);

void RankingsMachine_PrintDeleteInstruction(RankingsMachineManager *machineMan)
{
    Window_FillTilemap(&machineMan->msgBoxWindow, PIXEL_FILL(15));
    Text_AddPrinterWithParamsAndColor(&machineMan->msgBoxWindow, FONT_MESSAGE, machineMan->text.deleteInstructions[0], 0, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 15), NULL);
}

void RankingsMachine_PrepareForDeletingRecord(RankingsMachineManager *machineMan)
{
    RankingsMachine_PrintDeleteInstruction(machineMan);
    ManagedSprite_SetPositionXY(machineMan->managedSprites[MANAGED_SPRITE_CURSOR], 126, 16 + machineMan->cursorPos * 16);
    ManagedSprite_SetDrawFlag(machineMan->managedSprites[MANAGED_SPRITE_CURSOR], TRUE);
}

void RankingsMachine_PrintRecordExplanation(RankingsMachineManager *machineMan)
{
    Window_FillTilemap(&machineMan->msgBoxWindow, PIXEL_FILL(15));
    Text_AddPrinterWithParamsAndColor(&machineMan->msgBoxWindow, FONT_MESSAGE, machineMan->text.explanations[machineMan->selectedRecordID], 0, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 15), NULL);
    ManagedSprite_SetDrawFlag(machineMan->managedSprites[MANAGED_SPRITE_CURSOR], FALSE);
}

void RankingsMachine_PrintRecordRankings(RankingsMachineManager *machineMan, BOOL showDeleteScreen)
{
    int i, unused, rank, rankingID, recordValue, prevRecordValue;
    MachineRankings *machineRankings;
    const RecordPrintingData *printingData;

    machineRankings = &(machineMan->machineRankings[machineMan->selectedRecordID]);
    printingData = &(sRecordsPrintingData[machineMan->category][machineMan->selectedRecordID]);

    Window_FillTilemap(&machineMan->listWindow, PIXEL_FILL(15));

    unused = machineRankings->rankingsCount;
    rank = 1;
    rankingID = 0;
    prevRecordValue = 0;

    for (i = 0; i < machineRankings->rankingsCount; i++) {
        if (!machineRankings->rankingsInfo[i].exists) {
            continue;
        }

        recordValue = machineRankings->rankingsInfo[i].playerInfo->recordValue;

        if (recordValue > printingData->maxScore) {
            recordValue = printingData->maxScore;
        }

        if (recordValue < prevRecordValue) {
            ++rank;
        }

        StringTemplate_SetNumber(machineMan->text.strTemplate, 0, rank, 1, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        StringTemplate_SetString(machineMan->text.strTemplate, 1, machineRankings->rankingsInfo[i].playerInfo->playerName, 2, 1, GAME_LANGUAGE);
        StringTemplate_Format(machineMan->text.strTemplate, machineMan->text.strBuffer, machineMan->text.recordEntryInfo);
        Text_AddPrinterWithParamsAndColor(&machineMan->listWindow, FONT_SYSTEM, machineMan->text.strBuffer, 8, rankingID * 16, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 15), NULL);
        StringTemplate_SetNumber(machineMan->text.strTemplate, 0, recordValue, printingData->maxDigits, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        StringTemplate_Format(machineMan->text.strTemplate, machineMan->text.strBuffer, machineMan->text.values[printingData->valueString - 15]);
        Text_AddPrinterWithParamsAndColor(&machineMan->listWindow, FONT_SYSTEM, machineMan->text.strBuffer, (24 * 8) - Font_CalcStringWidth(FONT_SYSTEM, machineMan->text.strBuffer, 0) - 8, rankingID * 16, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 15), NULL);

        machineMan->rankingIDs[rankingID] = i;
        prevRecordValue = recordValue;

        if (++rankingID >= MAX_RANKINGS_ENTRIES) {
            break;
        }
    }

    Window_CopyToVRAM(&machineMan->listWindow);

    machineMan->lastRankingID = rankingID;

    if (machineMan->cursorPos > 0 && machineMan->cursorPos >= machineMan->lastRankingID) {
        machineMan->cursorPos--;
    }

    if (showDeleteScreen) {
        RankingsMachine_PrepareForDeletingRecord(machineMan);
    } else {
        RankingsMachine_PrintRecordExplanation(machineMan);
    }
}

void RankingsMachine_ShowRankingList(RankingsMachineManager *machineMan, u16 cursorPos)
{
    Window_Add(machineMan->bgConfig, &machineMan->listWindow, BG_LAYER_MAIN_1, 4, 1, 24, 12, 13, 1);
    Window_DrawStandardFrame(&machineMan->listWindow, 1, BASE_TILE_STANDARD_WINDOW_FRAME, 11);
    RankingsMachine_PrintRecordRankings(machineMan, FALSE);
    ManagedSprite_SetDrawFlag(machineMan->managedSprites[MANAGED_SPRITE_DELETE_WINDOW], TRUE);
    Window_Add(machineMan->bgConfig, &machineMan->rankingsWindow, BG_LAYER_MAIN_3, 8, 14, 8, 2, 13, BASE_TILE_RANKINGS_WINDOW);
    Window_FillTilemap(&machineMan->rankingsWindow, PIXEL_FILL(0));
    Text_AddPrinterWithParamsAndColor(&machineMan->rankingsWindow, FONT_SYSTEM, machineMan->text.deleteRecord, 0, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);
    Bg_ScheduleTilemapTransfer(machineMan->bgConfig, BG_LAYER_MAIN_3);
}

void RankingsMachine_RemoveRankingList(RankingsMachineManager *machineMan)
{
    Window_ClearAndCopyToVRAM(&machineMan->listWindow);
    Window_EraseStandardFrame(&machineMan->listWindow, 0);
    Window_Remove(&machineMan->listWindow);
    Window_ClearAndCopyToVRAM(&machineMan->rankingsWindow);
    Window_Remove(&machineMan->rankingsWindow);
    ManagedSprite_SetDrawFlag(machineMan->managedSprites[MANAGED_SPRITE_CURSOR], FALSE);
    ManagedSprite_SetDrawFlag(machineMan->managedSprites[MANAGED_SPRITE_DELETE_WINDOW], FALSE);
}

BOOL RankingsMachine_Show(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    RankingsMachine *rankingsMachine = FieldTask_GetEnv(task);
    RankingsMachineManager *machineMan = rankingsMachine->manager;

    switch (rankingsMachine->state) {
    case STATE_INIT_MANAGER:
        rankingsMachine->state = RankingsMachine_InitManager(rankingsMachine, fieldSystem, rankingsMachine->id);
        break;
    case STATE_INIT:
        rankingsMachine->state = RankingsMachine_Init(rankingsMachine->manager, fieldSystem->saveData);
        break;
    case STATE_PRINT_RECORD_TITLES:
        rankingsMachine->state = RankingsMachine_StateShowRecordsList(rankingsMachine->manager);
        SpriteList_Update(rankingsMachine->manager->spriteManager.spriteList);
        break;
    case STATE_HANDLE_RECORDS_LIST_INPUT:
        rankingsMachine->state = RankingsMachine_HandleRecordsListInput(rankingsMachine->manager);
        SpriteList_Update(rankingsMachine->manager->spriteManager.spriteList);
        break;
    case STATE_SHOW_RANKINGS_LIST:
        rankingsMachine->state = RankingsMachine_StateShowRankingList(rankingsMachine->manager);
        SpriteList_Update(rankingsMachine->manager->spriteManager.spriteList);
        break;
    case STATE_HANDLE_RANKINGS_LIST_INPUT:
        rankingsMachine->state = RankingsMachine_HandleRankingListInput(rankingsMachine->manager);
        SpriteList_Update(rankingsMachine->manager->spriteManager.spriteList);
        break;
    case STATE_HANDLE_DELETE_RANKINGS_INPUT:
        rankingsMachine->state = RankingsMachine_HandleDeleteRankingInput(rankingsMachine->manager);
        SpriteList_Update(rankingsMachine->manager->spriteManager.spriteList);
        break;
    case STATE_ASK_DELETE_RANKING:
        rankingsMachine->state = RankingsMachine_AskDeleteRanking(rankingsMachine->manager);
        SpriteList_Update(rankingsMachine->manager->spriteManager.spriteList);
        break;
    case STATE_CANT_DELETE_OWN_RANKING:
        rankingsMachine->state = RankingsMachine_CantDeleteOwnRanking(machineMan);
        SpriteList_Update(rankingsMachine->manager->spriteManager.spriteList);
        break;
    case STATE_UNUSED:
        if (!(JOY_NEW(PAD_BUTTON_A))) {
            return FALSE;
        }

        rankingsMachine->state = STATE_FREE;
        break;
    case STATE_FREE:
        rankingsMachine->state = RankingsMachine_Free(rankingsMachine->manager);
        break;
    case STATE_FREE_MANAGER:
        rankingsMachine->state = RankingsMachine_FreeManager(rankingsMachine);
        break;
    case STATE_FREE_MACHINE:
        Heap_Free(rankingsMachine);
        return TRUE;
    }

    return FALSE;
}

void RankingsMachine_InitFieldTask(FieldTask *task, u16 machineID)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    RankingsMachine *rankingsMachine = Heap_Alloc(HEAP_ID_FIELD2, sizeof(RankingsMachine));

    rankingsMachine->state = STATE_INIT_MANAGER;
    rankingsMachine->id = machineID;
    rankingsMachine->manager = NULL;

    FieldTask_InitCall(fieldSystem->task, RankingsMachine_Show, rankingsMachine);
}
