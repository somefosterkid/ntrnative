/* Shop_Alloc: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

void *Shop_Alloc(void) {
    void *temp_r0;

    temp_r0 = Heap_Alloc(0xBU, 0x24CU);
    memset(temp_r0, 0, 0x24CU);
    return temp_r0;
}
