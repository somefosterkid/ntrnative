/* sub_0200EED8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"

#include "../notwin/sub_0200ED80.h"

s32 sub_02010948(void *, s32 *);
s32 sub_02010988(void *);
extern UnkStruct_sub_0200EED8_1 UNK_020ED034;

void sub_0200EED8(UnkStruct_sub_0200EED8 *arg0) {
    UnkStruct_sub_0200EED8_1 sp;

    if (arg0->unk_0C == 0) {
        sp = UNK_020ED034;
        SetScreenBackgroundColor(arg0->unk_24);
        sub_02010948(arg0, &sp.unk_00);
        arg0->unk_28 = 0;
        arg0->unk_2C = 0;
        return;
    }
    sub_02010988(arg0);
}
