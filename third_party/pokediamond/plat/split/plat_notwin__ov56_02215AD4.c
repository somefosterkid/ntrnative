/* ov56_02215AD4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"

#include "../notwin/ov56_02215AD4.h"

void ov56_02215EA4(void *, u32, BOOL);
void ov56_02216120(void *);

s32 ov56_02215AD4(UnkStruct_ov56_02215AD4 *arg0, s32 arg1) {
    u32 ret = Menu_ProcessInputAndHandleExit(arg0->unk_17C, 0x36);

    if (sub_0201BD70((u8)arg0->unk_178) != 0) {
        return arg1;
    }
    if (ret == -1U) {
        return arg1;
    }
    if (ret == 0) {
        ov56_02215EA4(arg0, 0x19, 1);
        arg0->unk_3B0 = 0x3A;
        arg0->unk_3C4 = 1;
    } else {
        ov56_02216120(arg0);
        arg0->unk_3B0 = 0x13;
    }
    return arg1;
}
