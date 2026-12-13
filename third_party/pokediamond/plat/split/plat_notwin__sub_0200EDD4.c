/* sub_0200EDD4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"

#include "../notwin/sub_0200ED80.h"

extern const u8 UNK_020ED318[];
extern const u8 UNK_020ED358[];
void sub_0200E420(u16 color);
void sub_02010688(ScreenFade *fade, UnkStack_sub_0200EDD4 *arg1);
BOOL sub_020106C0(ScreenFade *fade);

BOOL sub_0200EDD4(ScreenFade *param0)
{
    if (param0->state == 0) {
        UnkStack_sub_0200EDD4 sp;
        sp.unk_00 = UNK_020ED318;
        sp.unk_04 = UNK_020ED358;
        sp.unk_08 = 4;
        sp.unk_09 = 0;
        sp.unk_0A = 0x3F;
        sp.unk_0B = 0x20;
        sp.unk_0C = 0;
        SetScreenBackgroundColor(param0->color);
        sub_02010688(param0, &sp);
        param0->direction = 0;
        param0->method = 0;
        return 0;
    }
    return sub_020106C0(param0);
}
