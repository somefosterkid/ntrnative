/* ResetAllRenderers: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov05_021E4C60.h"

s32 FieldEffectRenderer_Reset(s32);

void ResetAllRenderers(UnkStruct_ov05_021E4C80 *arg0) {
    s32 var_r4;
    s32 var_r5;

    var_r4 = arg0->unk_08;
    var_r5 = arg0->unk_1C;
    if (var_r4 != 0) {
        do {
            FieldEffectRenderer_Reset(var_r5);
            var_r5 += 8;
            var_r4 -= 1;
        } while (var_r4 != 0);
    }
}
