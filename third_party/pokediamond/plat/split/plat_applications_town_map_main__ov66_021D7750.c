#include "applications/town_map/main.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/map.h"

#include "applications/town_map/graphics.h"
#include "applications/town_map/map_blocks.h"
#include "applications/town_map/sprites.h"

#include "bg_window.h"
#include "font.h"
#include "gx_layers.h"
#include "heap.h"
#include "map_matrix.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "sound.h"
#include "string_gf.h"
#include "system.h"
#include "touch_pad.h"
#include "unk_0208C098.h"

#include "res/graphics/town_map/town_map_graphics.naix"

enum TownMapAppState {
    TOWN_MAP_APP_STATE_INIT_RESOURCES,
    TOWN_MAP_APP_STATE_DISPLAY_GRAPHICS,
    TOWN_MAP_APP_STATE_UNUSED_2,
    TOWN_MAP_APP_STATE_WAIT_ENTER_SCREEN_FADE,
    TOWN_MAP_APP_STATE_MAIN_LOOP,
    TOWN_MAP_APP_STATE_UNUSED_5,
    TOWN_MAP_APP_STATE_WAIT_EXIT_SCREEN_FADE,
    TOWN_MAP_APP_STATE_EXIT,
    TOWN_MAP_APP_STATE_CLEANUP,
};

typedef struct TownMapAppFunctionSet {
    TownMapAppFunc initResources;
    TownMapAppFunc displayGraphics;
    TownMapAppFunc fadeScreensAppEnter;
    TownMapAppFunc fadeScreensAppExit;
    TownMapAppFunc handleInput;
    TownMapAppFunc updateGraphics;
    TownMapAppFunc updateSprites;
    TownMapAppFunc freeResources;
    TownMapAppFunc vBlankCB;
} TownMapAppFunctionSet;

static void TownMapAppVBlankCB(void *appData);
static void SetVRAMBanks(void);
BOOL InitDefaultAppResources(TownMapAppData *appData);
void InitBGLayers(TownMapAppData *appData, BgConfig *bgConfig);
void LoadBGGraphics(TownMapAppData *appData);
void FreeTilemapFiles(TownMapAppData *appData);
void FreeDefaultAppResources(TownMapAppData *appData);
void UpdateGraphics(TownMapAppData *appData);
enum TownMapAppState InitAppResources(TownMapAppData *appData);
enum TownMapAppState DisplayGraphics(TownMapAppData *appData);
enum TownMapAppState CheckAppEnterScreenFadeDone(TownMapAppData *appData);
enum TownMapAppState HandlePlayerInput(TownMapAppData *appData);
enum TownMapAppState CheckAppExitScreenFadeDone(TownMapAppData *appData);
enum TownMapAppState FreeAppResources(TownMapAppData *appData);

extern const TownMapAppFunctionSet sAppFunctionSets[NUM_TOWN_MAP_MODES];

BOOL TownMap_Init(ApplicationManager *appMan, int *unused);

BOOL TownMap_Main(ApplicationManager *appMan, int *unused);

BOOL TownMap_Exit(ApplicationManager *appMan, int *unused);

void TownMapAppVBlankCB(void *_appData);

void SetVRAMBanks(void);

BOOL InitDefaultAppResources(TownMapAppData *appData);

void FreeDefaultAppResources(TownMapAppData *appData)
{
    DisableTouchPad();
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ, FALSE);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ, FALSE);
    SetVBlankCallback(NULL, NULL);
    DisableHBlank();

    TownMap_FreeSpriteSystem(appData);
    FreeTilemapFiles(appData);

    for (int layer = BG_LAYER_MAIN_0; layer < BG_LAYER_MAX; layer++) {
        Bg_FreeTilemapBuffer(appData->bgConfig, layer);
    }

    Heap_Free(appData->bgConfig);
    TownMap_FreeBlocks(appData->mapBlockList);
    MainMapMatrixData_Free(appData->mainMapMatrixData);
    String_Free(appData->hoveredMapName);
    MessageLoader_Free(appData->townMapStrings);
    MessageLoader_Free(appData->locationNames);
}

void UpdateGraphics(TownMapAppData *appData)
{
    sAppFunctionSets[appData->mode].updateSprites(appData);
    TownMap_DrawSprites(appData);
}

