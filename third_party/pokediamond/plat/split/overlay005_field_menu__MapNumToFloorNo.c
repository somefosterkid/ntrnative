#include "overlay005/field_menu.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "constants/fieldmap.h"
#include "constants/narc.h"
#include "constants/scrcmd.h"

#include "field/field_system.h"

#include "battle_tower_save.h"
#include "bg_window.h"
#include "coins.h"
#include "font.h"
#include "heap.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "render_window.h"
#include "save_player.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"

#include "res/text/bank/menu_entries.h"
#include "res/text/bank/unk_0543.h"

#define MENU_LOOPAROUND_MIN_OPTIONS 4
#define LIST_MENU_MAX_DISPLAY       8

#define CURRENT_FLOOR_WINDOW_HEIGHT 4
#define MONEY_WINDOW_WIDTH          10
#define MONEY_WINDOW_HEIGHT         4
#define COIN_BP_WINDOW_WIDTH        10
#define COIN_BP_WINDOW_HEIGHT       2
#define SHARD_COST_WINDOW_WIDTH     10
#define SHARD_COST_WINDOW_HEIGHT    16

#define CURSOR_MARGIN_SIZE 12

#define GLYPH_ROW_HEIGHT       16
#define GLYPH_ROW_TILES_HEIGHT ((GLYPH_ROW_HEIGHT + (TILE_WIDTH_PIXELS - 1)) / TILE_WIDTH_PIXELS)

void FieldMenuManager_Init(FieldSystem *fieldSystem, FieldMenuManager *menuManager, u8 anchorX, u8 anchorY, u8 initialCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, StringTemplate *stringTemplate, Window *parentWindow, MessageLoader *messageLoader);
void FieldMenuManager_SetupMultiColumnMenu(FieldMenuManager *menuManager, u8 columnsCount, u8 rowsCount);
void _FieldMenuManager_AddMenuEntry(FieldMenuManager *menuManager, u32 entryID, u32 index);
u32 CalcMenuWidth(FieldMenuManager *menuManager);
void FieldMenuManager_SetupSingleColumnMenu(FieldMenuManager *menuManager);
void MenuSysTaskCallback(SysTask *sysTask, void *param);
void _FieldMenuManager_ShowListMenuWithWidth(FieldMenuManager *menuManager, u32 windowWidth);
void _FieldMenuManager_AddListMenuEntry(FieldMenuManager *menuManager, u32 entryID, u32 altTextStringID, u32 entryIndex);
u32 CalcListMenuWidth(FieldMenuManager *menuManager);
void FieldMenuManager_InitListMenuTemplate(FieldMenuManager *menuManager);
void ListMenuPrintCallback(ListMenu *listMenu, u32 index, u8 yOffset);
void ListMenuCursorCallback(ListMenu *listMenu, u32 index, u8 onInit);
void ListMenuSysTaskCallback(SysTask *sysTask, void *param);
void FieldMenuManager_DeleteWithListMenu(FieldMenuManager *menuManager);
void FieldMenuManager_PrintListMenuAltText(FieldMenuManager *menuManager, u16 entryID, u32 printerDelay);
void FieldMenuManager_UpdateListMenuAltText(FieldMenuManager *menuManager);
void CurrentFloorWindowSystaskCallback(SysTask *param0, void *param1);
void FieldMenuManager_PrintString(FieldMenuManager *menuManager, u16 entryID, u8 xOffset, u8 yOffset);

static inline u32 PixelToTiles(u32 length)
{
    if ((length % TILE_WIDTH_PIXELS) == 0) {
        return length / TILE_WIDTH_PIXELS;
    } else {
        return (length / TILE_WIDTH_PIXELS) + 1;
    }
}

void FieldMenuManager_Init(FieldSystem *fieldSystem, FieldMenuManager *menuManager, u8 anchorX, u8 anchorY, u8 initialCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, StringTemplate *stringTemplate, Window *parentWindow, MessageLoader *messageLoader);

FieldMenuManager *FieldMenuManager_New(FieldSystem *fieldSystem, u8 anchorX, u8 anchorY, u8 initialCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, StringTemplate *stringTemplate, Window *parentWindow, MessageLoader *messageLoader);

