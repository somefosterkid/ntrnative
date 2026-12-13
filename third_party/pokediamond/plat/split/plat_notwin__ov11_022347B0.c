/* ov11_022347B0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "math_util.h"

#include "../notwin/ov11_022347B0.h"

s32 ov11_0223A404(void *);
s32 ov11_0223A424(void *, s32);

s32 ov11_022347B0(s32 arg0, UnkStruct_ov11_022347B0 *arg1) {
    s32 temp_r4;
    s32 temp_r6;

    ov11_0223A424(arg1, 1);
    temp_r4 = ov11_0223A404(arg1);
    temp_r6 = ov11_0223A404(arg1);
    arg1->unk_134 = (s32) (temp_r6 + ((s32) LCRNG_Next() % (s32) (temp_r4 + 1)));
    return 0;
}
