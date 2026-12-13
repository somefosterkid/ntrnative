/* ov06_0223ACC0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

s32 ov06_0223AFD0(s32, s32);

void ov06_0223ACC0(void *arg0) {
    ov06_0223AFD0(arg0 + 0x34, arg0 + 0x12C);
    Heap_Free(arg0);
}
