/* EnqueueNextApplication: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/title_screen.h"
#include "boot.h"
#include "main.h"
#include "overlay_manager.h"
#include "sound_playback.h"

#include "../notwin/ov83_0222DD24.h"

extern s32 SDK_OVERLAY_OVERLAY_52_ID;
extern s32 SDK_OVERLAY_OVERLAY_63_ID;
extern s32 SDK_OVERLAY_OVERLAY_83_ID;
extern ApplicationManagerTemplate gRebootIntoWFCSettingsAppTemplate;
extern ApplicationManagerTemplate ov52_021D76C8;
extern ApplicationManagerTemplate ov52_021D76E8;
extern ApplicationManagerTemplate ov83_0223A3A8;
extern ApplicationManagerTemplate ov83_0223A434;
extern ApplicationManagerTemplate ov83_0223A4FC;
extern s8 ov83_0223A8C4;

void EnqueueNextApplication(UnkStruct_ov83_0222E7AC *arg0) {
    u32 temp_r0;

    temp_r0 = arg0->unk_58;
    switch (temp_r0) {
    case 1:
        EnqueueApplication((u32) &SDK_OVERLAY_OVERLAY_52_ID, &ov52_021D76C8);
        return;
    case 2:
        EnqueueApplication((u32) &SDK_OVERLAY_OVERLAY_52_ID, &ov52_021D76E8);
        return;
    case 3:
        EnqueueApplication((u32) &SDK_OVERLAY_OVERLAY_83_ID, &ov83_0223A434);
        return;
    case 5:
        EnqueueApplication((u32) &SDK_OVERLAY_OVERLAY_83_ID, &ov83_0223A4FC);
        return;
    case 4:
        EnqueueApplication((u32) &SDK_OVERLAY_OVERLAY_83_ID, &ov83_0223A3A8);
        return;
    case 6:
        RebootAndLoadROM(&ov83_0223A8C4);
        return;
    case 7:
        Sound_StopWaveOutAndSequences();
        EnqueueApplication(-1U, &gRebootIntoWFCSettingsAppTemplate);
        return;
    case 0:
        EnqueueApplication((u32) &SDK_OVERLAY_OVERLAY_63_ID, &gTitleScreenAppTemplate);
        /* fallthrough */
    default:
        return;
    }
}
