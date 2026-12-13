/* StartSearchLocalWirelessDistribution: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "overlay_manager.h"

#include "../notwin/ov83_02230010.h"

void *OverlayManager_GetData(ApplicationManager *appMan);

s32 ToggleWaitDial(void *, s32);
s32 ov83_0222FB44(void *, s32);
void ShowMessageBox(ApplicationManager *, Window *, u32);
extern UnkStruct_ov83_02230010 ov83_0223B888;

s32 StartSearchLocalWirelessDistribution(ApplicationManager *arg0) {
    void *temp_r0;

    temp_r0 = OverlayManager_GetData(arg0);
    ShowMessageBox(arg0, (Window *)((u8 *)temp_r0 + 0x18), 3);
    ov83_0222FB44(temp_r0 + 0x48, 0);
    ToggleWaitDial(temp_r0, 1);
    ov83_0223B888.unk_10 = 0x24;
    return 0x20;
}
