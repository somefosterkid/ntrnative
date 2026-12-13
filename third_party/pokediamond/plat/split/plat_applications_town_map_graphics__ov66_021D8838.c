#include "applications/town_map/graphics.h"

#include "nitro/hw/common/lcd.h"
#include <nitro.h>
#include <string.h>

#include "constants/fieldmap.h"
#include "generated/genders.h"
#include "generated/hidden_locations.h"
#include "generated/signpost_types.h"

#include "applications/town_map/defs.h"
#include "applications/town_map/fly_locations.h"
#include "applications/town_map/main.h"
#include "applications/town_map/map_blocks.h"

#include "bg_window.h"
#include "font.h"
#include "heap.h"
#include "map_header_util.h"
#include "map_matrix.h"
#include "message.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"

#include "res/graphics/sprite_templates/town_map.h"

#define TOWN_MAP_RIGHT (1 << 0)
#define TOWN_MAP_LEFT  (1 << 1)
#define TOWN_MAP_DOWN  (1 << 2)
#define TOWN_MAP_UP    (1 << 3)

#define BLOCK_DESCRIPTION_HEIGHT (TEXT_LINES_TILES(3))

#define LOCATION_NAME_WINDOW_WIDTH         29
#define LOCATION_NAME_WINDOW_HEIGHT        3
#define SIGNPOST_NAME_1_WINDOW_WIDTH       21
#define SIGNPOST_NAME_1_WINDOW_HEIGHT      4
#define SIGNPOST_NAME_2_WINDOW_WIDTH       28
#define SIGNPOST_NAME_2_WINDOW_HEIGHT      4
#define LOCATION_DESC_WINDOW_WIDTH         28
#define LOCATION_DESC_WINDOW_HEIGHT        (2 * BLOCK_DESCRIPTION_HEIGHT + TEXT_LINES_TILES(1))
#define BOTTOM_SCREEN_HEADER_WINDOW_WIDTH  10
#define BOTTOM_SCREEN_HEADER_WINDOW_HEIGHT (TEXT_LINES_TILES(1))

#define BASE_TILE_LOCATION_NAME        (1023 - LOCATION_NAME_WINDOW_WIDTH * LOCATION_NAME_WINDOW_HEIGHT)
#define BASE_TILE_SIGNPOST_NAME_1      (1023 - SIGNPOST_NAME_1_WINDOW_WIDTH * SIGNPOST_NAME_1_WINDOW_HEIGHT)
#define BASE_TILE_SIGNPOST_NAME_2      (BASE_TILE_SIGNPOST_NAME_1 - SIGNPOST_NAME_2_WINDOW_WIDTH * SIGNPOST_NAME_2_WINDOW_HEIGHT)
#define BASE_TILE_LOCATION_DESCRIPTION (BASE_TILE_SIGNPOST_NAME_2 - LOCATION_DESC_WINDOW_WIDTH * LOCATION_DESC_WINDOW_HEIGHT)
#define BASE_TILE_BOTTOM_SCREEN_HEADER (BASE_TILE_LOCATION_DESCRIPTION - BOTTOM_SCREEN_HEADER_WINDOW_WIDTH * BOTTOM_SCREEN_HEADER_WINDOW_HEIGHT)
#define BASE_TILE_SIGNPOST_GRAPHIC     (BASE_TILE_BOTTOM_SCREEN_HEADER - 100)

typedef struct TownMapCoordsToHeader {
    u16 x;
    u16 z;
    enum MapHeaderID header;
} TownMapCoordsToHeader;

typedef struct TilemapRectCopyParams {
    u8 srcX;
    u8 srcY;
    u8 destX;
    u8 destY;
    u8 width;
    u8 height;
} TilemapRectCopyParams;

