/* ov56_02213048: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "render_window.h"
#include "system.h"

#include "../notwin/ov56_02212E0C.h"

s32 ov56_02213048(UnkStruct_ov56_02213048 *arg0, s32 arg1) {
    if (gSystem.pressedKeys & 3) {
        if (Window_IsInUse(&arg0->unk_36C) != 0) {
            Window_EraseMessageBox(&arg0->unk_36C, 0);
            Window_Remove(&arg0->unk_36C);
        }
        arg0->unk_3B0 = 8;
    }
    return arg1;
}
