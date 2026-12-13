/* ov05_021E4080: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hv1), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "heap.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"

void *ov05_021E4080(NNSG2dCharacterData *charData, enum HeapID heapID, u32 *size, u32 unk5)
{
    u32 *src = (u32 *)charData->pRawData + unk5;
    u32 *dst = Heap_Alloc(heapID, 64 * 8 * sizeof(u32));
    int i, j, k;

    for (i = 0; i < 64; i++) {
        u32 *row = dst + (i % 8) + (i / 8) * 64;

        for (j = 0, k = 0; j < 8; j++, k += 8) {
            row[k] = src[i * charData->W + j];
        }
    }

    *size = 64 * 8 * sizeof(u32);
    return dst;
}
