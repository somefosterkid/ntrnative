/* ov73_021D9A68: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/ov73_021D9A68.h"

s32 ov73_021D9BE0(void *, s32);
s32 ov73_021D9CA0(void *, s32);

void ov73_021D9A68(UnkStruct_ov73_021D9A68 *arg0, s32 arg1, s32 arg2) {
    if (arg0->unk_30 != 0) {
        ErrorHandling_AssertFail();
    }
    arg0->unk_04 = arg1;
    ov73_021D9BE0(arg0, arg2);
    ov73_021D9CA0(arg0, arg2);
    arg0->unk_30 = 1;
}
