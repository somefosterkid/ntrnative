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

void TownMapAppVBlankCB(void *appData);
static void SetVRAMBanks(void);
static BOOL InitDefaultAppResources(TownMapAppData *appData);
static void InitBGLayers(TownMapAppData *appData, BgConfig *bgConfig);
static void LoadBGGraphics(TownMapAppData *appData);
static void FreeTilemapFiles(TownMapAppData *appData);
static void FreeDefaultAppResources(TownMapAppData *appData);
void UpdateGraphics(TownMapAppData *appData);
enum TownMapAppState InitAppResources(TownMapAppData *appData);
enum TownMapAppState DisplayGraphics(TownMapAppData *appData);
enum TownMapAppState CheckAppEnterScreenFadeDone(TownMapAppData *appData);
enum TownMapAppState HandlePlayerInput(TownMapAppData *appData);
enum TownMapAppState CheckAppExitScreenFadeDone(TownMapAppData *appData);
enum TownMapAppState FreeAppResources(TownMapAppData *appData);

extern const TownMapAppFunctionSet sAppFunctionSets[NUM_TOWN_MAP_MODES];

BOOL TownMap_Init(ApplicationManager *appMan, int *unused);

BOOL TownMap_Main(ApplicationManager *appMan, int *unused)
{
    TownMapAppData *appData = ApplicationManager_Data(appMan);

    switch (appData->mainAppState) {
    case TOWN_MAP_APP_STATE_INIT_RESOURCES:
        appData->mainAppState = InitAppResources(appData);
        break;
    case TOWN_MAP_APP_STATE_DISPLAY_GRAPHICS:
        appData->mainAppState = DisplayGraphics(appData);
        break;
    case TOWN_MAP_APP_STATE_WAIT_ENTER_SCREEN_FADE:
        appData->mainAppState = CheckAppEnterScreenFadeDone(appData);
        UpdateGraphics(appData);
        break;
    case TOWN_MAP_APP_STATE_MAIN_LOOP:
        appData->mainAppState = HandlePlayerInput(appData);
        UpdateGraphics(appData);
        break;
    case TOWN_MAP_APP_STATE_WAIT_EXIT_SCREEN_FADE:
        appData->mainAppState = CheckAppExitScreenFadeDone(appData);
        UpdateGraphics(appData);
        break;
    case TOWN_MAP_APP_STATE_CLEANUP:
        appData->mainAppState = FreeAppResources(appData);
        break;
    case TOWN_MAP_APP_STATE_EXIT:
        return TRUE;
    }

    return FALSE;
}

BOOL TownMap_Exit(ApplicationManager *appMan, int *unused)
{
    TownMapAppData *appData = ApplicationManager_Data(appMan);

    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_TOWN_MAP);

    return TRUE;
}

void TownMapAppVBlankCB(void *_appData);

void SetVRAMBanks(void);

BOOL InitDefaultAppResources(TownMapAppData *appData);

void FreeDefaultAppResources(TownMapAppData *appData);

void UpdateGraphics(TownMapAppData *appData);

void InitBGLayers(TownMapAppData *appData, BgConfig *bgConfig);

void LoadBGGraphics(TownMapAppData *appData);

void FreeTilemapFiles(TownMapAppData *appData);

enum TownMapAppState InitAppResources(TownMapAppData *appData);

enum TownMapAppState DisplayGraphics(TownMapAppData *appData);

enum TownMapAppState CheckAppEnterScreenFadeDone(TownMapAppData *appData);

enum TownMapAppState HandlePlayerInput(TownMapAppData *appData);

enum TownMapAppState CheckAppExitScreenFadeDone(TownMapAppData *appData);

enum TownMapAppState FreeAppResources(TownMapAppData *appData);
