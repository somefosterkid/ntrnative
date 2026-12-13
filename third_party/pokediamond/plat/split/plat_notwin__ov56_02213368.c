/* ov56_02213368: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov56_0221257C.h"

s32 ov56_02215FF4(void *, s32);
s32 ov56_02216120(void);

s32 ov56_02213368(UnkStruct_ov56_02213368 *arg0, s32 arg1) {
    ov56_02216120();
    ov56_02215FF4(arg0, 0x12);
    arg0->unk_3B0 = 0x11;
    return arg1;
}
