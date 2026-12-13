/* ov56_02215B90: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov56_02214470.h"

s32 ov56_02216120(void *);
s32 sub_0201BD70(u8);

s32 ov56_02215B90(UnkStruct_ov56_02215B90 *arg0, s32 arg1) {
    if (sub_0201BD70((u8) arg0->unk_178) != 0) {
        return arg1;
    }
    arg0->unk_3C4 = (s32) (arg0->unk_3C4 - 1);
    if (arg0->unk_3C4 == 0) {
        arg0->unk_3B4 = 8;
        arg0->unk_3B0 = 0x22;
        ov56_02216120(arg0);
    }
    return arg1;
}
