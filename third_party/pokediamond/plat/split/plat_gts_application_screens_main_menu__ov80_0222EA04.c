#include "gts_application/screens/main_menu.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "gts_application/application.h"
#include "gts_application/avatar.h"
#include "gts_application/gts.h"
#include "gts_application/screens/wfc_init.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"

#include "res/text/bank/gts.h"

void GTSMainMenu_InitBgLayers(BgConfig *bgConfig);
static void GTSMainMenu_FreeBgLayers(BgConfig *bgConfig);
static void GTSMainMenu_InitGraphics(GTSApplicationState *appState);
static void GTSMainMenu_InitCursor(GTSApplicationState *appState);
static void GTSMainMenu_DeleteCursor(GTSApplicationState *appState);
static void GTSMainMenu_InitMenu(GTSApplicationState *appState);
static void GTSMainMenu_RemoveWindows(GTSApplicationState *appState);
static void GTSMainMenu_LoadTitle(GTSApplicationState *appState);
static void GTSMainMenu_CleanupStrings(GTSApplicationState *appState);
static int GTSMainMenu_WaitUntilFinishedMoving(GTSApplicationState *appState);
static int GTSMainMenu_QueueFadeIn(GTSApplicationState *appState);
static int GTSMainMenu_BeginFadeIn(GTSApplicationState *appState);
static int GTSMainMenu_WaitFadeIn1(GTSApplicationState *appState);
static int GTSMainMenu_WaitFadeIn2(GTSApplicationState *appState);
static int GTSMainMenu_SetupBottomWindowQuestion(GTSApplicationState *appState);
static int GTSMainMenu_HandleInput(GTSApplicationState *appState);
static int GTSMainMenu_FadeAndExit(GTSApplicationState *appState);
static int GTSMainMenu_ShowConfirmationMenu(GTSApplicationState *appState);
static int GTSMainMenu_HandleConfirmationMenu(GTSApplicationState *appState);
static int GTSMainMenu_WaitForTextPrinter(GTSApplicationState *appState);
static int GTSMainMenu_WaitForMessageWithDelay(GTSApplicationState *appState);
static int GTSMainMenu_BeginLogoutAnimation(GTSApplicationState *appState);
static int GTSMainMenu_WaitLogoutAnimation(GTSApplicationState *appState);
static void GTSMainMenu_RenderMenuButtons(GTSApplicationState *appState);
static void GTSMainMenu_SetBottomWindowText(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);
static void GTSMainMenu_ShowConfirmationWindow(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);
static void GTSMainMenu_HideLayersAndCursor(GTSApplicationState *appState);

extern int (*sGTSMainMenuScreenStates[])(GTSApplicationState *);

int GTSApplication_MainMenu_Init(GTSApplicationState *appState, int unused1);

int GTSApplication_MainMenu_Main(GTSApplicationState *appState, int unused);

int GTSApplication_MainMenu_Exit(GTSApplicationState *appState, int unused);

void GTSMainMenu_InitBgLayers(BgConfig *bgConfig)
{
    GraphicsModes graphicsModes = {
        .displayMode = GX_DISPMODE_GRAPHICS,
        .mainBgMode = GX_BGMODE_0,
        .subBgMode = GX_BGMODE_0,
        .bg0As2DOr3D = GX_BG0_AS_2D,
    };

    SetAllGraphicsModes(&graphicsModes);

    BgTemplate mainWindowTemplate = {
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
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_0, &mainWindowTemplate, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_0);

    BgTemplate mainBgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &mainBgTemplate, BG_TYPE_STATIC);

    BgTemplate mainBgOverlayTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe800,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &mainBgOverlayTemplate, BG_TYPE_STATIC);

    BgTemplate subWindowTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_0, &subWindowTemplate, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_0);

    BgTemplate subBgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_256,
        .screenBase = GX_BG_SCRBASE_0xe000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_1, &subBgTemplate, BG_TYPE_STATIC);

    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_62);
    Bg_ClearTilesRange(BG_LAYER_SUB_0, 32, 0, HEAP_ID_62);

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, TRUE);
}

void GTSMainMenu_FreeBgLayers(BgConfig *bgConfig);

void GTSMainMenu_HideLayersAndCursor(GTSApplicationState *appState);

void GTSMainMenu_InitGraphics(GTSApplicationState *appState);

extern const u16 sMainMenuCursorPositions[3][2];

void GTSMainMenu_InitCursor(GTSApplicationState *appState);

void GTSMainMenu_DeleteCursor(GTSApplicationState *appState);

void GTSMainMenu_InitMenu(GTSApplicationState *appState);

void GTSMainMenu_RemoveWindows(GTSApplicationState *appState);

void GTSMainMenu_LoadTitle(GTSApplicationState *appState);

void GTSMainMenu_CleanupStrings(GTSApplicationState *appState);

int GTSMainMenu_WaitUntilFinishedMoving(GTSApplicationState *appState);

int GTSMainMenu_QueueFadeIn(GTSApplicationState *appState);

int GTSMainMenu_BeginFadeIn(GTSApplicationState *appState);

int GTSMainMenu_WaitFadeIn1(GTSApplicationState *appState);

int GTSMainMenu_WaitFadeIn2(GTSApplicationState *appState);

int GTSMainMenu_SetupBottomWindowQuestion(GTSApplicationState *appState);

int GTSMainMenu_HandleInput(GTSApplicationState *appState);

int GTSMainMenu_BeginLogoutAnimation(GTSApplicationState *appState);

int GTSMainMenu_WaitLogoutAnimation(GTSApplicationState *appState);

int GTSMainMenu_FadeAndExit(GTSApplicationState *appState);

int GTSMainMenu_ShowConfirmationMenu(GTSApplicationState *appState);

int GTSMainMenu_HandleConfirmationMenu(GTSApplicationState *appState);

int GTSMainMenu_WaitForTextPrinter(GTSApplicationState *appState);

int GTSMainMenu_WaitForMessageWithDelay(GTSApplicationState *appState);

extern const int sGTSMainMenuOptions[2][3];

void GTSMainMenu_RenderMenuButtons(GTSApplicationState *appState);

void GTSMainMenu_SetBottomWindowText(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);

void GTSMainMenu_ShowConfirmationWindow(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);

void GTSApplication_MainMenu_RenderButton(Window *window, MessageLoader *gtsMessageLoader, int messageId, u16 tile);

void GTS_LoadSubScreenGraphics(GTSApplicationState *appState);
