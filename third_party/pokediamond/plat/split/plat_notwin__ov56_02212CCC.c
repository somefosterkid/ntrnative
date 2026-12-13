/* ov56_02212CCC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "comm_manager.h"
#include "menu.h"
#include "render_window.h"
#include "savedata.h"
#include "struct_defs/wi_fi_list.h"
#include "wifi_list.h"

#include "../notwin/ov56_02212CCC.h"

void ov56_02215EA4(void *, u32, u32);

s32 ov56_02212CCC(UnkStruct_ov56_02212CCC *arg0, s32 arg1) {
    u32 ret = Menu_ProcessInputAndHandleExit(arg0->unk_17C, 0x36);
    if (ret == -1U) {
        return arg1;
    }
    Window_EraseMessageBox(&arg0->unk_36C, 0);
    Window_Remove(&arg0->unk_36C);
    if (ret == 0) {
        WiFiList_Init(arg0->unk_00);
        arg0->unk_3B0 = 0xE;
        arg0->unk_04 = CommManager_LoginWifiBattleServer(arg0->unk_C4, 0x4A4);
        ov56_02215EA4(arg0, 0x16, 1);
        arg0->unk_180 = Window_AddWaitDial(&arg0->unk_33C, 0x1E2);
        arg0->unk_3D0 = 1;
    } else {
        arg0->unk_3B0 = 0x22;
    }
    return arg1;
}
