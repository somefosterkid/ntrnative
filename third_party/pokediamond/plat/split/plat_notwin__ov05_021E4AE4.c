/* ov05_021E4AE4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (ld2), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "overlay005/resource_heap.h"

#include "../notwin/ov05_021E4AE4.h"

void *ov05_021F5A20(ResourceHeap *resHeap, u32 size, BOOL allocAtEnd);
void ResetAllRenderers(UnkStruct_ov05_021E4AE4 *);
void OpenArchive(UnkStruct_ov05_021E4AE4 *);

UnkStruct_ov05_021E4AE4 *ov05_021E4AE4(s32 arg0, s32 arg1, enum HeapID arg2, u32 arg3) {
    ResourceHeap *heap;
    UnkStruct_ov05_021E4AE4 *work;

    heap = ResourceHeap_New(arg2, HEAP_ID_66, arg3, 0);
    work = ov05_021F5A20(heap, sizeof(UnkStruct_ov05_021E4AE4), 0);
    memset(work, 0, sizeof(UnkStruct_ov05_021E4AE4));
    work->unk_00 = arg2;
    work->unk_04 = HEAP_ID_66;
    work->unk_08 = arg1;
    work->unk_14 = heap;
    work->unk_18 = arg0;
    work->unk_1C = ov05_021F5A20(heap, arg1 * 8, 0);
    ResetAllRenderers(work);
    OpenArchive(work);
    return work;
}
