/* ov56_02212A1C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "base/dwc_account.h"
#include "bg_window.h"
#include "comm_manager.h"
#include "menu.h"
#include "network_icon.h"
#include "nintendo_wfc/main.h"
#include "sound.h"
#include "struct_defs/wi_fi_list.h"
#include "unk_020363E8.h"
#include "wifi_list.h"

#include "../notwin/ov56_02212A1C.h"

void ov56_02215EA4(void *, u32, u32);
void ov56_022128A4(void *);
void ov56_02215FF4(void *, u32);
void ov56_022160E4(void *, int);
extern const WindowTemplate ov56_02216310;

s32 ov56_02212A1C(UnkStruct_ov56_02212A1C *arg0, s32 arg1) {
    UnkStruct_ov56_02212A1C_1 *v0;

    Sound_SetSceneAndPlayBGM(0xB, 0x497, 1);
    if (CommManager_IsConnectedToWifi()) {
        NetworkIcon_Init();
        ov56_022160E4(arg0, NintendoWFC_GetHostFriendIdx());
        v0 = CommManager_GetUnk00();
        arg0->unk_04 = v0;
        v0->unk_21 = v0->unk_22;
        if (arg0->unk_04->unk_1B == 8) {
            sub_02033208();
            v0 = CommManager_GetUnk00();
            arg0->unk_04 = v0;
            v0->unk_21 = v0->unk_22;
            arg0->unk_3C4 = 0x14;
            arg0->unk_3B0 = 0x40;
        } else {
            ov56_02215EA4(arg0, 0x2B, 0);
            CommTiming_StartSync(0x10);
            arg0->unk_3B0 = 0x3C;
        }
    } else {
        ov56_022128A4(arg0);
        if (DWC_CheckHasProfile(WiFiList_GetUserData(arg0->unk_00)) == 0) {
            Bg_SetPriority(0, 3);
            Bg_SetPriority(3, 2);
            Bg_SetPriority(2, 1);
            Bg_SetPriority(1, 0);
            ov56_02215FF4(arg0, 0x11);
            arg0->unk_17C = Menu_MakeYesNoChoice(arg0->unk_C0, &ov56_02216310, 0x1D9, 0xB, 0x36);
            arg0->unk_3B0 = 6;
        } else if (DWC_CheckValidConsole(WiFiList_GetUserData(arg0->unk_00)) == 0) {
            ov56_02215FF4(arg0, 0x13);
            arg0->unk_3B0 = 3;
        } else {
            ov56_02215EA4(arg0, 0x10, 1);
            arg0->unk_3B0 = 1;
        }
    }
    return arg1;
}
