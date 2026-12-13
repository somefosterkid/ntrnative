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

BOOL TownMap_CreateGraphicsMan(TownMapAppData *appData)
{
    appData->graphicsMan = Heap_Alloc(appData->heapID, sizeof(TownMapGraphicsManager));

    memset(appData->graphicsMan, 0, sizeof(TownMapGraphicsManager));

    return TRUE;
}

BOOL TownMap_FreeGraphics(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    ClearBGLayers(appData);

    if (appData->mode != TOWN_MAP_MODE_WALL_MAP) {
        DeleteLocationHistorySprites(appData);
    }

    TownMap_FreeFlyLocations(graphicsMan->flyLocations);
    DeleteAppWindows(appData);
    Heap_Free(graphicsMan);

    return TRUE;
}

BOOL TownMap_LoadGraphics(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    switch (graphicsMan->graphicsLoadStage) {
    case 0:
        graphicsMan->cursorX = appData->initialCursorX;
        graphicsMan->cursorZ = appData->initialCursorZ;
        graphicsMan->hoveredLocationMapHeader = -1;
        graphicsMan->zoomedInMapCoords.x = (graphicsMan->cursorX * 16 + 8) - 112;
        graphicsMan->zoomedInMapCoords.y = (graphicsMan->cursorZ * 16) - 96;

        MoveZoomedInMap(appData, graphicsMan->zoomedInMapCoords.x, graphicsMan->zoomedInMapCoords.y);
        MakeAppWindows(appData);

        if (appData->mode != TOWN_MAP_MODE_WALL_MAP) {
            LoadLocationHistory(appData);
        }
        break;
    case 1:
        LoadMapGraphics(appData);
        CreateSprites(appData);
        graphicsMan->flyLocations = TownMap_LoadFlyLocations(appData->spriteSystem, appData->spriteMan, appData->context->unlockedFlyLocations, 20, appData->heapID);
        UpdateHoveredLocation(appData);
        UpdateBottomScreenText(appData);
        graphicsMan->graphicsLoadStage = 0;
        return TRUE;
    }

    graphicsMan->graphicsLoadStage++;
    return FALSE;
}

BOOL TownMap_FadeInBothScreens(TownMapAppData *appData)
{
    appData->dummy_14 = 0;

    StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_CIRCLE_IN, FADE_TYPE_UNK_37, COLOR_BLACK, 6, 1, appData->heapID);
    Sound_PlayEffect(SEQ_SE_DP_MEKURU_sseq);
    ResetScreenMasterBrightness(DS_SCREEN_MAIN);
    ResetScreenMasterBrightness(DS_SCREEN_SUB);

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 28, 4);
    return FALSE;
}

BOOL TownMap_FadeOutBothScreens(TownMapAppData *appData)
{
    appData->dummy_14 = 0;

    StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_UNK_36, COLOR_BLACK, 6, 1, appData->heapID);
    Sound_PlayEffect(SEQ_SE_DP_MEKURU2_sseq);
    return FALSE;
}

BOOL TownMap_FadeInTopScreen(TownMapAppData *appData)
{
    appData->dummy_14 = 0;

    StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_CIRCLE_IN, FADE_TYPE_CIRCLE_IN, COLOR_BLACK, 6, 1, appData->heapID);
    Sound_PlayEffect(SEQ_SE_DP_MEKURU_sseq);
    ResetScreenMasterBrightness(DS_SCREEN_MAIN);

    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG2, GX_BLEND_PLANEMASK_BG3, 28, 4);
    return FALSE;
}

BOOL TownMap_FadeOutTopScreen(TownMapAppData *appData)
{
    appData->dummy_14 = 0;

    StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_CIRCLE_OUT, FADE_TYPE_CIRCLE_OUT, COLOR_BLACK, 6, 1, appData->heapID);
    Sound_PlayEffect(SEQ_SE_DP_MEKURU2_sseq);

    return FALSE;
}

BOOL TownMap_HandleInput_Item(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    if (graphicsMan->zoomedInMapTransitionStage <= 1 && JOY_NEW(PAD_BUTTON_B)) {
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        return TRUE;
    }

    if (graphicsMan->zoomedInMapTransitionStage > 1) {
        return FALSE;
    }

    HandleInput(appData, gSystem.heldKeys);

    return FALSE;
}

