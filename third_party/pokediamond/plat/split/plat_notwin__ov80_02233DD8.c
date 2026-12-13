/* ov80_02233DD8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"

#include "../notwin/ov80_02233DB4.h"

s32 ov80_0222E7A8(void *, s32, s32);
s32 ov80_02234330(void *, void *);
u32 sub_020021AC(Menu *menu, u32 heapID);

s32 ov80_02233DD8(UnkStruct_ov80_02233DD8 *arg0) {
    u32 temp_r0;

    temp_r0 = sub_020021AC(arg0->unk_FCC, 0x3EU);
    if (temp_r0 != -1U) {
        if (temp_r0 == -2U) {
            ov80_0222E7A8(arg0, 5, 5);
            arg0->unk_2C = 2;
        } else {
            ov80_0222E7A8(arg0, 7, 7);
            arg0->unk_2C = 2;
            arg0->unk_100C = 1;
            ov80_02234330(arg0->unk_D4, arg0);
        }
    }
    return 3;
}
