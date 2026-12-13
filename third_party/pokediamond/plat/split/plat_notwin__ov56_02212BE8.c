/* ov56_02212BE8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "menu.h"
#include "system.h"

#include "../notwin/ov56_0221257C.h"

s32 ov56_02215FF4(void *, s32);
extern WindowTemplate ov56_02216310;

s32 ov56_02212BE8(UnkStruct_ov56_02212BE8 *arg0, s32 arg1) {
    if (3 & gSystem.pressedKeys) {
        ov56_02215FF4(arg0, 0x14);
        Bg_SetPriority(0U, 3U);
        Bg_SetPriority(3U, 2U);
        Bg_SetPriority(2U, 1U);
        Bg_SetPriority(1U, 0U);
        arg0->unk_17C = Menu_MakeYesNoChoice(arg0->unk_C0, &ov56_02216310, 0x1D9U, 0xBU, 0x36U);
        arg0->unk_3B0 = 4;
    }
    return arg1;
}
