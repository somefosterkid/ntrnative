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
void GTSWFCInit_CleanupBackground(BgConfig *bgConfig);
static void GTSWFCInit_InitGraphics(GTSApplicationState *appState);
static void GTSWFCInit_InitText(GTSApplicationState *appState);
void GTSWFCInit_CleanupWindows(GTSApplicationState *appState);
void GTSWFCInit_InitTitle(GTSApplicationState *appState);
void GTSWFCInit_CleanupStrings(GTSApplicationState *appState);
void GTSWFCInit_DisplayNetworkError(GTSApplicationState *appState, int messageId);
void GTSWFCInit_DisplayErrorCode(GTSApplicationState *appState, int errorCode, int visibleErrorCode);
int GTSWFCInit_AskToSetupConnection(GTSApplicationState *appState);
int GTSWFCInit_ProcessSetupConfirmation(GTSApplicationState *appState);
int GTSWFCInit_RestartOrExit(GTSApplicationState *appState);
int GTSWFCInit_Connect(GTSApplicationState *appState);
int GTSWFCInit_CheckConnection(GTSApplicationState *appState);
int GTSWFCInit_GetDWCKey(GTSApplicationState *appState);
static int GTSWFCInit_ConnectToRemoteServer(GTSApplicationState *appState);
static int GTSWFCInit_SetProfileRequest(GTSApplicationState *appState);
static int GTSWFCInit_SetProfileResponse(GTSApplicationState *appState);
int GTSWFCInit_ExitScreen(GTSApplicationState *appState);
int GTSWFCInit_HandleRetryMenuInput(GTSApplicationState *appState);
int GTSWFCInit_WaitForText(GTSApplicationState *appState);
int GTSWFCInit_WaitForTextThenYesNoMenu(GTSApplicationState *appState);
int GTSWFCInit_FatalError(GTSApplicationState *appState);
int GTSWFCInit_FatalErrorDisconnectMessage(GTSApplicationState *appState);
static int GTSWFCInit_WaitForServerResponse(GTSApplicationState *appState);
int GTSWFCInit_AskToDisconnect(GTSApplicationState *appState);
int GTSWFCInit_ShowDisconnectingMessage(GTSApplicationState *appState);
int GTSWFCInit_CleanupNetworking(GTSApplicationState *appState);
int GTSWFCInit_ShowDisconnectedMessage(GTSApplicationState *appState);
int GTSWFCInit_WaitForTextDelayed(GTSApplicationState *appState);
int GTSWFCInit_Authenticate(GTSApplicationState *appState);
int GTSWFCInit_CheckAuthentication(GTSApplicationState *appState);
int GTSWFCInit_ShowNetworkError(GTSApplicationState *appState);
int GTSWFCInit_RestartConnection(GTSApplicationState *appState);
int Text_CalcAlignedX(Window *window, String *string, int x, int centered, TextColor textColor, int font);

extern int (*sGTSWFCInitScreenStates[])(GTSApplicationState *);

int GTSApplication_WFC_Init(GTSApplicationState *appState, int unused);

int GTSApplication_WFCInit_Main(GTSApplicationState *appState, int unused);

int GTSApplication_WFCInit_Exit(GTSApplicationState *appState, int unused);

void GTSWFCInit_InitBackground(BgConfig *bgConfig);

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

int Text_CalcAlignedX(Window *window, String *string, int x, int centered, TextColor textColor, int font)
{
    int width = 0;

    switch (centered) {
    case 1:
        width = Font_CalcStringWidth(font, string, 0);
        x = ((window->width * 8) - width) / 2;
        break;
    case 2:
        width = Font_CalcStringWidth(font, string, 0);
        x = (window->width * 8) - width;
        break;
    }

    return x;
}

void Window_DrawAlignedMessageText(Window *window, String *string, int x, int y, int alignment, TextColor textColor)
{
    x = Text_CalcAlignedX(window, string, x, alignment, textColor, FONT_MESSAGE);
    Text_AddPrinterWithParamsAndColor(window, FONT_MESSAGE, string, x, y, TEXT_SPEED_INSTANT, textColor, NULL);
}

void Window_DrawAlignedSystemText(Window *window, String *string, int x, int y, int centered, TextColor textColor)
{
    x = Text_CalcAlignedX(window, string, x, centered, textColor, FONT_SYSTEM);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, x, y, TEXT_SPEED_INSTANT, textColor, NULL);
}

void GTSApplication_InitNetworkIcon(GTSApplicationState *appState)
{
    NetworkIcon_Init();
}

void GTSWFCInit_DisplayNetworkError(GTSApplicationState *appState, int messageId);

void GTSWFCInit_DisplayErrorCode(GTSApplicationState *appState, int errorCode, int visibleErrorCode);
