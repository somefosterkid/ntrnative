/* ov56_02212DD8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"

#include "../notwin/ov56_0221257C.h"

s32 ov56_02212DD8(UnkStruct_ov56_02212DD8 *arg0, s32 arg1) {
    Bg_SetPriority(0U, 3U);
    Bg_SetPriority(1U, 2U);
    Bg_SetPriority(3U, 1U);
    Bg_SetPriority(2U, 0U);
    arg0->unk_3B0 = 0xF;
    return arg1;
}
