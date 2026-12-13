/* ov06_0223AF7C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "appearance.h"

#include "../notwin/ov06_0223ADD4.h"

s32 ov06_0223A408(void *, s32);
s32 ov06_0223A410(void);
s32 ov06_0223A418(void *, s32, s32, s32);

void ov06_0223AF7C(UnkStruct_ov06_0223AF7C *arg0) {
    s32 var_r4;
    void *var_r5;

    ov06_0223A410();
    ov06_0223A418(arg0, 0x1000, 0x1000, 0x1000);
    var_r4 = 0;
    var_r5 = arg0->unk_88;
    do {
        Appearance_GetIndex((s32) var_r5, 0);
        var_r4 += 1;
        var_r5 += 0x14;
    } while (var_r4 < 4);
    arg0->unk_EC = 0;
    arg0->unk_D8 = 0;
    arg0->unk_F0 = 0x52;
    arg0->unk_F4 = 0;
    ov06_0223A408(arg0, 1);
}