void SetHoveredLocation(TownMapAppData *appData, TownMapBlock *mapBlock, enum MapHeaderID mapHeader);
void EraseSignpost(TownMapAppData *appData);
void PrintBottomScreenHeader(TownMapAppData *appData, Window *window);
void MakeAppWindows(TownMapAppData *appData);
void DeleteAppWindows(TownMapAppData *appData);
void DrawZoomButton(TownMapAppData *appData, u8 state, u8 drawEntireScreen);
void LoadMapGraphics(TownMapAppData *appData);
void ClearBGLayers(TownMapAppData *appData);
void CreateSprites(TownMapAppData *appData);
void LoadLocationHistory(TownMapAppData *appData);
void Task_UpdateShownLocationHistoryIdx(SysTask *sysTask, void *appData);
void DeleteLocationHistorySprites(TownMapAppData *appData);
void HandleInput(TownMapAppData *appData, int heldKeys);
void LoadMapName(TownMapAppData *appData, enum MapHeaderID header, int x, int z);
void PrintLocationName(TownMapAppData *appData, Window *window, enum MapHeaderID header, int x, int z);
void PrintLocationDescription(TownMapAppData *appData, Window *window, TownMapBlock *mapBlock);
void UpdateBottomScreenText(TownMapAppData *appData);
void UpdateHoveredLocation(TownMapAppData *appData);
void DoZoomedMapMvt(TownMapAppData *appData);
void MoveZoomedInMap(TownMapAppData *appData, int x, int y);
void SwitchBottomScreen(TownMapAppData *appData, BOOL isShowingZoomedInMap);
void Task_SwitchBottomScreenToZoomedMap(SysTask *sysTask, void *appData);
void Task_SwitchBottomScreenToZoomButton(SysTask *sysTask, void *appData);
BOOL CanFlyToHoveredLocation(TownMapAppData *appData);

BOOL TownMap_CreateGraphicsMan(TownMapAppData *appData);

BOOL TownMap_FreeGraphics(TownMapAppData *appData);

BOOL TownMap_LoadGraphics(TownMapAppData *appData);

BOOL TownMap_FadeInBothScreens(TownMapAppData *appData);

BOOL TownMap_FadeOutBothScreens(TownMapAppData *appData);

BOOL TownMap_FadeInTopScreen(TownMapAppData *appData);

BOOL TownMap_FadeOutTopScreen(TownMapAppData *appData);

BOOL TownMap_HandleInput_Item(TownMapAppData *appData);

BOOL TownMap_HandleInput_Fly(TownMapAppData *appData);

BOOL TownMap_HandleInput_WallMap(TownMapAppData *appData);

BOOL TownMap_UpdateBottomScreen(TownMapAppData *appData);

BOOL TownMap_UpdateFlyLocationSprites(TownMapAppData *appData);

BOOL TownMap_UpdateDisplayedLocationInfo(TownMapAppData *appData);

int GetTouchedZone(TownMapAppData *appData, BOOL isShowingZoomedInMap);

BOOL HandleTouchScreenInput(TownMapAppData *appData);

void HandleInput(TownMapAppData *appData, int heldKeys);

void UpdateBottomScreenText(TownMapAppData *appData);

void UpdateHoveredLocation(TownMapAppData *appData);

void LoadMapName(TownMapAppData *appData, enum MapHeaderID header, int x, int z);

void PrintLocationName(TownMapAppData *appData, Window *window, enum MapHeaderID header, int x, int z);

void PrintLocationDescription(TownMapAppData *appData, Window *window, TownMapBlock *mapBlock);

void DoZoomedMapMvt(TownMapAppData *appData);

void SetHoveredLocation(TownMapAppData *appData, TownMapBlock *block, enum MapHeaderID header);

void EraseSignpost(TownMapAppData *appData);

void PrintBottomScreenHeader(TownMapAppData *appData, Window *window);

void MakeAppWindows(TownMapAppData *appData);

void DeleteAppWindows(TownMapAppData *appData);

void DrawZoomButton(TownMapAppData *appData, u8 state, u8 drawEntireScreen);

void ShowHiddenLocation(TownMapAppData *appData, enum HiddenLocation location);

