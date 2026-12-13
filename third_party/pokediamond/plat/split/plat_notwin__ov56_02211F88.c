/* ov56_02211F88: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "party.h"
#include "pokemon.h"
#include "savedata.h"
#include "struct_defs/pokemon.h"

#include "../notwin/ov56_02211F10.h"

int Party_GetCount(const Party *party);
Party *SaveArray_Party_Get(SaveData *saveData);

s32 ov56_02211F88(UnkStruct_ov56_02211F88 *arg0) {
    Party *sp0;
    Party *temp_r0;
    Pokemon *temp_r0_3;
    s32 temp_r0_2;
    s32 var_r4;
    s32 var_r5;

    temp_r0 = SaveArray_Party_Get(arg0->unk_C4);
    sp0 = temp_r0;
    temp_r0_2 = Party_GetCount(temp_r0);
    var_r5 = 0;
    var_r4 = 0;
    if (temp_r0_2 > 0) {
        do {
            temp_r0_3 = Party_GetPokemonBySlotIndex(sp0, var_r4);
            if ((Pokemon_GetValue(temp_r0_3, MON_DATA_HP, NULL) != 0) && (Pokemon_GetValue(temp_r0_3, MON_DATA_IS_EGG, NULL) == 0)) {
                var_r5 += 1;
            }
            var_r4 += 1;
        } while (var_r4 < temp_r0_2);
    }
    return var_r5;
}
