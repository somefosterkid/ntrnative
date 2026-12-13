/* ov17_021D80B4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "resource_collection.h"

#include "../notwin/ov17_021D7F34.h"

void ov17_021D80B4(UnkStruct_ov17_021D80B4 *arg0) {
    Heap_Free(arg0->unk_30);
    ResourceCollection_Delete(arg0->unk_2C);
    arg0->unk_34 = 0;
}
