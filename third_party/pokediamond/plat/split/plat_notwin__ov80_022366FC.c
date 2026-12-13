/* GTSWFCInit_ProcessSetupConfirmation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"

#include "../notwin/ov80_02236488.h"

s32 ov80_0222E7A8(void *, s32, s32);
u32 sub_020021AC(Menu *menu, u32 heapID);
void CommManager_EndGlobalWifi(void);

s32 GTSWFCInit_ProcessSetupConfirmation(UnkStruct_ov80_022366FC *arg0) {
    u32 temp_r0;

    temp_r0 = sub_020021AC(arg0->unk_FCC, 0x3EU);
    if (temp_r0 != -1U) {
        if (temp_r0 == -2U) {
            CommManager_EndGlobalWifi();
            ov80_0222E7A8(arg0, 0, 0);
            arg0->unk_2C = 9;
        } else {
            GTSApplication_DisplayStatusMessage(arg0, arg0->unk_B3C, 1, 1, 0xF0F);
            GTSApplication_SetCurrentAndNextScreenInstruction(arg0, 0xA, 2);
            GTSApplication_AddWaitDial(arg0);
        }
    }
    return 3;
}
