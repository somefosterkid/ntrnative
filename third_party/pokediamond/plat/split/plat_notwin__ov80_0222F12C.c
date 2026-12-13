/* GTSMainMenu_ShowConfirmationMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/application.h"

#include "../notwin/ov80_0222F12C.h"

s32 GTSMainMenu_ShowConfirmationMenu(UnkStruct_ov80_0222F12C *arg0) {
    arg0->unk_FCC = GTSApplication_CreateYesNoMenu(arg0->unk_04, 0xD, 0x102);
    arg0->unk_2C = 0xD;
    return 3;
}
