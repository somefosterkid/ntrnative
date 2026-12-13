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
void GTSMainMenu_FreeBgLayers(BgConfig *bgConfig);
void GTSMainMenu_InitGraphics(GTSApplicationState *appState);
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
int GTSMainMenu_FadeAndExit(GTSApplicationState *appState);
int GTSMainMenu_ShowConfirmationMenu(GTSApplicationState *appState);
int GTSMainMenu_HandleConfirmationMenu(GTSApplicationState *appState);
int GTSMainMenu_WaitForTextPrinter(GTSApplicationState *appState);
int GTSMainMenu_WaitForMessageWithDelay(GTSApplicationState *appState);
int GTSMainMenu_BeginLogoutAnimation(GTSApplicationState *appState);
int GTSMainMenu_WaitLogoutAnimation(GTSApplicationState *appState);
void GTSMainMenu_RenderMenuButtons(GTSApplicationState *appState);
void GTSMainMenu_SetBottomWindowText(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);
void GTSMainMenu_ShowConfirmationWindow(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);
void GTSMainMenu_HideLayersAndCursor(GTSApplicationState *appState);

extern int (*sGTSMainMenuScreenStates[])(GTSApplicationState *);

int GTSApplication_MainMenu_Init(GTSApplicationState *appState, int unused1);

int GTSApplication_MainMenu_Main(GTSApplicationState *appState, int unused);

int GTSApplication_MainMenu_Exit(GTSApplicationState *appState, int unused);

void GTSMainMenu_InitBgLayers(BgConfig *bgConfig);

void GTSMainMenu_FreeBgLayers(BgConfig *bgConfig);

void GTSMainMenu_HideLayersAndCursor(GTSApplicationState *appState);

void GTSMainMenu_InitGraphics(GTSApplicationState *appState);

extern const u16 sMainMenuCursorPositions[3][2];

void GTSMainMenu_InitCursor(GTSApplicationState *appState);

void GTSMainMenu_DeleteCursor(GTSApplicationState *appState);

void GTSMainMenu_InitMenu(GTSApplicationState *appState)
{
    Window_Add(appState->bgConfig, &appState->titleWindow, 0, 1, 1, TITLE_WINDOW_TILE_WIDTH, TITLE_WINDOW_TILE_HEIGHT, 13, TITLE_WINDOW_BASE_TILE);
    Window_FillTilemap(&appState->titleWindow, 0x0);
    Text_AddPrinterWithParamsAndColor(&appState->titleWindow, FONT_MESSAGE, appState->title, 0, 2, TEXT_SPEED_INSTANT, TEXT_COLOR(15, 4, 0), NULL);

    for (int i = 0; i < 3; i++) {
        Window_Add(appState->bgConfig, &appState->menuButtonWindows[i], 1, 9, 6 + i * 5, 15, 2, 13, (16 * 6 + 1) + (15 * 2) * i);
        Window_FillTilemap(&appState->menuButtonWindows[i], 0x0);
    }

    Window_Add(appState->bgConfig, &appState->bottomInstructionWindow, 0, 2, 21, BOTTOM_WINDOW_TILE_WIDTH, BOTTOM_WINDOW_TILE_HEIGHT, 13, BOTTOM_WINDOW_BASE_TILE);
    Window_FillTilemap(&appState->bottomInstructionWindow, 0xf0f);
    Window_Add(appState->bgConfig, &appState->confirmationWindow, 0, 2, 19, 27, 4, 13, BOTTOM_WINDOW_BASE_TILE + BOTTOM_WINDOW_TILE_COUNT);
    Window_FillTilemap(&appState->confirmationWindow, 0xf0f);
}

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
