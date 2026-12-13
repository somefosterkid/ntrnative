/* sub_0200EC4C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"

#include "../notwin/sub_0200EB9C.h"

s32 sub_020101EC(void *, s32 *);
s32 sub_02010224(void *);
extern s32 UNK_020ECFEC;

void sub_0200EC4C(UnkStruct_sub_0200EC4C *arg0) {
    if (arg0->unk_0C == 0) {
        SetScreenBackgroundColor(arg0->unk_24);
        sub_020101EC(arg0, &UNK_020ECFEC);
        arg0->unk_28 = 0;
        arg0->unk_2C = 0;
        return;
    }
    sub_02010224(arg0);
}