void FieldMenuManager_AddMenuEntry(FieldMenuManager *menuManager, u32 entryID, u32 index);

void FieldMenuManager_ShowSingleColumnMenu(FieldMenuManager *menuManager);

void _FieldMenuManager_AddMenuEntry(FieldMenuManager *menuManager, u32 entryID, u32 index);

u32 CalcMenuWidth(FieldMenuManager *menuManager);

void FieldMenuManager_SetupSingleColumnMenu(FieldMenuManager *menuManager);

void MenuSysTaskCallback(SysTask *sysTask, void *param);

void FieldMenuManager_DeleteWithMenu(FieldMenuManager *menuManager);

FieldMenuManager *FieldMenuManager_New2(FieldSystem *fieldSystem, u8 anchorX, u8 anchorY, u8 initialCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, StringTemplate *stringTemplate, Window *parentWindow, MessageLoader *messageLoader);

void FieldMenuManager_AddListMenuEntry(FieldMenuManager *menuManager, u32 entryID, u32 altTextStringID, u32 entryIndex);

void FieldMenuManager_ShowListMenu(FieldMenuManager *menuManager);

void FieldMenuManager_ShowListMenuWithWidth(FieldMenuManager *menuManager, u16 windowWidth);

void _FieldMenuManager_ShowListMenuWithWidth(FieldMenuManager *menuManager, u32 windowWidth);

void FieldMenuManager_ShowListMenuWithCursorPosition(FieldMenuManager *menuManager, u16 *listOffsetPtr, u16 *cursorPosPtr);

void _FieldMenuManager_AddListMenuEntry(FieldMenuManager *menuManager, u32 entryID, u32 altTextStringID, u32 entryIndex);

u32 CalcListMenuWidth(FieldMenuManager *menuManager);

void FieldMenuManager_InitListMenuTemplate(FieldMenuManager *menuManager);

void ListMenuPrintCallback(ListMenu *listMenu, u32 index, u8 yOffset);

void ListMenuCursorCallback(ListMenu *listMenu, u32 index, u8 onInit);

void ListMenuSysTaskCallback(SysTask *sysTask, void *param);

void FieldMenuManager_DeleteWithListMenu(FieldMenuManager *menuManager);

void FieldMenuManager_PrintListMenuAltText(FieldMenuManager *menuManager, u16 entryID, u32 printerDelay);

void FieldMenuManager_UpdateListMenuAltText(FieldMenuManager *menuManager);

void FieldMenu_ShowCurrentFloorWindow(FieldSystem *fieldSystem, u8 tilemapLeft, u8 tilemapTop, u16 *selectedOptionPtr, StringTemplate *stringTemplate, u16 unused);

void FieldMenuManager_PrintString(FieldMenuManager *menuManager, u16 entryID, u8 xOffset, u8 yOffset);

void CurrentFloorWindowSystaskCallback(SysTask *sysTask, void *param);

// D/P map ids (pokediamond include/constants/maps.h)
#define DP_MAP_HEARTHOME_SOUTHEAST_HOUSE_1F 103
#define DP_MAP_HEARTHOME_SOUTHEAST_HOUSE_2F 104
#define DP_MAP_SUNYSHORE_VISTA_LIGHTHOUSE_OBSERVATION_DECK 164
#define DP_MAP_SUNYSHORE 150
#define DP_MAP_HEARTHOME_NORTHEAST_HOUSE_1F 112
#define DP_MAP_HEARTHOME_NORTHEAST_HOUSE_2F 113
#define DP_MAP_RESORT_AREA_RIBBON_SYNDICATE_1F 461
#define DP_MAP_RESORT_AREA_RIBBON_SYNDICATE_2F 462
#define DP_MAP_VEILSTONE_DEPARTMENT_STORE_1F 137
#define DP_MAP_VEILSTONE_DEPARTMENT_STORE_2F 138
#define DP_MAP_VEILSTONE_DEPARTMENT_STORE_3F 139
#define DP_MAP_VEILSTONE_DEPARTMENT_STORE_4F 140
#define DP_MAP_VEILSTONE_DEPARTMENT_STORE_5F 141
#define DP_MAP_JUBLIFE_TV_1F 11
#define DP_MAP_JUBLIFE_TV_2F 12
#define DP_MAP_JUBLIFE_TV_3F 13
#define DP_MAP_JUBLIFE_TV_4F 14

