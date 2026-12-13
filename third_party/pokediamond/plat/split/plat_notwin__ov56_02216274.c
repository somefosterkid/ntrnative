/* ov56_02216274: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "render_window.h"
#include "text.h"

#include "../notwin/ov56_022161DC.h"

void sub_0201BD7C(s32);

void ov56_02216274(UnkStruct_ov56_02216274 *arg0) {
    if (arg0->unk_180 != NULL) {
        DestroyWaitDialTaskOnly(arg0->unk_180);
        arg0->unk_180 = NULL;
        if (arg0->unk_178 != 8 && sub_0201BD70((u8)arg0->unk_178) != 0) {
            sub_0201BD7C((u8)arg0->unk_178);
            arg0->unk_178 = 8;
        }
        if (Window_IsInUse(&arg0->unk_33C) != 0) {
            Window_EraseMessageBox(&arg0->unk_33C, 0);
            Window_Remove(&arg0->unk_33C);
        }
    }
}
