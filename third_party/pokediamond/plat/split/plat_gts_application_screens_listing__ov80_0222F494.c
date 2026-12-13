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

void GTSListing_InitBgLayers(BgConfig *bgConfig);
static void GTSListing_FreeBgLayers(BgConfig *bgConfig);
static void GTSListing_LoadGraphics(GTSApplicationState *appState);
static void GTSListing_InitWindows(GTSApplicationState *appState);
static void GTSListing_RemoveWindows(GTSApplicationState *appState);
static void GTSListing_AllocState(GTSApplicationState *appState);
static void GTSListing_FreeState(GTSApplicationState *appState);
static void GTSListing_InitSprites(GTSApplicationState *appState);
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

void GTSListing_InitBgLayers(BgConfig *bgConfig)
{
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

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_0, &mainWindowTemplate, 0);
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

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &mainBgTemplate, 0);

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

    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &mainBgOverlayTemplate, 0);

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

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_0, &subWindowTemplate, 0);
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

    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_1, &subBgTemplate, 0);
    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_62);
    Bg_ClearTilesRange(BG_LAYER_SUB_0, 32, 0, HEAP_ID_62);
}

void GTSListing_FreeBgLayers(BgConfig *bgConfig);

void GTSListing_LoadGraphics(GTSApplicationState *appState);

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
