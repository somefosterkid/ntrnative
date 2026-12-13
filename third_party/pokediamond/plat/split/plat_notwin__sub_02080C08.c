/* BoxPokemon_SetMetLevelToCurrentLevel: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "pokemon.h"
#include "struct_defs/daycare.h"

void BoxPokemon_SetMetLevelToCurrentLevel(BoxPokemon *arg0) {
    u32 sp0;

    sp0 = BoxPokemon_GetValue(arg0, MON_DATA_LEVEL, NULL);
    BoxPokemon_SetValue(arg0, MON_DATA_MET_LEVEL, &sp0);
}
