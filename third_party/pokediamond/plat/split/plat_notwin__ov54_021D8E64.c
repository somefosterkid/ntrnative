/* ov54_021D8E64: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "inlines.h"
#include "message.h"
#include "nnsys/g2d/fmt/g2d_Character_data.h"
#include "string_gf.h"

#include "../notwin/ov54_021D8E64.h"

void ov54_021D8E64(UnkStruct_ov54_021D8E64 *arg0);

void ov54_021D8E64(UnkStruct_ov54_021D8E64 *arg0)
{
    arg0->unk_334 = GfGfxLoader_GetPlttData(NARC_INDEX_GRAPHIC__WORLDTRADE, 8, &arg0->unk_33C, HEAP_ID_51);
    arg0->unk_338 = GfGfxLoader_GetPlttData(NARC_INDEX_GRAPHIC__RECORD, 7, &arg0->unk_340, HEAP_ID_51);
    arg0->unk_324 = Graphics_GetCharData(NARC_INDEX_GRAPHIC__WORLDTRADE, 0x20, 1, &arg0->unk_32C, HEAP_ID_51);
    arg0->unk_328 = Graphics_GetCharData(NARC_INDEX_GRAPHIC__RECORD, 9, 1, &arg0->unk_330, HEAP_ID_51);
}
