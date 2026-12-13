/* StartApproachingTrainerTask: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/sub_0205CA80.h"

void SysTask_ApproachingTrainer(SysTask *, void *);

SysTask *StartApproachingTrainerTask(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 sp0;
    SysTask *temp_r0;
    UnkStruct_sub_0205CA80 *temp_r0_2;

    sp0 = arg3;
    temp_r0_2 = Heap_AllocAtEnd(4U, 0x2CU);
    if (temp_r0_2 == NULL) {
        ErrorHandling_AssertFail();
    }
    memset(temp_r0_2, 0, 0x2CU);
    temp_r0_2->unk_08 = arg2;
    temp_r0_2->unk_0C = sp0;
    temp_r0_2->unk_10 = arg4;
    temp_r0_2->unk_14 = arg5;
    temp_r0_2->unk_18 = arg6;
    temp_r0_2->unk_24 = arg0;
    temp_r0_2->unk_28 = arg1;
    temp_r0 = SysTask_Start(SysTask_ApproachingTrainer, temp_r0_2, 0xFFU);
    if (temp_r0 == NULL) {
        ErrorHandling_AssertFail();
    }
    return temp_r0;
}
