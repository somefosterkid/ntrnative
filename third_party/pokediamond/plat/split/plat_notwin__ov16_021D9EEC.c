/* PokedexSort_UpdateCurrentValues: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov16_021D9EEC.h"


void PokedexSort_UpdateCurrentValues(UnkStruct_ov16_021D9EEC *arg0) {
    s32 temp_r6;
    s32 var_r4;

    var_r4 = 0;
    if ((s32) arg0->unk_172C > 0) {
loop_2:
        temp_r6 = PokedexSort_DisplayIndexToStatusIndex(arg0, var_r4);
        if (temp_r6 == PokedexSort_CurrentStatusIndex(arg0)) {
            PokedexSort_SetCurrentValues(arg0, var_r4);
            return;
        }
        var_r4 += 1;
        if (var_r4 >= (s32) arg0->unk_172C) {

        } else {
            goto loop_2;
        }
    }
}
