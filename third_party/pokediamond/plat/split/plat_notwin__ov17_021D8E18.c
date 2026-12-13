/* ov17_021D8E18: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay022/ov22_02259098.h"

s32 ov17_021D8DA8(void);
s32 ov17_021DB960(s32, s32 *, s32 *);

void ov17_021D8E18(s32 arg0) {
    s32 spC;
    u32 sp8;
    s32 sp4;
    s32 sp0;

    ov17_021D8DA8();
    ov22_02259270(arg0 + 0x460, &spC, &sp8);
    ov17_021DB960(arg0 + 0x460, &sp4, &sp0);
    ov22_022591EC(arg0 + 0x460, 0xC0, 0x8D - (((s32) (sp8 + (sp8 >> 0x1F)) >> 1) - sp0));
}
