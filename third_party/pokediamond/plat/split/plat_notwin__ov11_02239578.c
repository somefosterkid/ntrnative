/* ov11_02239578: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov11_022394E8.h"

s32 ov11_02230294(s32);
s32 ov11_0223A424(void *, s32);
extern u16 ov11_0225DD0A[];

s32 ov11_02239578(s32 arg0, UnkStruct_ov11_02239578 *arg1) {
    ov11_0223A424(arg1, 1);
    arg1->unk_124 = (s32) ov11_0225DD0A[ov11_02230294(arg0)];
    return 0;
}
