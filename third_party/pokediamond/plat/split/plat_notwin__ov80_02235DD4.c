/* ov80_02235DD4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "overlay_manager.h"

#include "../notwin/ov80_02235D10.h"

s32 ov80_0222E7A8(void *, s32, s32);
void OverlayManager_Delete(ApplicationManager *appMan);
BOOL OverlayManager_Run(ApplicationManager *appMan);

s32 ov80_02235DD4(UnkStruct_ov80_02235DD4 *arg0) {
    s32 var_r4;

    var_r4 = 3;
    if (OverlayManager_Run(arg0->unk_5C) != 0) {
        OverlayManager_Delete(arg0->unk_5C);
        ov80_0222E7A8(arg0, 5, arg0->unk_24);
        var_r4 = 4;
    }
    return var_r4;
}
