/* GTSMainMenu_WaitForTextPrinter: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_0222F12C.h"

s32 sub_0201BD70(u8);

s32 GTSMainMenu_WaitForTextPrinter(UnkStruct_ov80_0222F1B8 *arg0) {
    if (sub_0201BD70((u8) arg0->unk_B80) == 0) {
        arg0->unk_2C = (s32) arg0->unk_30;
    }
    return 3;
}
