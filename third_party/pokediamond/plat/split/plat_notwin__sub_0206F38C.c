/* sub_0206F38C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "nitro/mi/memory.h"

void **sub_0206F38C(void) {
    void **temp_r0;
    void *temp_r0_2;

    temp_r0 = Heap_AllocAtEnd(0xBU, 0x10U);
    MI_CpuFill8(temp_r0, 0U, 0x10U);
    temp_r0_2 = Heap_AllocAtEnd(0xBU, 0xCU);
    *temp_r0 = temp_r0_2;
    MI_CpuFill8(temp_r0_2, 0U, 0xCU);
    return temp_r0;
}
