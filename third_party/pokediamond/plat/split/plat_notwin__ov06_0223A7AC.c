/* ov06_0223A7AC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov06_0223A7AC.h"

void ov06_0223A8A8(SysTask *, void *);

void ov06_0223A7AC(UnkStruct_ov06_0223A7AC *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unk_12C = 0;
    arg0->unk_134 = arg1;
    arg0->unk_138 = arg2;
    arg0->unk_13C = arg3;
    SysTask_Start(ov06_0223A8A8, arg0, 0x400U);
}
