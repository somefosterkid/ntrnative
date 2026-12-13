/* ov56_022130A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "render_window.h"
#include "system.h"

#include "../notwin/ov56_022130A4.h"

void ov56_02215EA4(void *, s32, s32);

s32 ov56_022130A4(UnkStruct_ov56_022130A4 *arg0, s32 arg1) {
    if (gSystem.pressedKeys & 3) {
        if (Window_IsInUse(&arg0->unk_36C) != 0) {
            Window_EraseMessageBox(&arg0->unk_36C, 0);
            Window_Remove(&arg0->unk_36C);
        }
        ov56_02215EA4(arg0, 0x33, 0);
        arg0->unk_3B0 = 0xB;
    }
    return arg1;
}
