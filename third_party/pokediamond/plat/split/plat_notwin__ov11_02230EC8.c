/* ov11_02230EC8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "struct_defs/pokemon.h"

#include "../notwin/ov11_02230EC8.h"

int BattleSystem_GetPartyCount(void *battleSys, int battler);
Pokemon *BattleSystem_GetPartyPokemon(void *battleSys, int battler, int slot);

u32 ov11_02230294(void *);
u32 GetMonData(Pokemon *mon, enum PokemonDataParam param, void *dest);
u32 FlagIndex(int index);
void SetMonData(Pokemon *mon, enum PokemonDataParam param, const void *value);

void ov11_02230EC8(UnkStruct_ov11_02230EC8 *arg0) {
    s32 sp0;
    Pokemon *temp_r0;
    s32 var_r4;
    u32 temp_r0_2;

    if (!(0x2A4 & arg0->unk_2C)) {
        var_r4 = 0;
        if (BattleSystem_GetPartyCount(arg0, 0) > 0) {
            do {
                temp_r0 = BattleSystem_GetPartyPokemon(arg0, 0, var_r4);
                if (((u16) GetMonData(temp_r0, MON_DATA_SPECIES_OR_EGG, NULL) == 0x19C) && (FlagIndex(var_r4) & arg0->unk_2414)) {
                    temp_r0_2 = ov11_02230294(arg0);
                    switch (temp_r0_2) {
                    default:
                        sp0 = 0;
                        break;
                    case 0:
                    case 1:
                    case 4:
                    case 5:
                        sp0 = 1;
                        break;
                    case 9:
                    case 11:
                        sp0 = 2;
                        break;
                    }
                    SetMonData(temp_r0, MON_DATA_FORM, &sp0);
                }
                var_r4 += 1;
            } while (var_r4 < BattleSystem_GetPartyCount(arg0, 0));
        }
    }
}
