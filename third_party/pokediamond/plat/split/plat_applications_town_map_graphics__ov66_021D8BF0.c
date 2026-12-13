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

void CreateSprites(TownMapAppData *appData);

void MoveZoomedInMap(TownMapAppData *appData, int x, int y)
{
    if (x < 8) {
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_2, BG_OFFSET_UPDATE_SET_X, 8);
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_3, BG_OFFSET_UPDATE_SET_X, 8);
    } else if (x > 256 - 8) {
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_2, BG_OFFSET_UPDATE_SET_X, 256 - 8);
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_3, BG_OFFSET_UPDATE_SET_X, 256 - 8);
    } else {
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_2, BG_OFFSET_UPDATE_SET_X, x);
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_3, BG_OFFSET_UPDATE_SET_X, x);
    }

    if (y < (72 + 8)) {
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_2, BG_OFFSET_UPDATE_SET_Y, (72 + 8));
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_3, BG_OFFSET_UPDATE_SET_Y, (72 + 8));
    } else if (y > 240 + 72 - 8) {
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_2, BG_OFFSET_UPDATE_SET_Y, 240 + 72 - 8);
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_3, BG_OFFSET_UPDATE_SET_Y, 240 + 72 - 8);
    } else {
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_2, BG_OFFSET_UPDATE_SET_Y, y);
        Bg_ScheduleScroll(appData->bgConfig, BG_LAYER_SUB_3, BG_OFFSET_UPDATE_SET_Y, y);
    }
}

int GetHistoryEntryForPos(TownMapLocationHistory *appData, int x, int y)
{
    for (int i = 0; i < appData->entryCount; i++) {
        if ((appData->entries[i].x == x) && (appData->entries[i].y == y)) {
            return i;
        }
    }

    return -1;
}

void LoadLocationHistory(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;
    static const u16 directionMapping[4] = { 0, 2, 3, 1 };
    static const SpriteTemplateFromResourceHeader spriteTemplate = {
        .resourceHeaderID = TownMap_Template_LocationHistoryDot,
        .x = 0,
        .y = 0,
        .z = 0,
        .animIdx = 0,
        .priority = 2,
        .plttIdx = 2,
        .vramType = NNS_G2D_VRAM_TYPE_2DMAIN,
    };

    MI_CpuClear8(&(graphicsMan->locationHistory), sizeof(TownMapLocationHistory));

    for (int i = 0; i < TOWN_MAP_HISTORY_LENGTH; i++) {
        TownMapLocationHistoryEntry *entry = &(appData->context->locationHistory[i]);

        if (entry->isSet == FALSE) {
            break;
        }

        if ((entry->x == appData->playerX) && (entry->z == appData->playerZ)) {
            continue;
        }

        int entryIdx = GetHistoryEntryForPos(&(graphicsMan->locationHistory), entry->x, entry->z);
        TownMapLocationHistoryEntryWithSprite *entryWithSprite;

        if (entryIdx < 0) {
            entryWithSprite = &(graphicsMan->locationHistory.entries[graphicsMan->locationHistory.entryCount++]);
        } else {
            entryWithSprite = &(graphicsMan->locationHistory.entries[entryIdx]);
        }

        entryWithSprite->x = entry->x;
        entryWithSprite->y = entry->z;

        if (entry->faceDirection > 3) {
            entryWithSprite->faceDirection = 0;
        } else {
            entryWithSprite->faceDirection = directionMapping[entry->faceDirection];
        }

        entryWithSprite->index = i;
        entryWithSprite->isSet = TRUE;

        entryWithSprite->sprite = SpriteSystem_NewSpriteFromResourceHeader(appData->spriteSystem, appData->spriteMan, &(spriteTemplate));

        Sprite_SetPositionXY(entryWithSprite->sprite, TOWN_MAP_GRID_X(entryWithSprite->x), TOWN_MAP_GRID_Y(entryWithSprite->y));
        Sprite_SetPriority(entryWithSprite->sprite, 2);
        Sprite_SetDrawFlag(entryWithSprite->sprite, FALSE);
    }

    if (graphicsMan->locationHistory.entryCount == 0) {
        return;
    }

    graphicsMan->locationHistory.currentShownIdx = graphicsMan->locationHistory.entryCount - 1;
    graphicsMan->locationHistory.sysTask = SysTask_Start(Task_UpdateShownLocationHistoryIdx, &graphicsMan->locationHistory, 1);
}

void Task_UpdateShownLocationHistoryIdx(SysTask *sysTask, void *_locationHistory)
{
    TownMapLocationHistory *locationHistory = (TownMapLocationHistory *)_locationHistory;

    if (locationHistory->frameCount++ % 26 > 0) {
        return;
    }

    Sprite_SetDrawFlag(locationHistory->entries[locationHistory->previousShownIdx].sprite, FALSE);
    Sprite_SetDrawFlag(locationHistory->entries[locationHistory->currentShownIdx].sprite, TRUE);

    locationHistory->previousShownIdx = locationHistory->currentShownIdx;
    locationHistory->currentShownIdx = (locationHistory->currentShownIdx + (locationHistory->entryCount - 1)) % locationHistory->entryCount;

    if (locationHistory->frameCount > 26 * 10) {
        locationHistory->frameCount = 1;
    }
}

void DeleteLocationHistorySprites(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    if (graphicsMan->locationHistory.sysTask != NULL) {
        SysTask_Done(graphicsMan->locationHistory.sysTask);
    }

    for (int i = 0; i < graphicsMan->locationHistory.entryCount; i++) {
        TownMapLocationHistoryEntryWithSprite *historyEntry = &(graphicsMan->locationHistory.entries[i]);
        Sprite_Delete2(historyEntry->sprite);
    }
}

