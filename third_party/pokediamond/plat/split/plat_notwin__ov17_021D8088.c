/* ov17_021D8088: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "heap.h"
#include "resource_collection.h"

#include "../notwin/ov17_021D7F34.h"

void ov17_021D8088(UnkStruct_ov17_021D8088 *arg0) {
    void *temp_r0;

    arg0->unk_2C = ResourceCollection_New(0x77, HEAP_ID_14);
    temp_r0 = Heap_Alloc(0xEU, 0x1DCU);
    arg0->unk_30 = temp_r0;
    memset(temp_r0, 0, 0x1DCU);
    arg0->unk_34 = 0x77;
}