BOOL TownMap_HandleInput_Fly(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    if (graphicsMan->zoomedInMapTransitionStage <= 1) {
        if (JOY_NEW(PAD_BUTTON_A)) {
            if (CanFlyToHoveredLocation(appData)) {
                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
                return TRUE;
            }

            return FALSE;
        } else if (JOY_NEW(PAD_BUTTON_B)) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            return TRUE;
        }
    }

    if (graphicsMan->zoomedInMapTransitionStage > 1) {
        return FALSE;
    }

    HandleInput(appData, gSystem.heldKeys);
    return FALSE;
}

BOOL TownMap_HandleInput_WallMap(TownMapAppData *appData)
{
    if (JOY_NEW(PAD_BUTTON_B)) {
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        return TRUE;
    }

    HandleInput(appData, gSystem.heldKeys);
    return FALSE;
}

BOOL TownMap_UpdateBottomScreen(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    if (graphicsMan->zoomedInMapMvtDone & TRUE) {
        if (graphicsMan->unk_15_0 >= 2) {
            UpdateBottomScreenText(appData);
            graphicsMan->zoomedInMapMvtDone = 0x0;
            graphicsMan->zoomedInMapMvtFrame = 0;
            graphicsMan->unk_15_0 = 0;
        }
    } else if (graphicsMan->showingZoomedInMap == TRUE && graphicsMan->zoomedInMapMvtFrame == 1) {
        SetHoveredLocation(appData, NULL, graphicsMan->hoveredLocationMapHeader);
    }

    DoZoomedMapMvt(appData);
    return FALSE;
}

BOOL TownMap_UpdateFlyLocationSprites(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    TownMap_BlinkHoveredFlyLocation(graphicsMan->flyLocations, appData->mode);
    return FALSE;
}

BOOL TownMap_UpdateDisplayedLocationInfo(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;
    TownMapBlock *mapBlock = appData->hoveredMapBlock;
    enum MapHeaderID header = appData->hoveredMapHeader;

    if (!appData->locationChanged) {
        return FALSE;
    }

    appData->locationChanged = FALSE;

    if (mapBlock == NULL) {
        PrintLocationDescription(appData, &(graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_DESCRIPTION]), NULL);
        EraseSignpost(appData);
        return FALSE;
    }

    PrintLocationDescription(appData, &(graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_DESCRIPTION]), mapBlock);
    String_Clear(appData->hoveredMapName);
    LoadMapName(appData, header, graphicsMan->cursorX, graphicsMan->cursorZ);
    LoadSignpostContentGraphics(appData->bgConfig, BG_LAYER_SUB_0, BASE_TILE_SIGNPOST_GRAPHIC, 14, mapBlock->signpostType, mapBlock->signpostNARCMemberIdx, appData->heapID);

    Window *signpostWindow;
    if (mapBlock->signpostType == SIGNPOST_TYPE_MAP || mapBlock->signpostType == SIGNPOST_TYPE_ARROW) {
        signpostWindow = &graphicsMan->windows[TOWN_MAP_WINDOW_SIGNPOST_NAME_1];
    } else {
        signpostWindow = &graphicsMan->windows[TOWN_MAP_WINDOW_SIGNPOST_NAME_2];
    }

    graphicsMan->signpostWindow = signpostWindow;
    graphicsMan->signpostType = mapBlock->signpostType;

    Window_DrawSignpost(signpostWindow, 1, BASE_TILE_SIGNPOST_GRAPHIC, 14, mapBlock->signpostType);
    Window_FillTilemap(signpostWindow, 15);
    Text_AddPrinterWithParams(signpostWindow, FONT_MESSAGE, appData->hoveredMapName, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
    Window_CopyToVRAM(signpostWindow);
    Window_CopyToVRAM(&graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_DESCRIPTION]);

    return FALSE;
}

int GetTouchedZone(TownMapAppData *appData, BOOL isShowingZoomedInMap)
{
    static const TouchScreenRect touchZones[] = {
        { 0, HW_LCD_HEIGHT - 1, 0, HW_LCD_WIDTH - 1 },
        { 10 * 8, (10 + 7) * 8, 13 * 8, (13 + 6) * 8 },
        { TOUCHSCREEN_TABLE_TERMINATOR, 0, 0, 0 }
    };

    int pressedRect = TouchScreen_CheckRectanglePressed(&(touchZones[1 - isShowingZoomedInMap]));

    if ((pressedRect == TOUCHSCREEN_INPUT_NONE) || (isShowingZoomedInMap == TRUE)) {
        return pressedRect;
    }

    u16 zoomButtonColorsMask = 0x0012;

    if (Bg_DoesPixelAtXYMatchVal(appData->bgConfig, BG_LAYER_SUB_1, gSystem.touchX, gSystem.touchY, &zoomButtonColorsMask) == FALSE) {
        return pressedRect;
    }

    return TOUCHSCREEN_INPUT_NONE;
}

