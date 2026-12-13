/* BtlCmd_GenerateEndOfBattleItem: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "dwc.h"
#include "battle/battle_system.h"
#include "error_handling.h"
#include "generated/pokemon_data_params.h"
#include "math_util.h"
#include "pokemon.h"
#include "struct_defs/pokemon.h"
#include "dp_mon_data.h"

extern u8 ov11_0225DE150[];
extern u16 ov11_0225DD24[];
extern u16 ov11_0225DC48[];
extern u8 ov11_0225E15C[];

s32 BtlCmd_GenerateEndOfBattleItem(void *battleSys, void *battleCtx) {
    s32 rnd, i, j, max;
    u16 species, item;
    u8 ability, level;
    Pokemon *mon;

    ov11_0223A424(battleCtx, 1);

    for (i = 0; i < BattleSystem_GetPartyCount(battleSys, 0); i++) {
        mon = BattleSystem_GetPartyPokemon(battleSys, 0, i);
        species = Pokemon_GetValue(mon, MON_DATA_SPECIES_OR_EGG, NULL);
        item = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
        ability = Pokemon_GetValue(mon, MON_DATA_ABILITY, NULL);

        if (ability == 53 && species != 0 && species != 0x1EE && item == 0 && LCRNG_Next() % 10 == 0) {
            rnd = LCRNG_Next() % 100;
            level = (Pokemon_GetValue(mon, MON_DATA_LEVEL, NULL) - 1) / 10;
            if (level >= 10) {
                level = 9;
            }
            for (j = 0; j < 9; j++) {
                if (ov11_0225DE150[j] > rnd) {
                    Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &ov11_0225DD24[level + j]);
                    break;
                }
                if (rnd >= 98 && rnd <= 99) {
                    Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &ov11_0225DC48[level + (99 - rnd)]);
                    break;
                }
            }
        }

        if (ability == 118 && species != 0 && species != 0x1EE && item == 0) {
            j = 0;
            max = 10;
            level = Pokemon_GetValue(mon, MON_DATA_LEVEL, NULL);
            while (level > max) {
                j++;
                max += 10;
            }
            if (j >= 10) {
                ErrorHandling_AssertFail();
            }
            if (LCRNG_Next() % 100 < ov11_0225E15C[j]) {
                j = 94;
                Pokemon_SetValue(mon, MON_DATA_HELD_ITEM, &j);
            }
        }
    }
    return 0;
}
