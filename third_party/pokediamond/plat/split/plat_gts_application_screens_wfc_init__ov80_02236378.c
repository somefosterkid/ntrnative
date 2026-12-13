#include "gts_application/screens/wfc_init.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "constants/net.h"

#include "gts_application/application.h"
#include "gts_application/gts.h"
#include "gts_application/networking.h"
#include "nintendo_wfc/main.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "inlines.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "system_data.h"
#include "text.h"
#include "unk_02030CE8.h"
#include "wifi_list.h"

#include "res/text/bank/gts.h"
#include "res/text/bank/unk_0674.h"
#include "res/text/bank/unk_0695.h"

void GTSWFCInit_InitBackground(BgConfig *bgConfig);
static void GTSWFCInit_CleanupBackground(BgConfig *bgConfig);
static void GTSWFCInit_InitGraphics(GTSApplicationState *appState);
static void GTSWFCInit_InitText(GTSApplicationState *appState);
static void GTSWFCInit_CleanupWindows(GTSApplicationState *appState);
static void GTSWFCInit_InitTitle(GTSApplicationState *appState);
static void GTSWFCInit_CleanupStrings(GTSApplicationState *appState);
static void GTSWFCInit_DisplayNetworkError(GTSApplicationState *appState, int messageId);
static void GTSWFCInit_DisplayErrorCode(GTSApplicationState *appState, int errorCode, int visibleErrorCode);
static int GTSWFCInit_AskToSetupConnection(GTSApplicationState *appState);
static int GTSWFCInit_ProcessSetupConfirmation(GTSApplicationState *appState);
static int GTSWFCInit_RestartOrExit(GTSApplicationState *appState);
static int GTSWFCInit_Connect(GTSApplicationState *appState);
static int GTSWFCInit_CheckConnection(GTSApplicationState *appState);
static int GTSWFCInit_GetDWCKey(GTSApplicationState *appState);
static int GTSWFCInit_ConnectToRemoteServer(GTSApplicationState *appState);
static int GTSWFCInit_SetProfileRequest(GTSApplicationState *appState);
static int GTSWFCInit_SetProfileResponse(GTSApplicationState *appState);
static int GTSWFCInit_ExitScreen(GTSApplicationState *appState);
static int GTSWFCInit_HandleRetryMenuInput(GTSApplicationState *appState);
static int GTSWFCInit_WaitForText(GTSApplicationState *appState);
static int GTSWFCInit_WaitForTextThenYesNoMenu(GTSApplicationState *appState);
static int GTSWFCInit_FatalError(GTSApplicationState *appState);
static int GTSWFCInit_FatalErrorDisconnectMessage(GTSApplicationState *appState);
static int GTSWFCInit_WaitForServerResponse(GTSApplicationState *appState);
static int GTSWFCInit_AskToDisconnect(GTSApplicationState *appState);
static int GTSWFCInit_ShowDisconnectingMessage(GTSApplicationState *appState);
static int GTSWFCInit_CleanupNetworking(GTSApplicationState *appState);
static int GTSWFCInit_ShowDisconnectedMessage(GTSApplicationState *appState);
static int GTSWFCInit_WaitForTextDelayed(GTSApplicationState *appState);
static int GTSWFCInit_Authenticate(GTSApplicationState *appState);
static int GTSWFCInit_CheckAuthentication(GTSApplicationState *appState);
static int GTSWFCInit_ShowNetworkError(GTSApplicationState *appState);
static int GTSWFCInit_RestartConnection(GTSApplicationState *appState);
static int Text_CalcAlignedX(Window *window, String *string, int x, int centered, TextColor textColor, int font);

extern int (*sGTSWFCInitScreenStates[])(GTSApplicationState *);

int GTSApplication_WFC_Init(GTSApplicationState *appState, int unused);

int GTSApplication_WFCInit_Main(GTSApplicationState *appState, int unused);

int GTSApplication_WFCInit_Exit(GTSApplicationState *appState, int unused);

