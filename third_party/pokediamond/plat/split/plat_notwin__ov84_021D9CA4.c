/* ov84_021D9CA4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov84_021D93C8.h"

s32 ov84_021DA31C(void *);
s32 ov84_021DA390(void *);

s32 ov84_021D9CA4(UnkStruct_ov84_021D9CA4 *arg0) {
    u32 temp_r4;
    void *temp_r0;

    temp_r4 = OS_DisableInterrupts();
    ov84_021DA390(arg0);
    ov84_021DA31C(arg0);
    temp_r0 = arg0->unk_58;
    if (temp_r0 != NULL) {
        Heap_Free(temp_r0);
    }
    Heap_Free(arg0);
    OS_RestoreInterrupts(temp_r4);
    return 1;
}
