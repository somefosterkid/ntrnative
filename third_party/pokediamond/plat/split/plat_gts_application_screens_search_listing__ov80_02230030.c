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
void GTSSearchListing_InitGraphics(GTSApplicationState *appState);
void GTSSearchListing_InitWindows(GTSApplicationState *appState);
void GTSSearchListing_RemoveWindows(GTSApplicationState *appState);
void GTSSearchListing_InitStrings(GTSApplicationState *appState);
void GTSSearchListing_FreeStrings(GTSApplicationState *appState);
void GTSSearchListing_InitSprites(GTSApplicationState *appState);
void GTSSearchListing_FreeSprites(GTSApplicationState *appState);
int GTSSearchListing_WaitFadeIn(GTSApplicationState *appState);
int GTSSearchListing_HandleInput(GTSApplicationState *appState);
int GTSSearchListing_FadeAndExit(GTSApplicationState *appState);
int GTSSearchListing_WaitForText(GTSApplicationState *appState);
int GTSSearchListing_ShowConfirmationMenu(GTSApplicationState *appState);
int GTSSearchListing_HandleConfirmationMenu(GTSApplicationState *appState);
int GTSSearchListing_UpdateInfoPanel(GTSApplicationState *appState);
void GTSSearchListing_RefreshInfoPanel(GTSApplicationState *appState);
void GTSSearchListing_DrawTabHeaders(MessageLoader *messageLoader, Window windows[]);
void GTSSearchListing_ShowMessage(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2);
void GTSSearchListing_DrawRequirementsInfo(Window *window, MessageLoader *gtsMessageLoader, MessageLoader *speciesMessageLoader, GTSPokemonRequirements *requirements);
void GTSSearchListing_DrawTrainerLocationText(Window *window, String *countryString, String *cityString);

extern int (*sGTSSearchListingStateHandlers[])(GTSApplicationState *appState);

int GTSApplication_SearchListing_Init(GTSApplicationState *appState, int unused);

int GTSApplication_SearchListing_Main(GTSApplicationState *appState, int unused);

int GTSApplication_SearchListing_Exit(GTSApplicationState *appState, int unused);

void GTSSearchListing_InitBgLayers(BgConfig *bgConfig);

void GTSSearchListing_FreeBgLayers(BgConfig *bgConfig)
{
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_SUB_1);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_SUB_0);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(bgConfig, BG_LAYER_MAIN_0);
}

void GTSSearchListing_InitGraphics(GTSApplicationState *appState)
{
    BgConfig *bgConfig = appState->bgConfig;

    Font_LoadScreenIndicatorsPalette(0, 13 * 0x20, HEAP_ID_62);
    LoadMessageBoxGraphics(bgConfig, BG_LAYER_MAIN_0, 1, 10, Options_Frame(appState->playerData->options), HEAP_ID_62);
    LoadStandardWindowGraphics(bgConfig, BG_LAYER_MAIN_0, 1 + SCROLLING_MESSAGE_BOX_TILE_COUNT, 11, 0, HEAP_ID_62);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__WORLDTRADE, 17, bgConfig, 1, 0, 16 * 5 * 0x20, 1, HEAP_ID_62);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__WORLDTRADE, 7, 0, 0, 16 * 3 * 2, HEAP_ID_62);
}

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
