/* ov06_0223AAB0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "appearance.h"
#include "easy3d_object.h"
#include "nitro/fx/fx_const.h"
#include "overlay006/ov6_0223E140.h"

#include "../notwin/ov06_0223A9B8.h"

BOOL ov06_0223A35C(UnkStruct_ov06_0223AAB0_tracker *arg0, s32 arg1);
void ov06_0223A350(UnkStruct_ov06_0223AAB0_tracker *arg0, fx32 arg1, fx32 arg2, int arg3);
void ov06_0223A418(Easy3DObject *arg0, fx32 arg1, fx32 arg2, fx32 arg3);
void ov06_0223A6DC(void *arg0);

BOOL ov06_0223AAB0(UnkStruct_ov06_0223AAB0 *arg0)
{
    int i;
    BOOL done = ov06_0223A35C(&arg0->unk_B4, arg0->unk_C4);

    ov06_0223A418(&arg0->unk_00, (fx32)(((s64)arg0->unk_B4.value * arg0->unk_D8 + 0x800) >> 12), FX32_ONE, arg0->unk_B4.value);

    for (i = 0; i < 2; i++) {
        Easy3DAnim_UpdateLooped(&arg0->unk_88[i], arg0->unk_D0);
    }

    ov06_0223A6DC(arg0->unk_B0);

    switch (arg0->unk_D6) {
    case 0:
        if (done != 1) {
            arg0->unk_C4++;
        } else {
            arg0->unk_D6++;
        }
        break;
    case 2:
        arg0->unk_D0 -= 205;

        if (arg0->unk_D0 <= 0x666) {
            ov6_02240000(arg0->unk_B0, 16, 12, 28);
            arg0->unk_D6++;
        }
        break;
    case 3:
        arg0->unk_D0 -= 205;

        if (arg0->unk_D0 <= 0) {
            arg0->unk_D6++;
            arg0->unk_C8 = 8;
        }
        break;
    case 4:
        arg0->unk_C8--;

        if (arg0->unk_C8 <= 0) {
            arg0->unk_D6++;
            arg0->unk_D0 = -0x28000;
            arg0->unk_D8 = -0x1000;
            ov06_0223A418(&arg0->unk_00, (fx32)(((s64)arg0->unk_B4.value * arg0->unk_D8 + 0x800) >> 12), arg0->unk_B4.value, arg0->unk_B4.value);
            ov06_0223A350(&arg0->unk_B4, FX32_ONE, 0, 32);
            arg0->unk_C4 = 0;
        }
        break;
    case 5:
        if (done != 1) {
            arg0->unk_C4++;
        } else if (arg0->unk_D6 == 5) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
