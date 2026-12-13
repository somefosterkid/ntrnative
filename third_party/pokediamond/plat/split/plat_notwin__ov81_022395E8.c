/* BallBounceState_Free: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov81_02239578.h"

void SysTask_Destroy(void *task);
void *sub_0201B6C8(SysTask *task);

void BallBounceState_Free(UnkStruct_ov81_022395E8 *arg0) {
    SysTask *temp_r0;

    temp_r0 = arg0->unk_68;
    if (temp_r0 != NULL) {
        Heap_Free(sub_0201B6C8(temp_r0));
        SysTask_Destroy(arg0->unk_68);
        arg0->unk_68 = NULL;
    }
}
