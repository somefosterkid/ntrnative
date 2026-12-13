/* ov84_021D821C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov84_021D821C.h"

void ov84_021D821C(UnkStruct_ov84_021D821C *arg0) {
    void *temp_r0;
    void *temp_r0_2;

    if (arg0 != NULL) {
        temp_r0 = arg0->unk_00;
        if (temp_r0 != NULL) {
            Heap_Free(temp_r0);
        }
        temp_r0_2 = arg0->unk_04;
        if (temp_r0_2 != NULL) {
            Heap_Free(temp_r0_2);
        }
        Heap_Free(arg0);
    }
}