u16 MapNumToFloorNo(int location)
{
    u16 floorsAbove;

    switch (location) {
    case DP_MAP_HEARTHOME_SOUTHEAST_HOUSE_1F:
        floorsAbove = 1;
        break;
    case DP_MAP_HEARTHOME_SOUTHEAST_HOUSE_2F:
        floorsAbove = 0;
        break;
    case DP_MAP_SUNYSHORE_VISTA_LIGHTHOUSE_OBSERVATION_DECK:
        floorsAbove = 0;
        break;
    case DP_MAP_SUNYSHORE:
        floorsAbove = 1;
        break;
    case DP_MAP_HEARTHOME_NORTHEAST_HOUSE_1F:
        floorsAbove = 1;
        break;
    case DP_MAP_HEARTHOME_NORTHEAST_HOUSE_2F:
        floorsAbove = 0;
        break;
    case DP_MAP_RESORT_AREA_RIBBON_SYNDICATE_1F:
        floorsAbove = 1;
        break;
    case DP_MAP_RESORT_AREA_RIBBON_SYNDICATE_2F:
        floorsAbove = 0;
        break;
    case DP_MAP_VEILSTONE_DEPARTMENT_STORE_1F:
        floorsAbove = 4;
        break;
    case DP_MAP_VEILSTONE_DEPARTMENT_STORE_2F:
        floorsAbove = 3;
        break;
    case DP_MAP_VEILSTONE_DEPARTMENT_STORE_3F:
        floorsAbove = 2;
        break;
    case DP_MAP_VEILSTONE_DEPARTMENT_STORE_4F:
        floorsAbove = 1;
        break;
    case DP_MAP_VEILSTONE_DEPARTMENT_STORE_5F:
        floorsAbove = 0;
        break;
    case DP_MAP_JUBLIFE_TV_1F:
        floorsAbove = 3;
        break;
    case DP_MAP_JUBLIFE_TV_2F:
        floorsAbove = 2;
        break;
    case DP_MAP_JUBLIFE_TV_3F:
        floorsAbove = 1;
        break;
    case DP_MAP_JUBLIFE_TV_4F:
        floorsAbove = 0;
        break;
    default:
        floorsAbove = 1;
        break;
    }

    return floorsAbove;
}

void FieldMenuManager_ShowMultiColumnMenu(FieldMenuManager *menuManager, u8 columnsCount);

void FieldMenuManager_SetupMultiColumnMenu(FieldMenuManager *menuManager, u8 columnsCount, u8 rowsCount);

Window *FieldMenu_CreateMoneyWindow(FieldSystem *fieldSystem, u8 tilemapTop, u8 tilemapLeft);

void FieldMenu_DeleteMoneyWindow(Window *window);

void FieldMenu_PrintMoneyToWindow(FieldSystem *fieldSystem, Window *window);

Window *FieldMenu_DrawCoinWindow(FieldSystem *fieldSystem, u8 tilemapLeft, u8 tilemapTop);

void FieldMenu_DeleteSpecialCurrencyWindow(Window *window);

void FieldMenu_PrintCoinsToWindow(FieldSystem *fieldSystem, Window *window);

Window *FieldMenu_DrawBPWindow(FieldSystem *fieldSystem, u8 tilemapLeft, u8 tilemapTop);

void FieldMenu_PrintBPToWindow(FieldSystem *fieldSystem, Window *window);

FieldMenuManager *FieldMenuManager_NewMoveTutorCostWindow(FieldSystem *fieldSystem, u8 anchorX, u8 anchorY, u16 *selectedOptionPtr, StringTemplate *stringTemplate, u8 redCost, u8 blueCost, u8 yellowCost, u8 greenCost);

void FieldMenuManager_DeleteMoveTutorCost(FieldMenuManager *menuManager);

void FieldMenuManager_SetHorizontalAnchor(FieldMenuManager *menuManager, BOOL anchorRight);

void FieldMenuManager_SetVerticalAnchor(FieldMenuManager *menuManager, BOOL anchorBottom);
