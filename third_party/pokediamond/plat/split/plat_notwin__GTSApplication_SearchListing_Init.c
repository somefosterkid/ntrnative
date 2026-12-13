/* GTSApplication_SearchListing_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand from Platinum source), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/colors.h"
#include "constants/heap.h"
#include "generated/fade_types.h"
#include "gts_application/gts.h"
#include "message.h"
#include "pokemon.h"
#include "screen_fade.h"
#include "string_template.h"
#include "struct_defs/daycare.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/species.h"

void GTSSearchListing_InitStrings(GTSApplicationState *appState);
void GTSSearchListing_InitBgLayers(BgConfig *bgConfig);
void GTSSearchListing_InitGraphics(GTSApplicationState *appState);
void GTSSearchListing_InitWindows(GTSApplicationState *appState);
void GTSSearchListing_InitSprites(GTSApplicationState *appState);
void GTS_DrawOfferedPokemonInfo(MessageLoader *msgLoader, MessageLoader *speciesMessageLoader, StringTemplate *template, Window windows[], BoxPokemon *boxMon, GTSPokemonCriteria *criteria);
void GTS_DrawTrainerInfo(MessageLoader *msgLoader, Window *window, u16 *trainerName);
void GTS_LoadListingPokemonSprite(Pokemon *mon);
void GTSSearchListing_DrawTabHeaders(MessageLoader *gtsMessageLoader, Window *window);
void GTSSearchListing_RefreshInfoPanel(GTSApplicationState *appState);

int GTSApplication_SearchListing_Init(GTSApplicationState *appState, int unused)
{
    GTSSearchListing_InitStrings(appState);
    GTSSearchListing_InitBgLayers(appState->bgConfig);
    GTSSearchListing_InitGraphics(appState);
    GTSSearchListing_InitWindows(appState);
    GTSSearchListing_InitSprites(appState);
    GTS_DrawOfferedPokemonInfo(appState->gtsMessageLoader, appState->speciesMessageLoader, appState->stringTemplate, &appState->infoWindows[0], Pokemon_GetBoxPokemon((Pokemon *)appState->searchResults[appState->selectedSearchResult].pokemon.bytes), &appState->searchResults[appState->selectedSearchResult].criteria);
    GTS_DrawTrainerInfo(appState->gtsMessageLoader, &appState->infoWindows[5], appState->searchResults[appState->selectedSearchResult].trainerNames);
    GTS_LoadListingPokemonSprite((Pokemon *)appState->searchResults[appState->selectedSearchResult].pokemon.bytes);
    GTSSearchListing_DrawTabHeaders(appState->gtsMessageLoader, &appState->infoWindows[7]);
    GTSSearchListing_RefreshInfoPanel(appState);
    StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_62);
    appState->currentScreenInstruction = 0;
    return 2;
}