void InitBGLayers(TownMapAppData *appData, BgConfig *bgConfig)
{
    GraphicsModes graphicsModes = {
        .displayMode = GX_DISPMODE_GRAPHICS,
        .mainBgMode = GX_BGMODE_0,
        .subBgMode = GX_BGMODE_0,
        .bg0As2DOr3D = GX_BG0_AS_2D
    };

    SetAllGraphicsModes(&graphicsModes);

    BgTemplate bgTemplates[BG_LAYER_MAX] = {
        [BG_LAYER_MAIN_0] = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        [BG_LAYER_MAIN_1] = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf000,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        [BG_LAYER_MAIN_2] = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xe800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        [BG_LAYER_MAIN_3] = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xe000,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        [BG_LAYER_SUB_0] = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf800,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        [BG_LAYER_SUB_1] = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf000,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        [BG_LAYER_SUB_2] = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x2000,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_512x512,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xd000,
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 2,
            .areaOver = 0,
            .mosaic = FALSE,
        },
        [BG_LAYER_SUB_3] = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x2000,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_512x512,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xb000,
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE,
        },
    };

    int layer = BG_LAYER_MAIN_0;

    for (int i = BG_LAYER_MAIN_0; i < BG_LAYER_MAX; i++) {
        Bg_InitFromTemplate(bgConfig, layer, &(bgTemplates[i]), BG_TYPE_STATIC);
        Bg_ClearTilemap(bgConfig, layer++);
    }

    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, appData->heapID);
    Bg_ClearTilesRange(BG_LAYER_MAIN_1, 32, 0, appData->heapID);
    Bg_ClearTilesRange(BG_LAYER_MAIN_2, 32, 0, appData->heapID);
    Bg_ClearTilesRange(BG_LAYER_MAIN_3, 32, 0, appData->heapID);
    Bg_ClearTilesRange(BG_LAYER_SUB_0, 32, 0, appData->heapID);
    Bg_ClearTilesRange(BG_LAYER_SUB_1, 32, 0, appData->heapID);
    Bg_ClearTilesRange(BG_LAYER_SUB_2, 32, 0, appData->heapID);
    Bg_ClearTilesRange(BG_LAYER_SUB_3, 32, 0, appData->heapID);
}

void LoadBGGraphics(TownMapAppData *appData)
{
    NARC *townMapGraphicsNarc = NARC_ctor(NARC_INDEX_GRAPHIC__TMAP_GRA, appData->heapID);

    App_LoadGraphicMember(appData->bgConfig, appData->heapID, townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, top_screen_map_tiles_NCGR, BG_LAYER_MAIN_1, GRAPHICSMEMBER_TILES, 0, 0);
    App_LoadGraphicMember(appData->bgConfig, appData->heapID, townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, bottom_screen_map_tiles_NCGR, BG_LAYER_SUB_2, GRAPHICSMEMBER_TILES, 0, 0);
    App_LoadGraphicMember(appData->bgConfig, appData->heapID, townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, bottom_screen_button_tiles_NCGR, BG_LAYER_SUB_1, GRAPHICSMEMBER_TILES, 0, 0);

    App_LoadGraphicMember(appData->bgConfig, appData->heapID, townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, top_screen_map_NCLR, BG_LAYER_MAIN_0, GRAPHICSMEMBER_PALETTE, 0, 0);
    App_LoadGraphicMember(appData->bgConfig, appData->heapID, townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, bottom_screen_bg_NCLR, BG_LAYER_SUB_0, GRAPHICSMEMBER_PALETTE, 0, 0);

    appData->topScreenMapFile = App_LoadScreenData(townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, top_screen_region_map_tilemap_NSCR, &appData->fullScreenMap, appData->heapID);
    appData->topScreenBGFile = App_LoadScreenData(townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, top_screen_region_bg_tilemap_NSCR, &appData->fullScreenBG, appData->heapID);
    appData->hiddenLocationsBGFile = App_LoadScreenData(townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, hidden_locations_top_screen_NSCR, &appData->hiddenLocationsFullScreenMapGraphics, appData->heapID);
    appData->zoomedInBGFile = App_LoadScreenData(townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, bottom_screen_region_bg_tilemap_NSCR, &appData->zoomedInBG, appData->heapID);
    appData->zoomedInMapFile = App_LoadScreenData(townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, bottom_screen_region_map_tilemap_NSCR, &appData->zoomedInMap, appData->heapID);
    appData->zoomButtonStatesFile = App_LoadScreenData(townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, zoom_button_states_NSCR, &appData->zoomButtonStates, appData->heapID);
    appData->zoomButtonScreenFile = App_LoadScreenData(townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, bottom_screen_zoom_button_screen_NSCR, &appData->zoomButtonScreen, appData->heapID);
    appData->hiddenLocationsMapFile = App_LoadScreenData(townMapGraphicsNarc, NARC_INDEX_GRAPHIC__TMAP_GRA, hidden_location_bottom_screen_NSCR, &appData->hiddenLocationsZoomedInMapGraphics, appData->heapID);

    NARC_dtor(townMapGraphicsNarc);
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(15), appData->heapID);
    Font_LoadTextPalette(PAL_LOAD_SUB_BG, PLTT_OFFSET(15), appData->heapID);
}

