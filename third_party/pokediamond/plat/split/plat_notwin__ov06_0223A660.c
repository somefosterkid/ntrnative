/* ov06_0223A660: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov06_0223A644.h"

void SysTask_Destroy(void *task);

void ov06_0223A660(UnkStruct_ov06_0223A660 *arg0) {
    SysTask *temp_r0;

    temp_r0 = arg0->unk_20;
    if (temp_r0 != NULL) {
        SysTask_Destroy(temp_r0);
        arg0->unk_20 = NULL;
    }
    Heap_Free(arg0);
}
