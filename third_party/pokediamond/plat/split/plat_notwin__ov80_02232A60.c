/* GTSSelectMon_CreateBallCapsuleTradeConfirmMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/application.h"

#include "../notwin/ov80_02232A60.h"

s32 GTSSelectMon_CreateBallCapsuleTradeConfirmMenu(UnkStruct_ov80_02232A60 *arg0) {
    arg0->unk_FCC = GTSApplication_CreateYesNoMenu(arg0->unk_04, 0xD, 0x1AD);
    arg0->unk_2C = 0x10;
    return 3;
}
