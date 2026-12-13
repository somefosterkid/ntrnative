/* GTSWFCInit_WaitForTextDelayed: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_022369F0.h"

s32 sub_0201BD70(u8);

s32 GTSWFCInit_WaitForTextDelayed(UnkStruct_ov80_02236C08 *arg0) {
    if (sub_0201BD70((u8) arg0->unk_B80) == 0) {
        if ((s32) arg0->unk_FDC > 0x1E) {
            arg0->unk_2C = (s32) arg0->unk_30;
        }
        arg0->unk_FDC = (s32) (arg0->unk_FDC + 1);
    }
    return 3;
}
