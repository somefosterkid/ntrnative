/* sub_0202B5CC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0202B5CC.h"

void sub_0202B5CC(UnkStruct_sub_0202B5CC *arg0) {
    u8 temp_r1;

    temp_r1 = arg0->unk_01;
    if ((u32) temp_r1 < 3U) {
        arg0->unk_01 = (u8) (temp_r1 + 1);
    }
}
