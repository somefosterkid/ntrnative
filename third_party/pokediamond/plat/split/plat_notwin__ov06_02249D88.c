/* ov06_02249D88: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/ov06_02249CC8.h"

extern const u32 ov06_02251A14[][4];

NNSG3dRenderObj *ov06_02249D88(UnkStruct_ov06_02249D88 *arg0, u32 arg1, s32 arg2, s32 arg3)
{
    NNSG3dRenderObj *ret = NULL;

    switch (arg1) {
    case 0:
        ret = &arg0->unk_04[arg2];
        break;
    case 1:
        ret = &arg0->unk_04[ov06_02251A14[arg3][arg2]];
        break;
    case 2:
        ret = &arg0->unk_34C[arg2];
        break;
    case 3:
        ret = &arg0->unk_34C[ov06_02251A14[arg3][arg2]];
        break;
    }

    if (ret == NULL) {
        ErrorHandling_AssertFail();
    }
    return ret;
}
