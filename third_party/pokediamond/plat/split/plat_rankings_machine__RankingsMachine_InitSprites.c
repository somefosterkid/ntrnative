#include "pch/global_pch.h"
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

void RankingsMachine_InitSprites(RankingsMachineManager *machineMan)
{
    int i;
    SpriteResourceCapacities capacities = {
        1, 1, 1, 1, 0, 0
    };
    static const SpriteTemplate spriteTemplates[] = {
        {
            .x = 126,
            .y = 16,
            .z = 0,
            .animIdx = 0,
            .priority = 0,
            .plttIdx = 1,
            .vramType = NNS_G2D_VRAM_TYPE_2DMAIN,
            .resources = {
                0x34D8,
                0x34D8,
                0x34D8,
                0x34D8,
                NULL,
                NULL,
            },
            .bgPriority = 1,
            .vramTransfer = FALSE,
        },
        {
            .x = 74,
            .y = 120,
            .z = 0,
            .animIdx = 1,
            .priority = 1,
            .plttIdx = 0,
            .vramType = NNS_G2D_VRAM_TYPE_2DMAIN,
            .resources = {
                0x34D8,
                0x34D8,
                0x34D8,
                0x34D8,
                NULL,
                NULL,
            },
            .bgPriority = 1,
            .vramTransfer = FALSE,
        },
    };

    SpriteResourceManager_SetCapacities(&machineMan->spriteManager, &capacities, 2, machineMan->heapID);

    SpriteResourceManager_AddPalette(&machineMan->spriteManager, NARC_INDEX_GRAPHIC__RANKING, 0, FALSE, 3, NNS_G2D_VRAM_TYPE_2DMAIN, 13528);
    SpriteResourceManager_AddCell(&machineMan->spriteManager, NARC_INDEX_GRAPHIC__RANKING, 2, FALSE, 13528);
    SpriteResourceManager_AddAnimation(&machineMan->spriteManager, NARC_INDEX_GRAPHIC__RANKING, 3, FALSE, 13528);
    SpriteResourceManager_AddTiles(&machineMan->spriteManager, NARC_INDEX_GRAPHIC__RANKING, 1, FALSE, NNS_G2D_VRAM_TYPE_2DMAIN, 13528);

    for (i = 0; i < 2; i++) {
        machineMan->managedSprites[i] = SpriteResourceManager_CreateManagedSprite(&machineMan->spriteManager, &spriteTemplates[i]);
    }

    ManagedSprite_SetDrawFlag(machineMan->managedSprites[MANAGED_SPRITE_DELETE_WINDOW], FALSE);
}
