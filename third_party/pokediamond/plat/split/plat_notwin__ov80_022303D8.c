/* GTSSearchListing_ShowConfirmationMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/application.h"

#include "../notwin/ov80_022302F8.h"

s32 GTSSearchListing_ShowConfirmationMenu(UnkStruct_ov80_022303D8 *arg0) {
    arg0->unk_FCC = GTSApplication_CreateYesNoMenu(arg0->unk_04, 0xF, 0x1CC);
    arg0->unk_2C = 5;
    return 3;
}
