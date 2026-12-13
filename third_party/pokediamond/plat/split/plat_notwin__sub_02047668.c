/* EncEffects_WildPokemonEffect: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "party.h"
#include "pokemon.h"
#include "unk_02054884.h"

s32 EncEffects_WildPokemonEffect(Party *arg0) {
    s32 var_r4;
    u32 temp_r0;

    var_r4 = 0x1E;
    temp_r0 = Pokemon_GetValue(Party_FindFirstEligibleBattler(arg0), MON_DATA_SPECIES, NULL) - 0x1DF;
    switch (temp_r0) {
    case 13:
        var_r4 = 0xE;
        break;
    case 9:
        var_r4 = 0x14;
        break;
    case 0:
    case 6:
    case 7:
    case 8:
    case 12:
        var_r4 = 0x13;
        break;
    case 2:
        var_r4 = 0x11;
        break;
    case 1:
    case 3:
        var_r4 = 0x10;
        break;
    case 4:
    case 5:
        var_r4 = 0xF;
        break;
    case 14:
        var_r4 = 0x12;
        break;
    }
    return var_r4;
}
