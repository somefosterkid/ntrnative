#include "global.h"

#include "constants/heap.h"

#include "filesystem_files_def.h"
#include "gf_gfx_loader.h"
#include "heap.h"
#include "overlay_41_unk_struct_ov22_0225af68.h"

typedef enum HeapID HeapID;

void ov41_02249F7C(BgConfig *, int, const NNSG2dScreenData *, int, int, int, int, int, int);

void ov41_02249CF8(UnkStruct_ov22_02259820 *param_1, s32 param_2);

void ov41_02249CF8(UnkStruct_ov22_02259820 *param_1, s32 param_2) {
    s32 iVar1;
    void *ptr;
    s32 memberNo;
    const UnkStruct_ov22_022597BC *puVar2;
    NNSG2dScreenData *apNStack_14;

    iVar1 = param_1->unk_0C;
    param_1->unk_0C = iVar1 + param_2;
    if (iVar1 + param_2 > param_1->unk_08) {
        param_1->unk_0C = 0;
        if (param_1->unk_10 == 0) {
            memberNo = param_1->unk_04;
            param_1->unk_10 = 1;
        } else {
            memberNo = param_1->unk_00->unk_08;
            param_1->unk_10 = 0;
        }
        ptr = (void *)(GfGfxLoader_GetScrnData((NarcId)param_1->unk_00->narcID, memberNo, 0, &apNStack_14, (HeapID)(param_1->unk_14)));
        puVar2 = param_1->unk_00;
        ov41_02249F7C(puVar2->unk_00, puVar2->unk_1C, apNStack_14, puVar2->unk_14, puVar2->unk_18, puVar2->unk_0C, puVar2->unk_10, puVar2->unk_28, puVar2->unk_20);
        Heap_Free(ptr);
    }
    return;
}
