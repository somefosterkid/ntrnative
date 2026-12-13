/* ov56_0221313C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "communication_information.h"
#include "field_comm_manager.h"
#include "menu.h"

#include "../notwin/ov56_0221313C.h"
#include "dpcall/sub_020331C4.h"

s32 ov56_0221313C(UnkStruct_ov56_0221313C *arg0, s32 arg1) {
    u32 input = Menu_ProcessInputAndHandleExit(arg0->unk_17C, 0x36);

    if (input == -1) {
        return arg1;
    }
    if (input == 0) {
        sub_020331C4();
        ov56_0221617C(arg0, 0x10);
        arg0->unk_3B0 = 0xD;
    } else {
        sub_020331C4();
        CommInfo_Delete();
        arg0->unk_3B4 = 8;
        arg0->unk_3B0 = 0x22;
    }
    ov56_02216120(arg0);
    return arg1;
}
