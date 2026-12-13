/* GTSApplication_InitPlayerData: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay_manager.h"

#include "../notwin/ov80_0222E338.h"

s32 ov80_0222E7A8(void *, s32, s32);
void *OverlayManager_GetField18(ApplicationManager *appMan);

void GTSApplication_InitPlayerData(UnkStruct_ov80_0222E338 *arg0, ApplicationManager *arg1) {
    arg0->unk_00 = OverlayManager_GetField18(arg1);
    arg0->unk_14 = 0;
    ov80_0222E7A8(arg0, 0, 0);
    arg0->unk_B4 = 0;
    arg0->unk_B22 = 0;
    arg0->unk_B24 = 3;
    arg0->unk_B25 = 0;
    arg0->unk_B26 = 0;
    arg0->unk_B28 = 0;
    arg0->unk_FEC = 0;
    arg0->unk_B8 = 0x12;
    arg0->unk_1008 = 0;
    arg0->unk_100A = 0;
    arg0->unk_FEE = 0;
    arg0->unk_FD8 = 0;
}