void FreeTilemapFiles(TownMapAppData *appData)
{
    Heap_Free(appData->hiddenLocationsMapFile);
    Heap_Free(appData->zoomButtonScreenFile);
    Heap_Free(appData->zoomButtonStatesFile);
    Heap_Free(appData->zoomedInMapFile);
    Heap_Free(appData->zoomedInBGFile);
    Heap_Free(appData->hiddenLocationsBGFile);
    Heap_Free(appData->topScreenBGFile);
    Heap_Free(appData->topScreenMapFile);
}

enum TownMapAppState InitAppResources(TownMapAppData *appData)
{
    if (InitDefaultAppResources(appData) != TRUE) {
        return TOWN_MAP_APP_STATE_INIT_RESOURCES;
    }

    sAppFunctionSets[appData->mode].initResources(appData);
    return TOWN_MAP_APP_STATE_DISPLAY_GRAPHICS;
}

enum TownMapAppState DisplayGraphics(TownMapAppData *appData)
{
    if (sAppFunctionSets[appData->mode].displayGraphics(appData) != TRUE) {
        return TOWN_MAP_APP_STATE_DISPLAY_GRAPHICS;
    }

    sAppFunctionSets[appData->mode].fadeScreensAppEnter(appData);
    return TOWN_MAP_APP_STATE_WAIT_ENTER_SCREEN_FADE;
}

enum TownMapAppState CheckAppEnterScreenFadeDone(TownMapAppData *appData)
{
    if (!IsScreenFadeDone()) {
        return TOWN_MAP_APP_STATE_WAIT_ENTER_SCREEN_FADE;
    }

    return TOWN_MAP_APP_STATE_MAIN_LOOP;
}

enum TownMapAppState HandlePlayerInput(TownMapAppData *appData)
{
    if (appData->inputHandler(appData) != TRUE) {
        sAppFunctionSets[appData->mode].updateGraphics(appData);
        return TOWN_MAP_APP_STATE_MAIN_LOOP;
    }

    sAppFunctionSets[appData->mode].fadeScreensAppExit(appData);
    return TOWN_MAP_APP_STATE_WAIT_EXIT_SCREEN_FADE;
}

enum TownMapAppState CheckAppExitScreenFadeDone(TownMapAppData *appData)
{
    if (IsScreenFadeDone()) {
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_NONE, GX_BLEND_PLANEMASK_NONE, 31, 0);
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        ResetVisibleHardwareWindows(DS_SCREEN_MAIN);
        ResetVisibleHardwareWindows(DS_SCREEN_SUB);
        return TOWN_MAP_APP_STATE_CLEANUP;
    }

    sAppFunctionSets[appData->mode].updateGraphics(appData);
    return TOWN_MAP_APP_STATE_WAIT_EXIT_SCREEN_FADE;
}

enum TownMapAppState FreeAppResources(TownMapAppData *appData)
{
    sAppFunctionSets[appData->mode].freeResources(appData);

    FreeDefaultAppResources(appData);
    return TOWN_MAP_APP_STATE_EXIT;
}
