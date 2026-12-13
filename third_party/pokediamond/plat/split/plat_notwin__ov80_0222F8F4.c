/* GTSListing_ShowConfirmationMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/application.h"

#include "../notwin/ov80_0222F8F4.h"

s32 GTSListing_ShowConfirmationMenu(UnkStruct_ov80_0222F8F4 *arg0) {
    arg0->unk_FCC = GTSApplication_CreateYesNoMenu(arg0->unk_04, 0xF, 0x14E);
    arg0->unk_2C = 6;
    return 3;
}