void SwitchBottomScreen(TownMapAppData *appData, BOOL isShowingZoomedInMap)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    graphicsMan->taskState = 0;
    graphicsMan->taskFrameCount = 0;

    if (isShowingZoomedInMap == FALSE) {
        graphicsMan->sysTask = SysTask_Start(Task_SwitchBottomScreenToZoomedMap, appData, 0);
    } else {
        graphicsMan->sysTask = SysTask_Start(Task_SwitchBottomScreenToZoomButton, appData, 0);
    }
}

void Task_SwitchBottomScreenToZoomedMap(SysTask *sysTask, void *_appData)
{
    TownMapAppData *appData = (TownMapAppData *)_appData;
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;
    static const u8 zoomBtnStateSequence[] = { 1, 2, 1, 0 };

    switch (graphicsMan->taskState) {
    case 0:
        Sprite_SetDrawFlag(graphicsMan->zoomBtnShockwave, TRUE);
        Sprite_SetAnimateFlag(graphicsMan->zoomBtnShockwave, 1);
        Sprite_SetAnimFrame(graphicsMan->zoomBtnShockwave, 1);
        Sound_PlayEffect(SEQ_SE_DP_BUTTON9_sseq);
        graphicsMan->taskState++;
        break;
    case 1:
        if (graphicsMan->taskFrameCount % 2) {
            DrawZoomButton(appData, zoomBtnStateSequence[graphicsMan->taskFrameCount / 2], FALSE);
            Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_1);
        }

        if (graphicsMan->taskFrameCount++ > 7) {
            graphicsMan->taskState++;
        }

        break;
    case 2:
        Sprite_SetDrawFlag(graphicsMan->zoomBtnShockwave, FALSE);
        Sprite_SetAnimateFlag(graphicsMan->zoomBtnShockwave, FALSE);

        appData->dummy_14 = 0;
        StartScreenFade(FADE_SUB_ONLY, FADE_TYPE_UNK_13, FADE_TYPE_DOWNWARD_OUT, COLOR_BLACK, 8, 1, appData->heapID);
        graphicsMan->taskState++;
        break;
    case 3:
        if (!IsScreenFadeDone()) {
            return;
        }

        graphicsMan->showingZoomedInMap = 1;

        Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_SUB_0, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
        Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_SUB_1, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);

        PrintBottomScreenHeader(appData, &(graphicsMan->windows[TOWN_MAP_WINDOW_BOTTOM_SCREEN_HEADER]));
        UpdateHoveredLocation(appData);
        UpdateBottomScreenText(appData);

        appData->dummy_14 = 0;
        StartScreenFade(FADE_SUB_ONLY, FADE_TYPE_UNK_13, FADE_TYPE_UNK_5, COLOR_BLACK, 8, 1, appData->heapID);
        graphicsMan->taskState++;
        break;
    case 4:
        if (!IsScreenFadeDone()) {
            return;
        }

        graphicsMan->taskFrameCount = 0;
        graphicsMan->taskState = 0;
        graphicsMan->zoomedInMapTransitionStage -= 2;

        SysTask_Done(sysTask);

        graphicsMan->sysTask = NULL;
        break;
    }
}

void Task_SwitchBottomScreenToZoomButton(SysTask *sysTask, void *_appData)
{
    TownMapAppData *appData = (TownMapAppData *)_appData;
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    switch (graphicsMan->taskState) {
    case 0:
        appData->dummy_14 = 0;
        StartScreenFade(FADE_SUB_ONLY, FADE_TYPE_UNK_13, FADE_TYPE_DOWNWARD_OUT, COLOR_BLACK, 8, 1, appData->heapID);
        Sound_PlayEffect(SEQ_SE_DP_MEKURU3_sseq);
        graphicsMan->taskState++;
        break;
    case 1:
        if (!IsScreenFadeDone()) {
            return;
        }

        Bg_FillTilemapRect(appData->bgConfig, BG_LAYER_SUB_0, 0x0, 0, 0, 32, 32, TILEMAP_FILL_VAL_INCLUDES_PALETTE);
        DrawZoomButton(appData, 0, TRUE);
        Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_0);
        Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_1);
        appData->dummy_14 = 0;
        StartScreenFade(FADE_SUB_ONLY, FADE_TYPE_UNK_13, FADE_TYPE_UNK_5, COLOR_BLACK, 8, 1, appData->heapID);
        graphicsMan->taskState++;
        break;
    case 2:
        if (!IsScreenFadeDone()) {
            return;
        }

        graphicsMan->showingZoomedInMap = FALSE;
        graphicsMan->taskState = 0;
        graphicsMan->taskFrameCount = 0;
        graphicsMan->zoomedInMapTransitionStage -= 2;
        SysTask_Done(sysTask);
        graphicsMan->sysTask = NULL;
        return;
    }

    return;
}

BOOL CanFlyToHoveredLocation(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;
    TownMapAppFlyLocation *flyLocation = NULL;

    if (graphicsMan->hoveredBlock == NULL) {
        return FALSE;
    }

    flyLocation = TownMap_GetFlyLocationAtPos(graphicsMan->flyLocations, graphicsMan->hoveredLocationMapHeader, graphicsMan->cursorX, graphicsMan->cursorZ);

    if ((flyLocation == NULL) || (flyLocation->isUnlocked == FALSE)) {
        return FALSE;
    }

    appData->context->flyLocationSelected = TRUE;
    appData->context->flyLocationX = graphicsMan->cursorX;
    appData->context->flyLocationZ = graphicsMan->cursorZ;
    appData->context->flyLocationMapHeader = graphicsMan->hoveredLocationMapHeader;

    return TRUE;
}