BOOL HandleTouchScreenInput(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    if (appData->context->townMapMode == TOWN_MAP_MODE_WALL_MAP) {
        return FALSE;
    }

    if (TouchScreen_Touched()) {
        if (graphicsMan->zoomedInMapTransitionStage == 0 && GetTouchedZone(appData, graphicsMan->showingZoomedInMap) != TOUCHSCREEN_INPUT_NONE) {
            SwitchBottomScreen(appData, graphicsMan->showingZoomedInMap);
            graphicsMan->zoomedInMapTransitionStage = 3;
            return TRUE;
        }
    } else if (graphicsMan->zoomedInMapTransitionStage == 3 || graphicsMan->zoomedInMapTransitionStage == 1) {
        graphicsMan->zoomedInMapTransitionStage--;
    }

    return FALSE;
}

void HandleInput(TownMapAppData *appData, int heldKeys)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    if (graphicsMan->queuedMovement) {
        if (!(heldKeys & (PAD_KEY_UP | PAD_KEY_DOWN | PAD_KEY_RIGHT | PAD_KEY_LEFT))) {
            if (graphicsMan->unk_15_0 == 1) {
                ++graphicsMan->unk_15_0;
            }
        }

        return;
    }

    if (HandleTouchScreenInput(appData)) {
        return;
    }

    if (!(heldKeys & (PAD_KEY_UP | PAD_KEY_DOWN | PAD_KEY_RIGHT | PAD_KEY_LEFT))) {
        if (graphicsMan->unk_15_0 == 1) {
            ++graphicsMan->unk_15_0;
        }

        return;
    }

    if (heldKeys & PAD_KEY_UP) {
        if (graphicsMan->cursorZ >= 7) {
            graphicsMan->cursorZ -= 1;
            graphicsMan->queuedMovement |= TOWN_MAP_UP;
        }
    }

    if (heldKeys & PAD_KEY_DOWN) {
        if (graphicsMan->cursorZ <= 27) {
            graphicsMan->cursorZ += 1;
            graphicsMan->queuedMovement |= TOWN_MAP_DOWN;
        }
    }

    if (heldKeys & PAD_KEY_RIGHT) {
        if (graphicsMan->cursorX <= 27) {
            graphicsMan->cursorX += 1;
            graphicsMan->queuedMovement |= TOWN_MAP_RIGHT;
        }
    }

    if (heldKeys & PAD_KEY_LEFT) {
        if (graphicsMan->cursorX >= 2) {
            graphicsMan->cursorX -= 1;
            graphicsMan->queuedMovement |= TOWN_MAP_LEFT;
        }
    }

    graphicsMan->zoomedMapMvtStage = 3;
    graphicsMan->queuedMovement |= 0x80;

    if (graphicsMan->zoomedInMapMvtDone != 0) {
        graphicsMan->zoomedInMapMvtFrame++;
    } else {
        graphicsMan->zoomedInMapMvtFrame = 0;
    }

    graphicsMan->zoomedInMapMvtDone = 0;
    graphicsMan->unk_15_0 = 1;

    return;
}

void UpdateBottomScreenText(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    PrintLocationName(appData, &(graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_NAME]), graphicsMan->hoveredLocationMapHeader, graphicsMan->cursorX, graphicsMan->cursorZ);
    TownMap_UpdateHoveredFlyLocation(graphicsMan->flyLocations, graphicsMan->hoveredLocationMapHeader, graphicsMan->cursorX, graphicsMan->cursorZ);

    if (graphicsMan->showingZoomedInMap == TRUE) {
        SetHoveredLocation(appData, graphicsMan->hoveredBlock, graphicsMan->hoveredLocationMapHeader);
        Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_0);
        Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_1);
    }
}

void UpdateHoveredLocation(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    graphicsMan->prevLocationMapHeader = graphicsMan->hoveredLocationMapHeader;
    graphicsMan->hoveredLocationMapHeader = MainMapMatrixData_GetMapHeaderIDAtCoords(appData->mainMapMatrixData, graphicsMan->cursorX, graphicsMan->cursorZ);
    graphicsMan->hoveredBlock = TownMap_GetMapBlockAtPosition(appData->mapBlockList, graphicsMan->cursorX, graphicsMan->cursorZ, appData->unlockedHiddenLocations);
}

