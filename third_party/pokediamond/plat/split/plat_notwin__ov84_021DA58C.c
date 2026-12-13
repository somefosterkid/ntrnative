/* ov84_021DA58C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov84_end_credits.h"

void ov84_021DA5F0(SysTask *, void *);

SysTask *ov84_021DA58C(const u8 *rows, int count, int interval, int subScreen, const u16 *palette) {
    int sp0;
    SysTask *temp_r0;
    DpEndCreditsPaletteCycle *temp_r0_2;

    sp0 = subScreen;
    temp_r0_2 = Heap_Alloc(0x4BU, sizeof(DpEndCreditsPaletteCycle));
    if (temp_r0_2 != NULL) {
        temp_r0_2->timer = 0;
        temp_r0_2->index = 0;
        temp_r0_2->palette = palette;
        temp_r0_2->rows = rows;
        temp_r0_2->count = count;
        temp_r0_2->interval = interval;
        temp_r0_2->subScreen = sp0;
        temp_r0 = SysTask_ExecuteAfterVBlank(ov84_021DA5F0, temp_r0_2, 2U);
        if (temp_r0 == NULL) {
            Heap_Free(temp_r0_2);
        }
        return temp_r0;
    }
    return NULL;
}
