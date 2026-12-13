/* ov05_021F0808: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021ECE40.h"

void ov05_021F0808(s32 arg0, Billboard *arg1, s16 *arg2, s32 arg3) {
    if (arg3 != *arg2) {
        Billboard_SetAnimNum(arg1, ov5_021EDF18(arg3));
        Billboard_SetAnimFrameNum(arg1, 0);
    }
    if (ov5_021ECD38(arg0) == 0) {
        Billboard_AdvanceAnim(arg1, 0x2000);
    }
}
