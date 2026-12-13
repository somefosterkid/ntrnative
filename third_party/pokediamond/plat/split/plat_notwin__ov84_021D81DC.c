/* ov84_021D81DC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "nnsys/g2d/fmt/g2d_Anim_data.h"
#include "nnsys/g2d/fmt/g2d_Cell_data.h"

#include "../notwin/ov84_021D821C.h"

void *GfGfxLoader_GetAnimBank(int narcID, int memberNo, BOOL compressed, NNSG2dAnimBankData **ppAnimBank, int heapID);
void *GfGfxLoader_GetCellBank(int narcID, int memberNo, BOOL compressed, NNSG2dCellDataBank **ppCellBank, int heapID);

UnkStruct_ov84_021D821C *ov84_021D81DC(int narcID, int cellIdx, int animIdx) {
    UnkStruct_ov84_021D821C *temp_r0;

    temp_r0 = Heap_Alloc(0x4BU, sizeof(UnkStruct_ov84_021D821C));
    if (temp_r0 != NULL) {
        temp_r0->unk_00 = GfGfxLoader_GetCellBank(narcID, cellIdx, 0, &temp_r0->unk_08, 0x4B);
        temp_r0->unk_04 = GfGfxLoader_GetAnimBank(narcID, animIdx, 0, &temp_r0->unk_0C, 0x4B);
    }
    return temp_r0;
}
