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
void GTSListing_FreeBgLayers(BgConfig *bgConfig);
void GTSListing_LoadGraphics(GTSApplicationState *appState);
void GTSListing_InitWindows(GTSApplicationState *appState);
void GTSListing_RemoveWindows(GTSApplicationState *appState);
void GTSListing_AllocState(GTSApplicationState *appState);
void GTSListing_FreeState(GTSApplicationState *appState);
void GTSListing_InitSprites(GTSApplicationState *appState);
void GTSListing_FreeSprites(GTSApplicationState *appState);
void GTSListing_DrawWantedCriteria(GTSApplicationState *appState);
int GTSListing_WaitFadeIn(GTSApplicationState *appState);
int GTSListing_HandleInput(GTSApplicationState *appState);
int GTSListing_BeginExit(GTSApplicationState *appState);
int GTSListing_WaitForMessage(GTSApplicationState *appState);
int GTSListing_WaitForMessageWithDelay(GTSApplicationState *appState);
int GTSListing_ShowConfirmationMenu(GTSApplicationState *appState);
int GTSListing_HandleConfirmationMenu(GTSApplicationState *appState);
int GTSListing_ShowActionMenu(GTSApplicationState *appState);
int GTSListing_HandleActionMenu(GTSApplicationState *appState);
void GTSListing_ShowBottomMessage(GTSApplicationState *appState, int entr, int renderDelay, int unused1, u16 unused2, Pokemon *mon);

extern int (*sGTSListingStateHandlers[])(GTSApplicationState *);

int GTSApplication_Listing_Init(GTSApplicationState *appState, int unused);

int GTSApplication_Listing_Main(GTSApplicationState *appState, int unused);

int GTSApplication_Listing_Exit(GTSApplicationState *appState, int unused);

void GTSListing_InitBgLayers(BgConfig *bgConfig);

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

void GTS_LoadListingPokemonSprite(Pokemon *mon)
{
    PokemonSpriteTemplate template;
    u8 *spriteData = Heap_Alloc(HEAP_ID_62, 0x20 * 10 * 10);

    Pokemon_BuildSpriteTemplate(&template, mon, 2);

    {
        int personality = Pokemon_GetValue(mon, MON_DATA_PERSONALITY, NULL);
        enum Species species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);

        CharacterSprite_LoadPokemonSpriteRect(template.narcID, template.character, HEAP_ID_62, 0, 0, 10, 10, spriteData, personality, FALSE, FACE_FRONT, species);
    }

    DC_FlushRange(spriteData, 0x20 * 10 * 10);
    GX_LoadOBJ(spriteData, (18 * 32 + 16) * 32, 0x20 * 10 * 10);

    Graphics_LoadPalette(template.narcID, template.palette, 1, 0x20 * 13, 32, HEAP_ID_62);
    Heap_Free(spriteData);
}

void GTSListing_DrawWantedCriteria(GTSApplicationState *appState);
