/* ov56_02212B84: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "comm_manager.h"
#include "menu.h"
#include "render_window.h"
#include "savedata.h"

#include "../notwin/ov56_02212B84.h"

s32 ov56_02212B84(UnkStruct_ov56_02212B84 *arg0, s32 arg1) {
    u32 input = Menu_ProcessInputAndHandleExit(arg0->unk_17C, 0x36);

    if (input == -1) {
        return arg1;
    }
    if (input == 0) {
        arg0->unk_04 = CommManager_LoginWifiBattleServer(arg0->unk_C4, 0x4A4);
        ov56_02215EA4(arg0, 0x16, 1);
        arg0->unk_180 = Window_AddWaitDial(&arg0->unk_33C, 0x1E2);
        arg0->unk_3B0 = 0xE;
    } else {
        arg0->unk_3B0 = 0x22;
    }
    return arg1;
}
