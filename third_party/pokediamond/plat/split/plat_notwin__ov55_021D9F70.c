/* ov55_021D9F70: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"

#include "../notwin/ov55_021D95EC.h"

s32 ov55_021D9F70(UnkStruct_ov55_021D9F70 *arg0, s32 arg1) {
    if (IsScreenFadeDone() != 0) {
        arg0->unk_3B0 = 3;
    }
    return arg1;
}
