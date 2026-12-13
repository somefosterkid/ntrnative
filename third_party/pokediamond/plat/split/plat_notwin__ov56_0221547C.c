/* ov56_0221547C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"

#include "../notwin/ov56_02214470.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

s32 ov56_0221547C(UnkStruct_ov56_0221547C *arg0, s32 arg1) {
    Bg_ClearTilemap(arg0->unk_C0, 3U);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__WIFIP2PMATCH, 5U, arg0->unk_C0, 0U, 0U, 0U, 0, HEAP_ID_54);
    arg0->unk_3CC = 0;
    arg0->unk_3B0 = 0x12;
    return arg1;
}
