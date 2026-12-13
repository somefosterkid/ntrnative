/* ov06_0223A6DC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov06_0223A6DC.h"

void SysTask_Destroy(void *task);

s32 ov06_0223A328(UnkStruct_ov06_0223A328 *arg0, s32 arg1);
void ov6_0223FD00(UnkStruct_ov06_0223A328 *param0, s32 param1, s32 param2, s32 param3);

void ov06_0223A6DC(UnkStruct_ov06_0223A6DC *arg0)
{
    switch (arg0->state) {
    case 0:
        arg0->counter++;
        if (ov06_0223A328(&arg0->unk_00, arg0->counter) == 1) {
            ov6_0223FD00(&arg0->unk_00, arg0->unk_14, 0, arg0->unk_18);
            arg0->counter = 0;
            arg0->state++;
            return;
        }
        break;
    case 1:
        arg0->counter++;
        if (ov06_0223A328(&arg0->unk_00, arg0->counter) == 1) {
            arg0->state++;
            return;
        }
        break;
    case 2:
        SysTask_Destroy(arg0->task);
        arg0->task = NULL;
        arg0->state++;
        break;
    case 3:
        break;
    }
}
