/* ov05_021DC90C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov05_021DC8BC.h"

void ov05_021DCC38(SysTask *, void *);
s32 ov05_021DCD04(UnkStruct_ov05_021DC8BC *, UnkStruct_ov05_021DC90C *);

s32 ov05_021DC90C(UnkStruct_ov05_021DC8BC *arg0, s32 arg1) {
    UnkStruct_ov05_021DC90C *temp_r4;

    temp_r4 = &arg0->unk_00[arg1];
    if (temp_r4->unk_0C != 0) {
        return 1;
    }
    if (ov05_021DCD04(arg0, temp_r4) == 0) {
        return 0;
    }
    temp_r4->unk_1C = SysTask_Start(ov05_021DCC38, temp_r4, 1U);
    temp_r4->unk_14 = 1;
    temp_r4->unk_18 = 0;
    return 1;
}
