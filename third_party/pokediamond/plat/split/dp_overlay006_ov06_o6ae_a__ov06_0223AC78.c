#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "heap.h"
#include "notwin/ov06_0223A7DC.h"
#include "notwin/ov06_0223AF10.h"

void ov06_0223AF10(UnkStruct_ov06_0223AF10 *param0, enum HeapID heapID, NNSFndAllocator *param2);

UnkStruct_ov06_0223ACD8 *ov06_0223AC78(enum HeapID heapID, u32 param1)
{
    UnkStruct_ov06_0223ACD8 *v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov06_0223ACD8));

    memset(v0, 0, sizeof(UnkStruct_ov06_0223ACD8));
    v0->unk_04 = param1;
    v0->state = 0;
    v0->heapID = heapID;

    HeapExp_FndInitAllocator(&v0->allocator, heapID, 32);
    ov06_0223AF10((UnkStruct_ov06_0223AF10 *)&v0->unk_34, v0->heapID, &v0->allocator);

    return v0;
}
