/* ov56_02215968: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "system.h"

#include "../notwin/ov56_022154BC.h"

BOOL ov56_02213BF4(void *param0);

s32 ov56_02215968(UnkStruct_ov56_02215968 *arg0, s32 arg1) {
    if (sub_0201BD70((u8)arg0->unk_178) != 0) {
        return arg1;
    }
    if (ov56_02213BF4(arg0) != 0) {
        arg0->unk_3B0 = 0x37;
    }
    if (gSystem.pressedKeys & 3) {
        arg0->unk_3B0 = 0x37;
    }
    return arg1;
}
