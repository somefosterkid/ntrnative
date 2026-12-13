/* sub_0200EC78: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"

#include "../notwin/sub_0200EB9C.h"

s32 sub_0200FCC8(void *, s32 *);
s32 sub_0200FD1C(void *);
extern s32 UNK_020ED0A0;

void sub_0200EC78(UnkStruct_sub_0200EC78 *arg0) {
    if (arg0->unk_0C == 0) {
        SetScreenBackgroundColor(arg0->unk_24);
        sub_0200FCC8(arg0, &UNK_020ED0A0);
        arg0->unk_28 = 1;
        arg0->unk_2C = 0;
        return;
    }
    sub_0200FD1C(arg0);
}
