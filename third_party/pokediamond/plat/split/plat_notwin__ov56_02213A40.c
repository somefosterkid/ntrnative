/* ov56_02213A40: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "render_window.h"

#include "../notwin/ov56_02213938.h"

void ov56_02213A40(UnkStruct_ov56_02213A40 *arg0) {
    if (Window_IsInUse(&arg0->unk_34C) != 0) {
        Window_EraseMessageBox(&arg0->unk_34C, 0);
        Window_Remove(&arg0->unk_34C);
    }
    Window_Add(arg0->unk_C0, &arg0->unk_34C, 3, 7, 0x15, 0x15, 2, 0xD, 0x1A0);
}
