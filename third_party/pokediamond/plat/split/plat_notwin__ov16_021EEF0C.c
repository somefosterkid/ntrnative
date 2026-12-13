/* ov16_021EEF0C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov16_021EEF0C.h"

s32 ov16_021EEFA4(void *, void *);
void ov16_021EF90C(SysTask *, void *);
s32 ov16_021EF9B8(s32, s32);
s32 ov16_021EF9D8(s32, s32, s32, s32, s32, s32, s32);

void *ov16_021EEF0C(UnkStruct_ov16_021EEF0C *arg0) {
    UnkStruct_ov16_021EEF0C_1 *temp_r0;

    temp_r0 = Heap_Alloc(arg0->unk_0C, 0x1E8U);
    memset(temp_r0, 0, 0x1E8U);
    ov16_021EEFA4(temp_r0, arg0);
    ov16_021EF9B8(temp_r0->unk_08, temp_r0->unk_0C);
    ov16_021EF9D8(temp_r0->unk_08, temp_r0->unk_0C, 0xA, 0xF, 0, 0, 0);
    temp_r0->unk_1C0 = SysTask_Start(ov16_021EF90C, temp_r0, 0U);
    return temp_r0;
}
