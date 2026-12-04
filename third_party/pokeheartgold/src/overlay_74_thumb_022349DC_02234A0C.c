#include "global.h"

#include "pokemon.h"
#include "overlay_74_gbamigrator.h"

int TranslateAgbSpecies(int species);

u32 ov74_02234A0C(GBABoxPokemon *gbaBoxMon);

u32 ov74_02234A0C(GBABoxPokemon *gbaBoxMon) {
    u32 species;

    species = TranslateAgbSpecies(AGB_GetBoxMonData(gbaBoxMon, GBA_MON_DATA_SPECIES, NULL));
    return CalcLevelBySpeciesAndExp(species, AGB_GetBoxMonData(gbaBoxMon, GBA_MON_DATA_EXP, NULL));
}