void GTSWFCInit_InitBackground(BgConfig *bgConfig)
{
    BgTemplate main0Template = {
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

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_0, &main0Template, BG_TYPE_STATIC);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, FALSE);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_0);

    BgTemplate main1Template = {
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

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &main1Template, BG_TYPE_STATIC);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, FALSE);

    BgTemplate sub0Template = {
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

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_0, &sub0Template, BG_TYPE_STATIC);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, FALSE);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_0);

    BgTemplate sub1Template = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xd800,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_1, &sub1Template, BG_TYPE_STATIC);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, FALSE);

    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_62);
    Bg_ClearTilesRange(4, 32, 0, HEAP_ID_62);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, FALSE);
}

void GTSWFCInit_CleanupBackground(BgConfig *bgConfig);

void GTSWFCInit_InitGraphics(GTSApplicationState *appState);

void GTSWFCInit_InitText(GTSApplicationState *appState);

void GTSWFCInit_CleanupWindows(GTSApplicationState *appState);

void GTSWFCInit_InitTitle(GTSApplicationState *appState);

void GTSWFCInit_CleanupStrings(GTSApplicationState *appState);

int GTSWFCInit_AskToSetupConnection(GTSApplicationState *appState);

int GTSWFCInit_ProcessSetupConfirmation(GTSApplicationState *appState);

int GTSWFCInit_AskToDisconnect(GTSApplicationState *appState);

int GTSWFCInit_RestartOrExit(GTSApplicationState *appState);

int GTSWFCInit_ShowDisconnectingMessage(GTSApplicationState *appState);

int GTSWFCInit_CleanupNetworking(GTSApplicationState *appState);

int GTSWFCInit_ShowDisconnectedMessage(GTSApplicationState *appState);

int GTSWFCInit_Connect(GTSApplicationState *appState);

int GTSWFCInit_CheckConnection(GTSApplicationState *appState);

int GTSWFCInit_Authenticate(GTSApplicationState *appState);

int GTSWFCInit_CheckAuthentication(GTSApplicationState *appState);

int GTSWFCInit_GetDWCKey(GTSApplicationState *appState);

int GTSWFCInit_ConnectToRemoteServer(GTSApplicationState *appState);

int GTSWFCInit_WaitForServerResponse(GTSApplicationState *appState);

int GTSWFCInit_SetProfileRequest(GTSApplicationState *appState);

int GTSWFCInit_SetProfileResponse(GTSApplicationState *appState);

int GTSWFCInit_ShowNetworkError(GTSApplicationState *appState);

int GTSWFCInit_RestartConnection(GTSApplicationState *appState);

int GTSWFCInit_ExitScreen(GTSApplicationState *appState);

int GTSWFCInit_HandleRetryMenuInput(GTSApplicationState *appState);

int GTSWFCInit_FatalError(GTSApplicationState *appState);

int GTSWFCInit_FatalErrorDisconnectMessage(GTSApplicationState *appState);

int GTSWFCInit_WaitForText(GTSApplicationState *appState);

int GTSWFCInit_WaitForTextDelayed(GTSApplicationState *appState);

int GTSWFCInit_WaitForTextThenYesNoMenu(GTSApplicationState *appState);

void GTSApplication_DisplayStatusMessage(GTSApplicationState *appState, MessageLoader *messageLoader, int messageId, int textSpeed, u16 unused);

int Text_CalcAlignedX(Window *window, String *string, int x, int centered, TextColor textColor, int font);

void Window_DrawAlignedMessageText(Window *window, String *string, int x, int y, int alignment, TextColor textColor);

void Window_DrawAlignedSystemText(Window *window, String *string, int x, int y, int centered, TextColor textColor);

void GTSApplication_InitNetworkIcon(GTSApplicationState *appState);

void GTSWFCInit_DisplayNetworkError(GTSApplicationState *appState, int messageId);

void GTSWFCInit_DisplayErrorCode(GTSApplicationState *appState, int errorCode, int visibleErrorCode);
