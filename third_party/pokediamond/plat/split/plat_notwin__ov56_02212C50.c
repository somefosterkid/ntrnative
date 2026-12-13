/* ov56_02212C50: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "menu.h"
#include "render_window.h"

#include "../notwin/ov56_02212C50.h"

void ov56_02215FF4(void *, u32);
extern const WindowTemplate ov56_02216310;

s32 ov56_02212C50(UnkStruct_ov56_02212C50 *arg0, s32 arg1) {
    u32 ret = Menu_ProcessInputAndHandleExit(arg0->unk_17C, 0x36);
    if (ret == -1U) {
        return arg1;
    }
    Window_EraseMessageBox(&arg0->unk_36C, 0);
    Window_Remove(&arg0->unk_36C);
    if (ret == 0) {
        ov56_02215FF4(arg0, 0x15);
        arg0->unk_17C = Menu_MakeYesNoChoice(arg0->unk_C0, &ov56_02216310, 0x1D9, 0xB, 0x36);
        arg0->unk_3B0 = 5;
    } else {
        arg0->unk_3B0 = 0x22;
    }
    return arg1;
}
