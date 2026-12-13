/* ov07_02212E64: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "gx_layers.h"
#include "heap.h"

#include "../notwin/ov07_02212D68.h"

void ov07_02212E64(UnkStruct_ov07_02212E64 *arg0) {
    GXLayers_EngineAToggleLayers(0x1FU, 0U);
    Bg_FreeTilemapBuffer(arg0->unk_0C, 3U);
    Bg_FreeTilemapBuffer(arg0->unk_0C, 2U);
    Bg_FreeTilemapBuffer(arg0->unk_0C, 1U);
    Heap_Free(arg0->unk_0C);
}
