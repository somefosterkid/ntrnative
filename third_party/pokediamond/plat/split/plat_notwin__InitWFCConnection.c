/* InitWFCConnection: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "overlay_manager.h"

#include "../notwin/ov83_022300AC.h"

void *OverlayManager_GetData(ApplicationManager *appMan);
s32 ToggleWaitDial(void *, s32);
s32 ov83_0222FB44(void *, s32);
void ShowMessageBox(ApplicationManager *, Window *, u32);

s32 InitWFCConnection(ApplicationManager *appMan)
{
    UnkStruct_ov83_InitWFCConnection *data = OverlayManager_GetData(appMan);

    ShowMessageBox(appMan, &data->unk_18, 3);
    ToggleWaitDial(data, 1);
    ov83_0222FB44(data->unk_48, 0);
    ToggleWaitDial(data, 1);
    data->unk_15DC = 0x1000;
    data->unk_2620 = 0;
    return 0x1b;
}