void LoadMapName(TownMapAppData *appData, enum MapHeaderID header, int x, int z)
{
    static const TownMapCoordsToHeader notOnMainMatrix[] = {
        { .x = 11, .z = 19, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 11, .z = 20, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 11, .z = 21, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 11, .z = 22, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 12, .z = 12, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 12, .z = 13, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 12, .z = 14, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 12, .z = 15, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 12, .z = 16, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 12, .z = 17, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 12, .z = 18, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 12, .z = 19, .header = MAP_HEADER_MT_CORONET_1F_SOUTH },
        { .x = 20, .z = 12, .header = MAP_HEADER_BATTLE_FRONTIER_GATE_TO_FIGHT_AREA },
    };

    if (header != MAP_HEADER_EVERYWHERE) {
        MapHeader_LoadName(header, appData->heapID, appData->hoveredMapName);
        return;
    }

    for (int i = 0; i < NELEMS(notOnMainMatrix); i++) {
        if (notOnMainMatrix[i].x == x && notOnMainMatrix[i].z == z) {
            MapHeader_LoadName(notOnMainMatrix[i].header, appData->heapID, appData->hoveredMapName);
            return;
        }
    }

    MapHeader_LoadName(MAP_HEADER_EVERYWHERE, appData->heapID, appData->hoveredMapName);
    return;
}

void PrintLocationName(TownMapAppData *appData, Window *window, enum MapHeaderID header, int x, int z)
{
    u32 xOffset;
    TextColor textColor;
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    String_Clear(appData->hoveredMapName);
    Window_FillTilemap(window, 0);

    textColor = TEXT_COLOR(1, 2, 0);

    if (graphicsMan->hoveredBlock != NULL) {
        LoadMapName(appData, header, x, z);

        if (appData->mode == TOWN_MAP_MODE_FLY) {
            // Left aligned, after the arrow graphics.
            xOffset = 15 * TILE_WIDTH_PIXELS + 2;
        } else {
            // Centered.
            xOffset = HW_LCD_WIDTH - 6 * TILE_WIDTH_PIXELS - Font_CalcStringWidth(FONT_SYSTEM, appData->hoveredMapName, 0);
            xOffset /= 2;
        }

        Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, appData->hoveredMapName, xOffset, 6, TEXT_SPEED_NO_TRANSFER, textColor, NULL);
    }

    if (appData->mode == TOWN_MAP_MODE_FLY) {
        String *string = MessageLoader_GetNewString(appData->townMapStrings, 0);

        Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 0, 6, TEXT_SPEED_NO_TRANSFER, textColor, NULL);
        String_Free(string);
    }

    Window_CopyToVRAM(window);
}

void PrintLocationDescription(TownMapAppData *appData, Window *window, TownMapBlock *mapBlock)
{
    if (mapBlock == NULL) {
        Window_FillTilemap(window, 0);
        Window_CopyToVRAM(window);
        Window_ClearAndCopyToVRAM(window);
        return;
    }

    TextColor color = TEXT_COLOR(1, 2, 0);
    Window_FillTilemap(window, 0);

    if ((mapBlock->areaDescString != 0xFFFF) && ((appData->context->descCheckResults[mapBlock->index].areaDescHasCheck == FALSE) || appData->context->descCheckResults[mapBlock->index].areaDescCheckResult)) {
        String *areaDescString = MessageLoader_GetNewString(appData->townMapStrings, mapBlock->areaDescString);
        Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, areaDescString, mapBlock->areaDescX, mapBlock->areaDescY, TEXT_SPEED_NO_TRANSFER, color, NULL);
        String_Free(areaDescString);
    }

    if ((mapBlock->landmarkDescString != 0xFFFF) && ((appData->context->descCheckResults[mapBlock->index].landmarkDescHasCheck == FALSE) || appData->context->descCheckResults[mapBlock->index].landmarkCheckResult)) {
        String *landmarkDescString = MessageLoader_GetNewString(appData->townMapStrings, mapBlock->landmarkDescString);
        Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, landmarkDescString, mapBlock->landmarkDescX, mapBlock->landmarkDescY, TEXT_SPEED_NO_TRANSFER, color, NULL);
        String_Free(landmarkDescString);
    }
}

