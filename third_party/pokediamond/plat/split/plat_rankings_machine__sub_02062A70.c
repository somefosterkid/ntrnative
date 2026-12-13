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

void RankingsMachine_NewRankings(RankingsMachineManager *machineMan, SaveData *saveData)
{
    int recordID, playerID, rankingID, addedOwnPlayerID;
    RecordPlayersInfo *playersInfo;

    machineMan->machineRankings = Heap_Alloc(machineMan->heapID, sizeof(MachineRankings) * machineMan->statCount);
    MI_CpuClear8(machineMan->machineRankings, sizeof(MachineRankings) * machineMan->statCount);
    machineMan->recordsPlayersInfo[0] = Rankings_GetCurrentPlayerInfo(saveData, machineMan->category, machineMan->heapID);

    for (recordID = 0; recordID < machineMan->statCount; recordID++) {
        machineMan->recordsPlayersInfo[recordID + 1] = Rankings_GetConnectedPlayersInfo(machineMan->rankings, (machineMan->mode * RANKING_STAT_MAX) + machineMan->firstStat + recordID, machineMan->heapID);

        playersInfo = machineMan->recordsPlayersInfo[recordID + 1];
        rankingID = 0;
        addedOwnPlayerID = FALSE;

        if (playersInfo->count == 0) {
            machineMan->machineRankings[recordID].rankingsInfo[0].playerInfo = &(machineMan->recordsPlayersInfo[0]->players[recordID]);
            machineMan->machineRankings[recordID].rankingsInfo[0].exists = TRUE;
            machineMan->machineRankings[recordID].rankingsInfo[0].playerID = PLAYERID_OWN;
            machineMan->machineRankings[recordID].rankingsCount = 1;
        } else {
            for (playerID = 0; playerID < playersInfo->count; playerID++) {
                if (addedOwnPlayerID == FALSE && machineMan->recordsPlayersInfo[0]->players[recordID].recordValue >= playersInfo->players[playerID].recordValue) {
                    machineMan->machineRankings[recordID].rankingsInfo[rankingID].playerInfo = &(machineMan->recordsPlayersInfo[0]->players[recordID]);
                    machineMan->machineRankings[recordID].rankingsInfo[rankingID].exists = TRUE;
                    machineMan->machineRankings[recordID].rankingsInfo[rankingID].playerID = PLAYERID_OWN;
                    ++rankingID;
                    machineMan->machineRankings[recordID].rankingsInfo[rankingID].playerInfo = &(playersInfo->players[playerID]);
                    machineMan->machineRankings[recordID].rankingsInfo[rankingID].exists = TRUE;
                    machineMan->machineRankings[recordID].rankingsInfo[rankingID].playerID = playerID;
                    addedOwnPlayerID = TRUE;
                } else {
                    machineMan->machineRankings[recordID].rankingsInfo[rankingID].playerInfo = &(playersInfo->players[playerID]);
                    machineMan->machineRankings[recordID].rankingsInfo[rankingID].exists = TRUE;
                    machineMan->machineRankings[recordID].rankingsInfo[rankingID].playerID = playerID;
                }

                ++rankingID;
            }

            if (!addedOwnPlayerID) {
                machineMan->machineRankings[recordID].rankingsInfo[rankingID].playerInfo = &(machineMan->recordsPlayersInfo[0]->players[recordID]);
                machineMan->machineRankings[recordID].rankingsInfo[rankingID].exists = TRUE;
                machineMan->machineRankings[recordID].rankingsInfo[rankingID].playerID = PLAYERID_OWN;
            }

            machineMan->machineRankings[recordID].rankingsCount = playersInfo->count + 1;
        }
    }
}

void RankingsMachine_FreeRankings(RankingsMachineManager *machineMan)
{
    int i;

    for (i = 0; i < machineMan->statCount + 1; i++) {
        RecordPlayersInfo_Free(machineMan->recordsPlayersInfo[i]);
    }

    Heap_Free(machineMan->machineRankings);
}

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

BOOL RankingsMachine_Show(FieldTask *task);

void RankingsMachine_InitFieldTask(FieldTask *task, u16 machineID);
