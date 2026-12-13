/* GTSApplication_Trade_GetTradedPokemon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "global/assert.h"
#include "gts_application/application.h"
#include "gts_application/gts.h"
#include "struct_defs/pokemon.h"

Pokemon *GTSApplication_Trade_GetTradedPokemon(GTSApplicationState *appState, enum ScreenArgument screenArgument)
{
    if (screenArgument == SCREEN_ARGUMENT_EXCHANGE_POKEMON) {
        return (Pokemon *)appState->searchResults[appState->selectedSearchResult].pokemon.bytes;
    } else if (screenArgument == SCREEN_ARGUMENT_EXCHANGE_POKEMON_ALT) {
        return (Pokemon *)appState->receivedListing.pokemon.bytes;
    } else if (screenArgument == SCREEN_ARGUMENT_TAKE_BACK_POKEMON) {
        return (Pokemon *)appState->receivedListing.pokemon.bytes;
    }

    GF_ASSERT(FALSE);
    return NULL;
}
