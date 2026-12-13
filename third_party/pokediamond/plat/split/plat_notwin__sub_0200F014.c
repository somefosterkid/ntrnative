/* sub_0200F014: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"

#include "../notwin/sub_0200EB9C.h"

s32 sub_0200FCC8(void *, s32 *);
s32 sub_0200FD1C(void *);
extern s32 UNK_020ED19C;

void sub_0200F014(UnkStruct_sub_0200F014 *arg0) {
    if (arg0->unk_0C == 0) {
        SetScreenBackgroundColor(arg0->unk_24);
        sub_0200FCC8(arg0, &UNK_020ED19C);
        arg0->unk_28 = 0;
        arg0->unk_2C = 0;
        return;
    }
    sub_0200FD1C(arg0);
}
