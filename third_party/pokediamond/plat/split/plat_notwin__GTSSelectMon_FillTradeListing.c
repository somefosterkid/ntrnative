/* GTSSelectMon_FillTradeListing: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "gts_application/gts.h"
#include "gts_application/screens/deposit.h"
#include "pokemon.h"
#include "struct_defs/daycare.h"
#include "struct_defs/pokemon.h"

void GTSSelectMon_FillTradeListing(GTSPokemonListing *listing, GTSApplicationState *appState)
{
    GTSPokemonCriteria criteria;
    GTSPokemonRequirements requirements;
    BoxPokemon *boxMon;

    criteria.species = BoxPokemon_GetValue(appState->selectedBoxMon, MON_DATA_SPECIES, NULL);
    criteria.gender = BoxPokemon_GetValue(appState->selectedBoxMon, MON_DATA_GENDER, NULL) + 1;
    criteria.level = BoxPokemon_GetLevel(appState->selectedBoxMon);

    listing->criteria = criteria;

    GTS_FillListing(listing, appState);

    boxMon = Pokemon_GetBoxPokemon((Pokemon *)appState->searchResults[appState->selectedSearchResult].pokemon.bytes);

    requirements.species = BoxPokemon_GetValue(boxMon, MON_DATA_SPECIES, NULL);
    requirements.gender = BoxPokemon_GetValue(boxMon, MON_DATA_GENDER, NULL) + 1;
    requirements.level = 0;
    requirements.level2 = 0;

    listing->requirements = requirements;
}
