/* ov84_021DA390: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov84_021D93C8.h"

void SysTask_Destroy(void *task);

void ov84_021DA390(UnkStruct_ov84_021DA390 *arg0) {
    SysTask *temp_r0;

    temp_r0 = arg0->unk_E4;
    if (temp_r0 != NULL) {
        SysTask_Destroy(temp_r0);
    }
}
