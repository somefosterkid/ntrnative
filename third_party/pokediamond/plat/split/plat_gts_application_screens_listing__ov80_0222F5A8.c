#include "gts_application/screens/listing.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "gts_application/application.h"
#include "gts_application/gts.h"
#include "gts_application/screens/deposit.h"
#include "gts_application/screens/select_pokemon.h"
#include "gts_application/screens/wfc_init.h"

#include "bg_window.h"
#include "character_sprite.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "heap.h"
#include "item.h"
#include "menu.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "network_icon.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"

#include "res/text/bank/gts.h"

static void GTSListing_InitBgLayers(BgConfig *bgConfig);
static void GTSListing_FreeBgLayers(BgConfig *bgConfig);
void GTSListing_LoadGraphics(GTSApplicationState *appState);
static void GTSListing_InitWindows(GTSApplicationState *appState);
static void GTSListing_RemoveWindows(GTSApplicationState *appState);
static void GTSListing_AllocState(GTSApplicationState *appState);
static void GTSListing_FreeState(GTSApplicationState *appState);
void GTSListing_InitSprites(GTSApplicationState *appState);
static void GTSListing_FreeSprites(GTSApplicationState *appState);
static void GTSListing_DrawWantedCriteria(GTSApplicationState *appState);
static int GTSListing_WaitFadeIn(GTSApplicationState *appState);
static int GTSListing_HandleInput(GTSApplicationState *appState);
static int GTSListing_BeginExit(GTSApplicationState *appState);
static int GTSListing_WaitForMessage(GTSApplicationState *appState);
static int GTSListing_WaitForMessageWithDelay(GTSApplicationState *appState);
static int GTSListing_ShowConfirmationMenu(GTSApplicationState *appState);
static int GTSListing_HandleConfirmationMenu(GTSApplicationState *appState);
static int GTSListing_ShowActionMenu(GTSApplicationState *appState);
static int GTSListing_HandleActionMenu(GTSApplicationState *appState);
static void GTSListing_ShowBottomMessage(GTSApplicationState *appState, int entr, int renderDelay, int unused1, u16 unused2, Pokemon *mon);

extern int (*sGTSListingStateHandlers[])(GTSApplicationState *);

int GTSApplication_Listing_Init(GTSApplicationState *appState, int unused);

int GTSApplication_Listing_Main(GTSApplicationState *appState, int unused);

int GTSApplication_Listing_Exit(GTSApplicationState *appState, int unused);

void GTSListing_InitBgLayers(BgConfig *bgConfig);

void GTSListing_FreeBgLayers(BgConfig *bgConfig);

void GTSListing_LoadGraphics(GTSApplicationState *appState)
{
    BgConfig *bgConfig = appState->bgConfig;

    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__WORLDTRADE, 7, 0, 0, 16 * 3 * 2, HEAP_ID_62);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__WORLDTRADE, 5, 4, 0, 16 * 8 * 2, HEAP_ID_62);
    Font_LoadScreenIndicatorsPalette(0, 13 * 0x20, HEAP_ID_62);
    LoadMessageBoxGraphics(bgConfig, BG_LAYER_MAIN_0, 1, 10, Options_Frame(appState->playerData->options), HEAP_ID_62);
    LoadStandardWindowGraphics(bgConfig, BG_LAYER_MAIN_0, 1 + SCROLLING_MESSAGE_BOX_TILE_COUNT, 11, 0, HEAP_ID_62);
    PokedexGraphics_LoadGraphicNarcCharacterData(NARC_INDEX_GRAPHIC__WORLDTRADE, 17, bgConfig, 1, 0, 16 * 5 * 0x20, 1, HEAP_ID_62);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__WORLDTRADE, 25, bgConfig, 1, 0, 32 * 24 * 2, 1, HEAP_ID_62);
    PokedexGraphics_LoadGraphicNarcCharacterData(NARC_INDEX_GRAPHIC__WORLDTRADE, 15, bgConfig, 5, 0, 32 * 21 * 0x40, 1, HEAP_ID_62);
    Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__WORLDTRADE, 31, bgConfig, 5, 0, 32 * 24 * 2, 1, HEAP_ID_62);
}

void GTSListing_InitSprites(GTSApplicationState *appState);

void GTSListing_FreeSprites(GTSApplicationState *appState);

extern const int sWindowLayouts[12][4];

void GTSListing_InitWindows(GTSApplicationState *appState);

void GTSListing_RemoveWindows(GTSApplicationState *appState);

void GTSListing_AllocState(GTSApplicationState *appState);

void GTSListing_FreeState(GTSApplicationState *appState);

int GTSListing_WaitFadeIn(GTSApplicationState *appState);

int GTSListing_HandleInput(GTSApplicationState *appState);

int GTSListing_BeginExit(GTSApplicationState *appState);

int GTSListing_ShowConfirmationMenu(GTSApplicationState *appState);

int GTSListing_HandleConfirmationMenu(GTSApplicationState *appState);

int GTSListing_ShowActionMenu(GTSApplicationState *appState);

int GTSListing_HandleActionMenu(GTSApplicationState *appState);

int GTSListing_WaitForMessage(GTSApplicationState *appState);

int GTSListing_WaitForMessageWithDelay(GTSApplicationState *appState);

void GTSListing_ShowBottomMessage(GTSApplicationState *appState, int messageId, int textSpeed, int unused1, u16 unused2, Pokemon *mon);

extern TextColor sGenderTextColors[3];

void GTS_DrawOfferedPokemonInfo(MessageLoader *msgLoader, MessageLoader *speciesMessageLoader, StringTemplate *template, Window windows[], BoxPokemon *boxMon, GTSPokemonCriteria *criteria);

void GTS_DrawTrainerInfo(MessageLoader *msgLoader, Window trainerNameWindows[], u16 *trainerName, Pokemon *mon, Window otNameWindows[]);

void GTS_LoadListingPokemonSprite(Pokemon *mon);

void GTSListing_DrawWantedCriteria(GTSApplicationState *appState);
