#include <nitro.h>

#include "easy3d_object.h"
#include "heap.h"
#include "notwin/ov06_0223AF10.h"

void ov06_0223A39C(Easy3DModel *param0, u32 narcID, u32 memberIdx, enum HeapID heapID);
void ov06_0223A3AC(Easy3DAnim *param0, const Easy3DModel *param1, u32 narcID, u32 memberIdx, enum HeapID heapID, NNSFndAllocator *param5);
void ov6_0223FD68(Easy3DModel *param0);
void ov6_0223FD84(Easy3DAnim *param0, NNSFndAllocator *param1);
void ov6_0223FDAC(Easy3DObject *param0, Easy3DModel *param1);
void ov6_0223FDB4(Easy3DObject *param0, Easy3DAnim *param1);
void ov6_0223FDC4(Easy3DObject *param0, BOOL param1);

void ov06_0223AF10(UnkStruct_ov06_0223AF10 *param0, enum HeapID heapID, NNSFndAllocator *param2)
{
    int v1;

    ov06_0223A39C(&param0->unk_78, 98, 7, heapID);

    for (v1 = 0; v1 < 4; v1++) {
        ov06_0223A3AC(&param0->unk_88[v1], &param0->unk_78, 98, 8 + v1, heapID, param2);
    }

    ov6_0223FDAC(&param0->unk_00, &param0->unk_78);

    for (v1 = 0; v1 < 4; v1++) {
        ov6_0223FDB4(&param0->unk_00, &param0->unk_88[v1]);
    }

    ov6_0223FDC4(&param0->unk_00, 0);
}

void ov06_0223AFD0(UnkStruct_ov06_0223AF10 *param0, NNSFndAllocator *param1);

void ov06_0223B8C0(UnkStruct_ov06_0223AF10 *param0);
