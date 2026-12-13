/* ov82_0222F0A8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov82_0222E7E8.h"

s32 ov82_0222D840(s32, s32, void *);
s32 ov82_0222F700(void *);

s32 ov82_0222F0A8(UnkStruct_ov82_0222F0A8 *arg0) {
    ov82_0222D840(arg0->unk_3C, arg0->unk_44, arg0->unk_48);
    arg0->unk_1C = 0x23;
    ov82_0222F700(arg0);
    return 3;
}
