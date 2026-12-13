#include "pch/global_pch.h"
#define Sprite_SetAnimFrame sub_02020208
#define Sprite_SetAnimSpeed sub_020200D8
#define Sprite_SetAnimateFlag sub_020200BC
#define sTownMapSpriteTemplates ov66_021D981C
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

void LoadMapGraphics(TownMapAppData *appData);

void ClearBGLayers(TownMapAppData *appData);

enum {
    SPRITE_TEMPLATE_ZOOM_BUTTON_SHOCKWAVE = 0,
    SPRITE_TEMPLATE_CURSOR,
    SPRITE_TEMPLATE_PLAYER_ICONS,
};

extern const SpriteTemplateFromResourceHeader sTownMapSpriteTemplates[];

void CreateSprites(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    graphicsMan->zoomBtnShockwave = SpriteSystem_NewSpriteFromResourceHeader(appData->spriteSystem, appData->spriteMan, &sTownMapSpriteTemplates[SPRITE_TEMPLATE_ZOOM_BUTTON_SHOCKWAVE]);

    Sprite_SetDrawFlag(graphicsMan->zoomBtnShockwave, FALSE);
    Sprite_SetAnimSpeed(graphicsMan->zoomBtnShockwave, FX32_ONE);
    Sprite_SetPositionXY(graphicsMan->zoomBtnShockwave, 128, 108);

    graphicsMan->cursorSprite = SpriteSystem_NewSpriteFromResourceHeader(appData->spriteSystem, appData->spriteMan, &sTownMapSpriteTemplates[SPRITE_TEMPLATE_CURSOR]);

    Sprite_SetDrawFlag(graphicsMan->cursorSprite, TRUE);
    Sprite_SetAnimSpeed(graphicsMan->cursorSprite, FX32_CONST(2));
    Sprite_SetAnimateFlag(graphicsMan->cursorSprite, TRUE);
    Sprite_SetPositionXY(graphicsMan->cursorSprite, TOWN_MAP_GRID_X(graphicsMan->cursorX), TOWN_MAP_GRID_Y(graphicsMan->cursorZ));

    // D/P: one player icon palette for both genders (Platinum picks plttIdx by gender)
    graphicsMan->playerSprite = SpriteSystem_NewSpriteFromResourceHeader(appData->spriteSystem, appData->spriteMan, &sTownMapSpriteTemplates[SPRITE_TEMPLATE_PLAYER_ICONS]);

    Sprite_SetDrawFlag(graphicsMan->playerSprite, TRUE);
    Sprite_SetAnimFrame(graphicsMan->playerSprite, appData->context->trainerGender);
    Sprite_SetPositionXY(graphicsMan->playerSprite, TOWN_MAP_GRID_X(graphicsMan->cursorX), TOWN_MAP_GRID_Y(graphicsMan->cursorZ));
}

void MoveZoomedInMap(TownMapAppData *appData, int x, int y);

int GetHistoryEntryForPos(TownMapLocationHistory *appData, int x, int y);

void LoadLocationHistory(TownMapAppData *appData);

void Task_UpdateShownLocationHistoryIdx(SysTask *sysTask, void *_locationHistory);

void DeleteLocationHistorySprites(TownMapAppData *appData);

void SwitchBottomScreen(TownMapAppData *appData, BOOL isShowingZoomedInMap);

void Task_SwitchBottomScreenToZoomedMap(SysTask *sysTask, void *_appData);

void Task_SwitchBottomScreenToZoomButton(SysTask *sysTask, void *_appData);

BOOL CanFlyToHoveredLocation(TownMapAppData *appData);
