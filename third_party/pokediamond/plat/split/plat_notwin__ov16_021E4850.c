/* ov16_021E4850: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/ov21_021DC9BC.h"
#include "applications/pokedex/pokedex_search.h"
#include "cutscenes/trade_sequence/main.h"
#include "system.h"

#include "../notwin/ov16_021E4850.h"

s32 ov16_021E4A88(void *, void *);

void ov16_021E4850(UnkStruct_ov16_021E4850_1 *arg0, UnkStruct_ov16_021E4850 *arg1) {
    s32 temp_r0;
    s32 var_r1;
    s32 var_r1_2;

    if ((gSystem.touchHeld == 0) && (PokedexSearch_GetScreenState(arg1->unk_04) == 1)) {
        temp_r0 = TradeSequence_GetReceivingPokemon(arg1->unk_00);
        if (0x20 & gSystem.pressedKeys) {
            var_r1 = temp_r0 - 1;
            if (var_r1 < 0) {
                var_r1 = 0;
            }
            ov21_021DCA30(arg1->unk_00, var_r1);
            ov16_021E4A88(arg0, arg1);
            arg0->unk_24 = 1;
            return;
        }
        if (0x10 & gSystem.pressedKeys) {
            var_r1_2 = temp_r0 + 1;
            if (var_r1_2 >= 3) {
                var_r1_2 = 2;
            }
            ov21_021DCA30(arg1->unk_00, var_r1_2);
            ov16_021E4A88(arg0, arg1);
            arg0->unk_24 = 1;
        }
    }
}
