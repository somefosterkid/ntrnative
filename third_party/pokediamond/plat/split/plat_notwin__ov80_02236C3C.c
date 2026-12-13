/* GTSWFCInit_WaitForTextThenYesNoMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/application.h"

#include "../notwin/ov80_022369F0.h"

s32 sub_0201BD70(u8);

s32 GTSWFCInit_WaitForTextThenYesNoMenu(UnkStruct_ov80_02236C3C *arg0) {
    if (sub_0201BD70((u8) arg0->unk_B80) == 0) {
        arg0->unk_FCC = GTSApplication_CreateYesNoMenu(arg0->unk_04, 0xD, 0x234);
        arg0->unk_2C = (s32) arg0->unk_30;
    }
    return 3;
}