void DoZoomedMapMvt(TownMapAppData *appData)
{
    int zoomedInMapMoveSpeed = 5;
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    if (!graphicsMan->zoomedMapMvtStage) {
        return;
    }

    if (graphicsMan->zoomedMapMvtStage-- == 3) {
        Sprite_SetPositionXY(graphicsMan->cursorSprite, TOWN_MAP_GRID_X(graphicsMan->cursorX), TOWN_MAP_GRID_Y(graphicsMan->cursorZ));
        Sprite_UpdateAnim(graphicsMan->cursorSprite, FX32_ONE);

        UpdateHoveredLocation(appData);
        PrintLocationName(appData, &(graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_NAME]), MainMapMatrixData_GetMapHeaderIDAtCoords(appData->mainMapMatrixData, graphicsMan->cursorX, graphicsMan->cursorZ), graphicsMan->cursorX, graphicsMan->cursorZ);
        zoomedInMapMoveSpeed += 1; // Move one extra pixel every third step to move in multiples of 16
    }

    if (graphicsMan->queuedMovement & TOWN_MAP_UP) {
        graphicsMan->zoomedInMapCoords.y -= zoomedInMapMoveSpeed;
    }

    if (graphicsMan->queuedMovement & TOWN_MAP_DOWN) {
        graphicsMan->zoomedInMapCoords.y += zoomedInMapMoveSpeed;
    }

    if (graphicsMan->queuedMovement & TOWN_MAP_RIGHT) {
        graphicsMan->zoomedInMapCoords.x += zoomedInMapMoveSpeed;
    }

    if (graphicsMan->queuedMovement & TOWN_MAP_LEFT) {
        graphicsMan->zoomedInMapCoords.x -= zoomedInMapMoveSpeed;
    }

    MoveZoomedInMap(appData, graphicsMan->zoomedInMapCoords.x, graphicsMan->zoomedInMapCoords.y);

    if (graphicsMan->zoomedMapMvtStage > 0) {
        return;
    }

    graphicsMan->zoomedInMapMvtDone = TRUE;
    graphicsMan->queuedMovement = 0;

    if (graphicsMan->prevLocationMapHeader != graphicsMan->hoveredLocationMapHeader) {
        TownMap_UpdateHoveredFlyLocation(graphicsMan->flyLocations, -1, 0, 0);
    }
}

void SetHoveredLocation(TownMapAppData *appData, TownMapBlock *block, enum MapHeaderID header)
{
    appData->hoveredMapHeader = header;
    appData->hoveredMapBlock = block;
    appData->locationChanged = TRUE;

    return;
}

void EraseSignpost(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;
    Window *signpostWindow = graphicsMan->signpostWindow;
    graphicsMan->signpostWindow = NULL;

    if (signpostWindow == NULL) {
        return;
    }

    Window_FillTilemap(signpostWindow, 0);
    Window_ClearAndCopyToVRAM(signpostWindow);
    Window_EraseSignpost(signpostWindow, graphicsMan->signpostType, FALSE);
    Bg_ScheduleTilemapTransfer(appData->bgConfig, BG_LAYER_SUB_0);
}

void PrintBottomScreenHeader(TownMapAppData *appData, Window *window)
{
    Bg_CopyRectToTilemapRect(appData->bgConfig, BG_LAYER_SUB_1, 10, 0, 12, 2, appData->zoomButtonStates->rawData, 0, 7, appData->zoomButtonStates->screenWidth / 8, appData->zoomButtonStates->screenHeight / 8);

    String *string = MessageLoader_GetNewString(appData->townMapStrings, 1);
    u32 yOffset = (10 * 8) - Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    yOffset /= 2;
    TextColor color = TEXT_COLOR(1, 2, 0);

    Window_FillTilemap(window, 0);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, yOffset, 0, TEXT_SPEED_NO_TRANSFER, color, NULL);
    Window_CopyToVRAM(window);
    String_Free(string);
}

