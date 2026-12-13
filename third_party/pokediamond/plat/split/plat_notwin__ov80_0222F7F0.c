/* ov80_0222F7F0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "message.h"
#include "string_gf.h"

#include "../notwin/ov80_0222F5A8.h"

void ov80_0222F7F0(void *arg0) {
    s32 var_r4;
    UnkStruct_ov80_0222F7F0 *var_r5;

    var_r5 = arg0;
    var_r5->unk_B4C = String_Init(0xB4U, 0x3EU);
    var_r5->unk_B50 = MessageLoader_GetNewString(var_r5->unk_B34, 0x27U);
    var_r4 = 0;
    do {
        var_r5->unk_B54[var_r4] = String_Init(0x14U, 0x3EU);
        var_r4 += 1;
    } while (var_r4 < 0xA);
}
