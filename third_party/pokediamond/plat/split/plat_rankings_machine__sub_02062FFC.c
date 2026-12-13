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

void RankingsMachine_FreeSprites(RankingsMachineManager *machineMan)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (machineMan->managedSprites[i] != NULL) {
            Sprite_DeleteAndFreeResources(machineMan->managedSprites[i]);
        }
    }

    SpriteResourceManager_Cleanup(&machineMan->spriteManager);
}

void RankingsMachine_ShowRecordsList(RankingsMachineManager *machineMan, u16 startListPos, u16 startCursorPos)
{
    int i, listEntriesCount;

    listEntriesCount = machineMan->statCount + 1;
    machineMan->stringList = StringList_New(listEntriesCount, machineMan->heapID);

    Window_Add(machineMan->bgConfig, &machineMan->listWindow, 1, 4, 1, 24, listEntriesCount * 2, 13, 1);
    Window_FillTilemap(&machineMan->listWindow, PIXEL_FILL(15));

    for (i = 0; i < machineMan->statCount; i++) {
        StringList_AddFromString(machineMan->stringList, machineMan->text.titles[i], i);
    }

    StringList_AddFromString(machineMan->stringList, machineMan->text.exit, 0xFFFF);

    MI_CpuCopy8((void *)&sRankingsMachineListMenuTemplate, (void *)&(machineMan->listMenuTemplate), sizeof(ListMenuTemplate));

    machineMan->listMenuTemplate.window = &(machineMan->listWindow);
    machineMan->listMenuTemplate.choices = machineMan->stringList;
    machineMan->listMenuTemplate.parent = (void *)machineMan;
    machineMan->listMenuTemplate.count = listEntriesCount;
    machineMan->listMenuTemplate.yOffset = 0;
    machineMan->listMenuTemplate.cursorCallback = RankingsMachine_SetCursorPos;
    machineMan->listMenuTemplate.printCallback = NULL;
    machineMan->listMenu = ListMenu_New(&(machineMan->listMenuTemplate), startListPos, startCursorPos, machineMan->heapID);

    Window_DrawStandardFrame(&machineMan->listWindow, 0, BASE_TILE_STANDARD_WINDOW_FRAME, 11);
    Window_DrawMessageBoxWithScrollCursor(&machineMan->msgBoxWindow, 1, BASE_TILE_SCROLLING_MESSAGE_BOX, 10);
    Window_FillTilemap(&machineMan->msgBoxWindow, PIXEL_FILL(15));
    Text_AddPrinterWithParamsAndColor(&machineMan->msgBoxWindow, FONT_MESSAGE, machineMan->text.whichRecord, 0, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 15), NULL);
    ManagedSprite_SetDrawFlag(machineMan->managedSprites[MANAGED_SPRITE_CURSOR], TRUE);
    Bg_ScheduleTilemapTransfer(machineMan->bgConfig, BG_LAYER_MAIN_3);
}

void RankingsMachine_RemoveRecordsList(RankingsMachineManager *machineMan)
{
    ListMenu_Free(machineMan->listMenu, &(machineMan->startListPos), &(machineMan->startCursorPos));
    StringList_Free(machineMan->stringList);
    Window_ClearAndCopyToVRAM(&(machineMan->listWindow));
    Window_EraseStandardFrame(&(machineMan->listWindow), 0);
    Window_Remove(&(machineMan->listWindow));
    ManagedSprite_SetDrawFlag(machineMan->managedSprites[MANAGED_SPRITE_CURSOR], FALSE);
    Bg_ScheduleTilemapTransfer(machineMan->bgConfig, BG_LAYER_MAIN_3);
}

void RankingsMachine_SetCursorPos(ListMenu *listMenu, u32 unused, u8 mute);

void RankingsMachine_PrintDeleteInstruction(RankingsMachineManager *machineMan);

void RankingsMachine_PrepareForDeletingRecord(RankingsMachineManager *machineMan);

void RankingsMachine_PrintRecordExplanation(RankingsMachineManager *machineMan);

void RankingsMachine_PrintRecordRankings(RankingsMachineManager *machineMan, BOOL showDeleteScreen);

void RankingsMachine_ShowRankingList(RankingsMachineManager *machineMan, u16 cursorPos);

void RankingsMachine_RemoveRankingList(RankingsMachineManager *machineMan);

BOOL RankingsMachine_Show(FieldTask *task);

void RankingsMachine_InitFieldTask(FieldTask *task, u16 machineID);
