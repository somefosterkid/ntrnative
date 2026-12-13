/* ov06_0224A2F4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/poketch/poketch_button.h"

#include "../notwin/ov06_0224A2AC.h"

void ov06_0224A2F4(void *arg0) {
    s32 var_r4;
    UnkStruct_ov06_0224A2F4 *var_r5;

    var_r5 = arg0;
    var_r4 = 0;
    do {
        PoketchButtonManager_Free(var_r5->unk_10C[var_r4]);
        var_r4 += 1;
    } while (var_r4 < 3);
}
