/* BoxPokemon_ResetMetLocationAndDate: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "pokemon.h"
#include "struct_defs/daycare.h"

void BoxPokemon_ResetMetLocationAndDate(BoxPokemon *arg0, s32 arg1) {
    s32 sp0;

    sp0 = 0;
    if (arg1 == 0) {
        BoxPokemon_SetValue(arg0, MON_DATA_EGG_LOCATION, &sp0);
        BoxPokemon_SetValue(arg0, MON_DATA_EGG_YEAR, &sp0);
        BoxPokemon_SetValue(arg0, MON_DATA_EGG_MONTH, &sp0);
        BoxPokemon_SetValue(arg0, MON_DATA_EGG_DAY, &sp0);
        return;
    }
    BoxPokemon_SetValue(arg0, MON_DATA_MET_LOCATION, &sp0);
    BoxPokemon_SetValue(arg0, MON_DATA_MET_YEAR, &sp0);
    BoxPokemon_SetValue(arg0, MON_DATA_MET_MONTH, &sp0);
    BoxPokemon_SetValue(arg0, MON_DATA_MET_DAY, &sp0);
}
