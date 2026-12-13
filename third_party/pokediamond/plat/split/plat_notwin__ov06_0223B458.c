/* ov06_0223B458: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "easy3d_object.h"
#include "heap.h"
#include "inlines.h"
#include "nnsys/fnd/allocator.h"

#include "../notwin/ov06_0223B458.h"

void ov06_0223A39C(Easy3DModel *param0, u32 narcID, u32 memberIdx, enum HeapID heapID);
void ov06_0223A3AC(Easy3DAnim *param0, const Easy3DModel *param1, u32 narcID, u32 memberIdx, enum HeapID heapID, NNSFndAllocator *param5);
void ov06_0223A3F0(Easy3DObject *param0, Easy3DModel *param1);
void ov06_0223A3F8(Easy3DObject *param0, Easy3DAnim *param1);
void ov06_0223A408(Easy3DObject *param0, BOOL param1);

UnkStruct_ov06_0223B458 *ov06_0223B458(enum HeapID heapID, u32 memberIdx)
{
    UnkStruct_ov06_0223B458 *v0;
    int v1;

    v0 = Heap_Alloc(heapID, sizeof(UnkStruct_ov06_0223B458));
    memset(v0, 0, sizeof(UnkStruct_ov06_0223B458));
    HeapExp_FndInitAllocator(&v0->unk_C4, heapID, 32);
    ov06_0223A39C(&v0->unk_78, 98, memberIdx, heapID);

    for (v1 = 0; v1 < 3; v1++) {
        ov06_0223A3AC(&v0->unk_88[v1], &v0->unk_78, 98, 1 + v1, heapID, &v0->unk_C4);
    }

    ov06_0223A3F0(&v0->unk_00, &v0->unk_78);

    for (v1 = 0; v1 < 3; v1++) {
        ov06_0223A3F8(&v0->unk_00, &v0->unk_88[v1]);
    }

    ov06_0223A408(&v0->unk_00, 0);
    return v0;
}
