#include "gts_application/screens/search_listing.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "gts_application/application.h"
#include "gts_application/avatar.h"
#include "gts_application/gts.h"
#include "gts_application/screens/deposit.h"
#include "gts_application/screens/listing.h"
#include "gts_application/screens/wfc_init.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
#include "network_icon.h"
#include "pokemon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/gts.h"

void GTSSearchListing_InitBgLayers(BgConfig *bgConfig);
void GTSSearchListing_FreeBgLayers(BgConfig *bgConfig);
static void GTSSearchListing_InitGraphics(GTSApplicationState *appState);
static void GTSSearchListing_InitWindows(GTSApplicationState *appState);
void GTSSearchListing_RemoveWindows(GTSApplicationState *appState);
static void GTSSearchListing_InitStrings(GTSApplicationState *appState);
void GTSSearchListing_FreeStrings(GTSApplicationState *appState);
static void GTSSearchListing_InitSprites(GTSApplicationState *appState);
void GTSSearchListing_FreeSprites(GTSApplicationState *appState);
static int GTSSearchListing_WaitFadeIn(GTSApplicationState *appState);
static int GTSSearchListing_HandleInput(GTSApplicationState *appState);
static int GTSSearchListing_FadeAndExit(GTSApplicationState *appState);
static int GTSSearchListing_WaitForText(GTSApplicationState *appState);
static int GTSSearchListing_ShowConfirmationMenu(GTSApplicationState *appState);
static int GTSSearchListing_HandleConfirmationMenu(GTSApplicationState *appState);
static int GTSSearchListing_UpdateInfoPanel(GTSApplicationState *appState);
static void GTSSearchListing_RefreshInfoPanel(GTSApplicationState *appState);
static void GTSSearchListing_DrawTabHeaders(MessageLoader *messageLoader, Window windows[]);
static void GTSSearchListing_ShowMessage(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);
static void GTSSearchListing_DrawRequirementsInfo(Window *window, MessageLoader *gtsMessageLoader, MessageLoader *speciesMessageLoader, GTSPokemonRequirements *requirements);
static void GTSSearchListing_DrawTrainerLocationText(Window *window, String *countryString, String *cityString);

extern int (*sGTSSearchListingStateHandlers[])(GTSApplicationState *appState);

int GTSApplication_SearchListing_Init(GTSApplicationState *appState, int unused);

int GTSApplication_SearchListing_Main(GTSApplicationState *appState, int unused)
{
    return (*sGTSSearchListingStateHandlers[appState->currentScreenInstruction])(appState);
}

int GTSApplication_SearchListing_Exit(GTSApplicationState *appState, int unused)
{
    GTSSearchListing_FreeSprites(appState);
    GTSSearchListing_FreeStrings(appState);
    GTSSearchListing_RemoveWindows(appState);
    GTSSearchListing_FreeBgLayers(appState->bgConfig);
    GTSApplication_MoveToNextScreen(appState);

    return GTS_LOOP_STATE_INIT;
}

void GTSSearchListing_InitBgLayers(BgConfig *bgConfig);

void GTSSearchListing_FreeBgLayers(BgConfig *bgConfig);

void GTSSearchListing_InitGraphics(GTSApplicationState *appState);

void GTSSearchListing_InitSprites(GTSApplicationState *appState);

void GTSSearchListing_FreeSprites(GTSApplicationState *appState);

extern const int sWindowLayouts[12][4];

void GTSSearchListing_InitWindows(GTSApplicationState *appState);

void GTSSearchListing_RemoveWindows(GTSApplicationState *appState);

void GTSSearchListing_InitStrings(GTSApplicationState *appState);

void GTSSearchListing_FreeStrings(GTSApplicationState *appState);

int GTSSearchListing_WaitFadeIn(GTSApplicationState *appState);

int GTSSearchListing_HandleInput(GTSApplicationState *appState);

int GTSSearchListing_FadeAndExit(GTSApplicationState *appState);

int GTSSearchListing_ShowConfirmationMenu(GTSApplicationState *appState);

int GTSSearchListing_HandleConfirmationMenu(GTSApplicationState *appState);

void GTSSearchListing_RefreshInfoPanel(GTSApplicationState *appState);

int GTSSearchListing_UpdateInfoPanel(GTSApplicationState *appState);

int GTSSearchListing_WaitForText(GTSApplicationState *appState);

void GTSSearchListing_ShowMessage(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);

void GTSSearchListing_DrawTabHeaders(MessageLoader *messageLoader, Window windows[]);

void GTSSearchListing_DrawRequirementsInfo(Window *window, MessageLoader *gtsMessageLoader, MessageLoader *speciesMessageLoader, GTSPokemonRequirements *requirements);

void GTSSearchListing_DrawTrainerLocationText(Window *window, String *countryString, String *cityString);
