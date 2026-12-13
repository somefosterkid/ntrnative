/* ov11_0222DF4C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay_manager.h"

#include "../notwin/ov11_0222D980.h"

void *OverlayManager_GetData(ApplicationManager *appMan);

u8 BattleContext_Main(void *, void *);
s32 BattleController_TryRecvLocalMessage(void *);
s32 ov11_0224CB38(void *, void *);

u8 ov11_0222DF4C(ApplicationManager *arg0)
{
    UnkStruct_ov11_0222DF4C *sys = OverlayManager_GetData(arg0);
    s32 i;

    if (sys->unk_23F8 != 0) {
        if (sys->unk_2C & 4) {
            BattleContext_Main(sys, sys->unk_30);
        } else {
            sys->unk_23FA = BattleContext_Main(sys, sys->unk_30);
            BattleController_TryRecvLocalMessage(sys);
        }
    }
    for (i = 0; i < sys->unk_44; i++) {
        ov11_0224CB38(sys, sys->unk_34[i]);
    }
    return sys->unk_23FA;
}
