/* ov56_02213388: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "field_comm_manager.h"
#include "render_window.h"
#include "system.h"
#include "wifi_list.h"

#include "../notwin/ov56_02213388.h"
#include "dpcall/sub_020331C4.h"

s32 ov56_02213388(UnkStruct_ov56_02213388 *arg0, s32 arg1) {
    if (3 & gSystem.pressedKeys) {
        if (arg0->unk_3BC == 1) {
            arg0->unk_3B4 = 0xA;
            arg0->unk_3B0 = 0x22;
            sub_020331C4();
        } else if (WiFiList_GetValidFriendsCount(arg0->unk_00) == 0) {
            ov56_02215EA4(arg0, 0x19, 1);
            arg0->unk_3B0 = 0x3A;
            arg0->unk_3C4 = 1;
        } else {
            ov56_02212E0C(arg0, 0x10);
            ov56_02212EFC(arg0);
            arg0->unk_3B0 = 0x12;
            if (Window_IsInUse(&arg0->unk_36C) != 0) {
                Window_EraseMessageBox(&arg0->unk_36C, 0U);
                Window_Remove(&arg0->unk_36C);
            }
        }
    }
    return arg1;
}