void MakeAppWindows(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    Window_Add(appData->bgConfig, &graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_NAME], BG_LAYER_MAIN_1, 3, 21, LOCATION_NAME_WINDOW_WIDTH, LOCATION_NAME_WINDOW_HEIGHT, 15, BASE_TILE_LOCATION_NAME);
    Window_Add(appData->bgConfig, &graphicsMan->windows[TOWN_MAP_WINDOW_SIGNPOST_NAME_1], BG_LAYER_SUB_0, 9, 3, SIGNPOST_NAME_1_WINDOW_WIDTH, SIGNPOST_NAME_1_WINDOW_HEIGHT, 14, BASE_TILE_SIGNPOST_NAME_1);
    Window_Add(appData->bgConfig, &graphicsMan->windows[TOWN_MAP_WINDOW_SIGNPOST_NAME_2], BG_LAYER_SUB_0, 2, 3, SIGNPOST_NAME_2_WINDOW_WIDTH, SIGNPOST_NAME_2_WINDOW_HEIGHT, 14, BASE_TILE_SIGNPOST_NAME_2);
    Window_Add(appData->bgConfig, &graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_DESCRIPTION], BG_LAYER_SUB_0, 1, 8, LOCATION_DESC_WINDOW_WIDTH, LOCATION_DESC_WINDOW_HEIGHT, 14, BASE_TILE_LOCATION_DESCRIPTION);
    Window_Add(appData->bgConfig, &graphicsMan->windows[TOWN_MAP_WINDOW_BOTTOM_SCREEN_HEADER], BG_LAYER_SUB_0, 11, 0, BOTTOM_SCREEN_HEADER_WINDOW_WIDTH, BOTTOM_SCREEN_HEADER_WINDOW_HEIGHT, 15, BASE_TILE_BOTTOM_SCREEN_HEADER);
    Window_FillTilemap(&(graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_NAME]), 0);
    Window_FillTilemap(&(graphicsMan->windows[TOWN_MAP_WINDOW_SIGNPOST_NAME_1]), 0);
    Window_FillTilemap(&(graphicsMan->windows[TOWN_MAP_WINDOW_SIGNPOST_NAME_2]), 0);
    Window_FillTilemap(&(graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_DESCRIPTION]), 0);
    Window_FillTilemap(&(graphicsMan->windows[TOWN_MAP_WINDOW_BOTTOM_SCREEN_HEADER]), 0);
    Window_CopyToVRAM(&graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_NAME]);
    Window_ClearAndCopyToVRAM(&graphicsMan->windows[TOWN_MAP_WINDOW_SIGNPOST_NAME_1]);
    Window_ClearAndCopyToVRAM(&graphicsMan->windows[TOWN_MAP_WINDOW_SIGNPOST_NAME_2]);
    Window_ClearAndCopyToVRAM(&graphicsMan->windows[TOWN_MAP_WINDOW_LOCATION_DESCRIPTION]);
    Window_ClearAndCopyToVRAM(&graphicsMan->windows[TOWN_MAP_WINDOW_BOTTOM_SCREEN_HEADER]);
}

void DeleteAppWindows(TownMapAppData *appData)
{
    TownMapGraphicsManager *graphicsMan = appData->graphicsMan;

    for (u16 i = 0; i < NUM_TOWN_MAP_WINDOWS; i++) {
        Window_Remove(&graphicsMan->windows[i]);
    }
}

void DrawZoomButton(TownMapAppData *appData, u8 state, u8 drawEntireScreen)
{
    if (drawEntireScreen) {
        Bg_CopyToTilemapRect(appData->bgConfig, BG_LAYER_SUB_1, 0, 0, HW_LCD_WIDTH / TILE_WIDTH_PIXELS, HW_LCD_HEIGHT / TILE_HEIGHT_PIXELS, appData->zoomButtonScreen->rawData, 0, 0, appData->zoomButtonScreen->screenWidth / TILE_WIDTH_PIXELS, appData->zoomButtonScreen->screenHeight / TILE_HEIGHT_PIXELS);
    }

    Bg_CopyRectToTilemapRect(appData->bgConfig, BG_LAYER_SUB_1, 13, 10, 6, 7, appData->zoomButtonStates->rawData, state * 6, 0, appData->zoomButtonStates->screenWidth / TILE_WIDTH_PIXELS, appData->zoomButtonStates->screenHeight / TILE_HEIGHT_PIXELS);
}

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

void MoveZoomedInMap(TownMapAppData *appData, int x, int y);

int GetHistoryEntryForPos(TownMapLocationHistory *appData, int x, int y);

void LoadLocationHistory(TownMapAppData *appData);

void Task_UpdateShownLocationHistoryIdx(SysTask *sysTask, void *_locationHistory);

void DeleteLocationHistorySprites(TownMapAppData *appData);

void SwitchBottomScreen(TownMapAppData *appData, BOOL isShowingZoomedInMap);

void Task_SwitchBottomScreenToZoomedMap(SysTask *sysTask, void *_appData);

void Task_SwitchBottomScreenToZoomButton(SysTask *sysTask, void *_appData);

BOOL CanFlyToHoveredLocation(TownMapAppData *appData);
