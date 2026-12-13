/* TerrainAttributes_Free: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/unk_0204A368.h"

void TerrainAttributes_Free(UnkStruct_sub_0204A390 *arg0) {
    void *temp_r0;

    temp_r0 = arg0->unk_54;
    if (temp_r0 != NULL) {
        Heap_Free(temp_r0);
        arg0->unk_54 = NULL;
    }
}
