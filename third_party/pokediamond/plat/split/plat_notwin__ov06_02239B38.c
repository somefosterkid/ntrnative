/* ov06_02239B38: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (ld2), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay006/ov6_0223E140.h"

#include "../notwin/ov06_02239B38.h"

s32 ov06_0223A660(s32);
s32 ov06_0223B8C0(s32);

void ov06_02239B38(void *arg0, void *arg1, UnkStruct_ov06_02239B38 *arg2) {
    ov6_022401B8(arg2->unk_44);
    ov06_0223B8C0(arg2->unk_50);
    ov6_0223FE08(arg2->unk_48);
    ov06_0223A660(arg2->unk_4C);
}
