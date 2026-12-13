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

int GTSApplication_MainMenu_Init(GTSApplicationState *appState, int unused1)
{
    GTSMainMenu_LoadTitle(appState);
    GTSMainMenu_InitBgLayers(appState->bgConfig);
    GTSMainMenu_InitGraphics(appState);
    GTSMainMenu_InitMenu(appState);
    GTSMainMenu_InitCursor(appState);
    GTSApplication_InitNetworkIcon(appState);
    GTSMainMenu_RenderMenuButtons(appState);

    Sound_SetSceneAndPlayBGM(SOUND_SCENE_FIELD, SEQ_BLD_BLD_GTC_sseq, 1);

    if (appState->hasPlayerDescended == FALSE) {
        GTSMainMenu_HideLayersAndCursor(appState);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_62);

        appState->currentScreenInstruction = GTS_MAINMENU_WAIT_UNTIL_FINISHED_MOVING;
        appState->hasPlayerDescended = TRUE;

        GTSAvatar_BeginLoginAnimation(appState, TrainerInfo_Gender(appState->playerData->trainerInfo));
    } else {
        if (appState->fadeBothScreens == TRUE) {
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_62);
        } else {
            StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_62);
        }

        appState->currentScreenInstruction = GTS_MAINMENU_SETUP_BOTTOM_WINDOW_QUESTION;
    }

    appState->fadeBothScreens = FALSE;
    return GTS_LOOP_STATE_WAIT_FADE;
}

int GTSApplication_MainMenu_Main(GTSApplicationState *appState, int unused);

int GTSApplication_MainMenu_Exit(GTSApplicationState *appState, int unused);

void GTSMainMenu_InitBgLayers(BgConfig *bgConfig);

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
