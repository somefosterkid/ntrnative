/* ov84_021D7A84: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "heap.h"

#include "../notwin/ov84_021D7958.h"

void ov84_021D7A84(UnkStruct_ov84_021D7A84 *arg0) {
    Bg_FreeTilemapBuffer(arg0->unk_04, 1U);
    Bg_FreeTilemapBuffer(arg0->unk_04, 5U);
    Heap_Free(arg0->unk_04);
}
