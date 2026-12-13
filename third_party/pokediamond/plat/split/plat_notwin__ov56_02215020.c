/* ov56_02215020: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"

#include "../notwin/ov56_02215020.h"

BOOL ov56_02213BF4(void *param0);
u32 sub_020021AC(Menu *menu, u32 heapID);
void sub_020331E8(void);

s32 ov56_02215020(UnkStruct_ov56_02215020 *arg0, s32 arg1) {
    u32 input = sub_020021AC(arg0->unk_17C, 0x36);

    if (ov56_02213BF4(arg0)) {
        if (input == -1) {
            Menu_DestroyForExit(arg0->unk_17C, 0x36);
        }
        arg0->unk_3B0 = 0x2C;
    } else if (input == -1) {
        return arg1;
    } else if (input == 0) {
        ov56_02216248(arg0);
        ov56_0221617C(arg0, 0x10);
        sub_020331E8();
        arg0->unk_3D8 = -1;
        arg0->unk_3B0 = 0x13;
    } else {
        arg0->unk_3B0 = 0x2C;
    }
    ov56_02216120(arg0);
    return arg1;
}
