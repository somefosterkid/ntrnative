#include "global.h"

#include "heap.h"
#include "overlay_91.h"
#include "overlay_91_unk_struct_ov115_02260be4.h"

UnkStruct_ov115_02260BE4 *ov91_0225CCC4(enum HeapID heapID, u32 arg1, u32 arg2, const UnkStruct_ov115_02262F50 *arg3) {
    UnkStruct_ov115_02260BE4 *v0;

    v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov115_02260BE4));
    memset(v0, 0, sizeof(UnkStruct_ov115_02260BE4));
    v0->unk_00 = arg1;
    v0->unk_08 = arg2;
    v0->unk_30 = arg3;
    v0->unk_04 = 1;
    return v0;
}
