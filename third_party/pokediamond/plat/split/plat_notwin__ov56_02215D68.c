/* ov56_02215D68: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "comm_manager.h"
#include "menu.h"
#include "nintendo_wfc/main.h"
#include "render_window.h"
#include "sound.h"

#include "../notwin/ov56_02215D68.h"

void ov56_02215EA4(void *, u32, BOOL);
void ov56_02216120(void *);
int ov56_02211F10(u16);
void ov56_022161DC(void *);
void ov56_0221617C(void *, int);
void ov56_022160E4(void *, int);

s32 ov56_02215D68(UnkStruct_ov56_02215D68 *arg0, s32 arg1) {
    u32 ret;
    int v1;

    if (CommManager_GetMatchmakingState() >= 3) {
        Menu_DestroyForExit(arg0->unk_17C, 0x36);
        ov56_02215EA4(arg0, 0x40, 0);
        arg0->unk_3B0 = 0x1C;
    } else if (sub_02033250()) {
        Menu_DestroyForExit(arg0->unk_17C, 0x36);
        Sound_AdjustVolumeForVoiceChat(arg0);
    } else {
        ret = Menu_ProcessInputAndHandleExit(arg0->unk_17C, 0x36);
        if (ret == -1U) {
            return arg1;
        }
        if (ret == 0) {
            v1 = ov56_02211F10(arg0->unk_3E4);
            if (v1 != 0x11 && NintendoWFC_GetFriendStatus(arg0->unk_3E8 - 1) == 6 && sub_02032FDC(arg0->unk_3E8 - 1)) {
                sub_02031400(0);
                ov56_022161DC(arg0);
                ov56_0221617C(arg0, v1);
                ov56_022160E4(arg0, arg0->unk_3E8 - 1);
                ov56_02215EA4(arg0, 0xD, 0);
                arg0->unk_180 = Window_AddWaitDial(&arg0->unk_33C, 0x1E2);
                if (v1 != 1) {
                    arg0->unk_3B0 = 0x2C;
                    return arg1;
                }
                arg0->unk_3B0 = 0x15;
                return arg1;
            }
        }
        ov56_02216120(arg0);
        arg0->unk_3B0 = 0x13;
        return arg1;
    }
    return arg1;
}
