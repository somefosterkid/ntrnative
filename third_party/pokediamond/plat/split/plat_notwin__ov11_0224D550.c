/* ov11_0224D550: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_0224D550.h"

void SysTask_SetupUI(SysTask *, void *);

void ov11_0224D550(s32 arg0) {
    UnkStruct_ov11_0224D550 *temp_r0;

    temp_r0 = Heap_Alloc(5U, 0x18U);
    temp_r0->unk_00 = arg0;
    temp_r0->unk_14 = 0;
    temp_r0->unk_15 = 0;
    SysTask_Start(SysTask_SetupUI, temp_r0, 0U);
}
