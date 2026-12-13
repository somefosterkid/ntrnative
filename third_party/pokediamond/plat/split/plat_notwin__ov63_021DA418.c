/* ov63_021DA418: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "heap.h"

#include "../notwin/ov63_021D93F0.h"

void ov63_021DA418(UnkStruct_ov63_021DA418 *arg0) {
    if (arg0->unk_28E != 0) {
        Bg_FreeTilemapBuffer(arg0->unk_0C, 1U);
        Bg_FreeTilemapBuffer(arg0->unk_0C, 2U);
        Bg_FreeTilemapBuffer(arg0->unk_0C, 3U);
        Bg_FreeTilemapBuffer(arg0->unk_0C, 0U);
        Bg_FreeTilemapBuffer(arg0->unk_0C, 5U);
        Heap_Free(arg0->unk_0C);
        arg0->unk_28E = 0U;
    }
    if (arg0->unk_28F != 0) {
        Heap_Free(arg0->unk_29C);
        arg0->unk_28F = 0U;
    }
}
