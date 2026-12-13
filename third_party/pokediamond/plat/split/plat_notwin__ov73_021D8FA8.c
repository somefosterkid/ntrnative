/* ov73_021D8FA8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"

s32 ov73_021D768C(void *, s32);

void ov73_021D8FA8(s32 param0, s32 param1, void *param2, void *param3) {
    memcpy(param3 + 0x1484, param2, (u32) param1);
    ov73_021D768C(param3, 0xA);
}
