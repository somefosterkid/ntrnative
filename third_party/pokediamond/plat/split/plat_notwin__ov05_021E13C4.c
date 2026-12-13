/* ov05_021E13C4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov05_021E13C4.h"
#include "constants/string.h"
#include "field/field_system.h"
#include "field_task.h"
#include "heap.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "system_vars.h"

BOOL VsSeeker_WaitForNPCsToPause(FieldSystem *fieldSystem);
void VsSeekerSystem_SetState(VsSeekerSystem *vsSeeker, int state);
void VsSeekerSystem_CollectViableNPCs(VsSeekerSystem *vsSeeker);
int VsSeekerSystem_CheckUsability(VsSeekerSystem *vsSeeker);
int VsSeekerSystem_GetNumActiveAnimations(VsSeekerSystem *vsSeeker);
BOOL VsSeekerSystem_PickRematchTrainers(VsSeekerSystem *vsSeeker);

BOOL ov05_021E13C4(FieldTask *taskMan)
{
    s32 missingBattery, numDigits;
    int usability;
    VsSeekerSystem *vsSeeker = FieldTask_GetEnv(taskMan);

    switch (vsSeeker->state) {
    case 0:
        if (VsSeeker_WaitForNPCsToPause(vsSeeker->fieldSystem) == TRUE) {
            VsSeekerSystem_SetState(vsSeeker, 1);
        }
        break;
    case 1:
        VsSeekerSystem_CollectViableNPCs(vsSeeker);
        usability = VsSeekerSystem_CheckUsability(vsSeeker);

        if (usability == 2) {
            *vsSeeker->result = 0;
            VsSeekerSystem_SetState(vsSeeker, 2);
        } else if (usability == 0) {
            *vsSeeker->result = 1;
            VsSeekerSystem_SetState(vsSeeker, 6);
        } else {
            *vsSeeker->result = 2;
            VsSeekerSystem_SetState(vsSeeker, 7);
        }
        break;
    case 2:
        Sound_PlayEffect(0x620);
        SystemVars_SetVsSeekerBattery(vsSeeker->varsFlags, 0);
        VsSeekerSystem_SetState(vsSeeker, 3);
        break;
    case 3:
        if (VsSeekerSystem_GetNumActiveAnimations(vsSeeker) == 0) {
            VsSeekerSystem_SetState(vsSeeker, 4);
        }
        break;
    case 4:
        if (VsSeekerSystem_PickRematchTrainers(vsSeeker) == FALSE) {
            *vsSeeker->result = 3;
        }

        VsSeekerSystem_SetState(vsSeeker, 5);
        break;
    case 5:
        if (VsSeekerSystem_GetNumActiveAnimations(vsSeeker) == 0) {
            VsSeekerSystem_SetState(vsSeeker, 8);
        }
        break;
    case 6:
        missingBattery = 100 - SystemVars_GetVsSeekerBattery(vsSeeker->varsFlags);

        if (missingBattery / 10 == 0) {
            numDigits = 1;
        } else if (missingBattery / 100 == 0) {
            numDigits = 2;
        } else {
            numDigits = 3;
        }

        StringTemplate_SetNumber(vsSeeker->template, 0, missingBattery, numDigits, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        VsSeekerSystem_SetState(vsSeeker, 8);
        break;
    case 7:
        VsSeekerSystem_SetState(vsSeeker, 8);
        break;
    case 8:
        Heap_Free(vsSeeker);
        return TRUE;
    }

    return FALSE;
}
