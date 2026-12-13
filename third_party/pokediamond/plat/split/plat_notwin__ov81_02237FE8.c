/* ov81_02237FE8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "generated/species_data_params.h"
#include "pokemon.h"
#include "struct_defs/daycare.h"

s32 ov81_02237FE8(BoxPokemon *arg0) {
    if (SpeciesData_GetSpeciesValue((s32) BoxPokemon_GetValue(arg0, MON_DATA_SPECIES, NULL), SPECIES_DATA_FLIP_SPRITE) == 0) {
        return 1;
    }
    return 0;
}
