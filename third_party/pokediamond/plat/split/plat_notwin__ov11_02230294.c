/* ov11_02230294: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov11_02230294.h"

s32 ov11_02230294(UnkStruct_ov11_02230294 *arg0) {
    s32 var_r0;

    var_r0 = arg0->unk_23FC;
    if ((var_r0 > 0xC) || (var_r0 < 0)) {
        var_r0 = 0xC;
    }
    return var_r0;
}
