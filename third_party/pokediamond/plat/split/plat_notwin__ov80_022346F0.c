/* GTS_SaveTabScrollState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_022346D8.h"

void GTS_SaveTabScrollState(s32 arg0, s32 arg1, s16 arg2, s16 arg3) {
    UnkStruct_ov80_022346F0 *temp_r0;

    temp_r0 = arg0 + (arg1 * 2);
    temp_r0->unk_04 = arg2;
    temp_r0->unk_18 = arg3;
}
