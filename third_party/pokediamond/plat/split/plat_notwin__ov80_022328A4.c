/* GTSSelectMon_CreateExitConfirmMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/application.h"

#include "../notwin/ov80_02232470.h"

s32 GTSSelectMon_CreateExitConfirmMenu(UnkStruct_ov80_022328A4 *arg0) {
    arg0->unk_FCC = GTSApplication_CreateYesNoMenu(arg0->unk_04, 0xF, 0x1AD);
    arg0->unk_2C = 6;
    return 3;
}
