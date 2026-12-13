/* ov74_021D790C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov74_021D7784.h"

s32 ov74_021D77C4(void *);
s32 ov74_021D78BC(void *);
s32 ov74_021D78EC(void *);

s32 ov74_021D790C(UnkStruct_ov74_021D790C *arg0) {
    u8 temp_r1;

    temp_r1 = arg0->unk_0D;
    switch (temp_r1) {                              /* irregular */
    case 0:
        return ov74_021D77C4(arg0);
    case 1:
        return ov74_021D78BC(arg0);
    case 2:
        return ov74_021D78EC(arg0);
    default:
        return 0;
    }
}