void LoadMapGraphics(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    Bg_CopyToTilemapRect(appData->bgConfig, BG_LAYER_MAIN_2, 0, 0, HW_LCD_WIDTH / TILE_WIDTH_PIXELS, HW_LCD_HEIGHT / TILE_HEIGHT_PIXELS, appData->fullScreenMap->rawData, 0, 0, ((appData->fullScreenMap)->screenWidth / TILE_WIDTH_PIXELS), ((appData->fullScreenMap)->screenHeight / TILE_HEIGHT_PIXELS));
    Bg_CopyToTilemapRect(appData->bgConfig, BG_LAYER_MAIN_3, 0, 0, HW_LCD_WIDTH / TILE_WIDTH_PIXELS, HW_LCD_HEIGHT / TILE_HEIGHT_PIXELS, appData->fullScreenBG->rawData, 0, 0, ((appData->fullScreenBG)->screenWidth / TILE_WIDTH_PIXELS), ((appData->fullScreenBG)->screenHeight / TILE_HEIGHT_PIXELS));

    if (appData->mode != TOWN_MAP_MODE_FLY) {
        Bg_CopyToTilemapRect(appData->bgConfig, BG_LAYER_MAIN_3, 16, 21, 2, 3, appData->fullScreenBG->rawData, 0, 21, ((appData->fullScreenBG)->screenWidth / TILE_WIDTH_PIXELS), ((appData->fullScreenBG)->screenHeight / TILE_HEIGHT_PIXELS));
    }

    DrawZoomButton(appData, 0, TRUE);

    Bg_CopyRectToTilemapRect(appData->bgConfig, BG_LAYER_SUB_2, 0, 0, 512 / TILE_WIDTH_PIXELS, 512 / TILE_HEIGHT_PIXELS, appData->zoomedInMap->rawData, 0, 0, appData->zoomedInMap->screenWidth / TILE_WIDTH_PIXELS, appData->zoomedInMap->screenHeight / TILE_HEIGHT_PIXELS);
    Bg_CopyRectToTilemapRect(appData->bgConfig, BG_LAYER_SUB_3, 0, 0, 512 / TILE_WIDTH_PIXELS, 512 / TILE_HEIGHT_PIXELS, appData->zoomedInBG->rawData, 0, 0, appData->zoomedInBG->screenWidth / TILE_WIDTH_PIXELS, appData->zoomedInBG->screenHeight / TILE_HEIGHT_PIXELS);

    if (appData->unlockedHiddenLocations & (1 << HIDDEN_LOCATION_FULLMOON_ISLAND)) {
        ShowHiddenLocation(appData, HIDDEN_LOCATION_FULLMOON_ISLAND);
    }

    if (appData->unlockedHiddenLocations & (1 << HIDDEN_LOCATION_NEWMOON_ISLAND)) {
        ShowHiddenLocation(appData, HIDDEN_LOCATION_NEWMOON_ISLAND);
    }

    if (appData->unlockedHiddenLocations & (1 << HIDDEN_LOCATION_SPRING_PATH)) {
        ShowHiddenLocation(appData, HIDDEN_LOCATION_SPRING_PATH);
    }

    if (appData->unlockedHiddenLocations & (1 << HIDDEN_LOCATION_SEABREAK_PATH)) {
        ShowHiddenLocation(appData, HIDDEN_LOCATION_SEABREAK_PATH);
    }

    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_MAIN_2);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_MAIN_3);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_1);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_2);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_3);
}

void ClearBGLayers(TownMapAppData *appData)
{
    Bg_SetOffset(appData->bgConfig, BG_LAYER_SUB_2, BG_OFFSET_UPDATE_SET_Y, 0);
    Bg_SetOffset(appData->bgConfig, BG_LAYER_SUB_3, BG_OFFSET_UPDATE_SET_Y, 0);
    Bg_SetOffset(appData->bgConfig, BG_LAYER_SUB_2, BG_OFFSET_UPDATE_SET_X, 0);
    Bg_SetOffset(appData->bgConfig, BG_LAYER_SUB_3, BG_OFFSET_UPDATE_SET_X, 0);

    Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_MAIN_0, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_MAIN_1, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_MAIN_2, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_MAIN_3, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_SUB_0, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_SUB_1, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_SUB_2, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
    Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_SUB_3, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);

    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_MAIN_0);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_MAIN_1);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_MAIN_2);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_MAIN_3);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_0);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_1);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_2);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_3);
}

enum {
    SPRITE_TEMPLATE_ZOOM_BUTTON_SHOCKWAVE = 0,
    SPRITE_TEMPLATE_CURSOR,
    SPRITE_TEMPLATE_PLAYER_ICONS,
};

extern const SpriteTemplateFromResourceHeader sTownMapSpriteTemplates[];

void CreateSprites(TownMapAppData *appData);

void MoveZoomedInMap(TownMapAppData *appData, int x, int y);

int GetHistoryEntryForPos(TownMapLocationHistory *appData, int x, int y);

void LoadLocationHistory(TownMapAppData *appData);

void Task_UpdateShownLocationHistoryIdx(SysTask *sysTask, void *_locationHistory);

void DeleteLocationHistorySprites(TownMapAppData *appData);

void SwitchBottomScreen(TownMapAppData *appData, BOOL isShowingZoomedInMap);

void Task_SwitchBottomScreenToZoomedMap(SysTask *sysTask, void *_appData);

void Task_SwitchBottomScreenToZoomButton(SysTask *sysTask, void *_appData);

BOOL CanFlyToHoveredLocation(TownMapAppData *appData);
