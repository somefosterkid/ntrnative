/* ov54_021D799C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov54_021D8E64.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "message.h"
#include "string_gf.h"

void *sub_02053708(u32 heapId);
void ov54_021D8E64(UnkStruct_ov54_021D8E64 *arg0);
void ov54_021D799C(UnkStruct_ov54_021D8E64 *arg0);

void ov54_021D799C(UnkStruct_ov54_021D8E64 *arg0)
{
    int i;

    for (i = 0; i < 5; i++) {
        arg0->unk_2C[i] = String_Init(8, HEAP_ID_51);
        arg0->unk_364[i].unk_00 = 0;
        arg0->unk_364[i].unk_04 = 0;
        arg0->unk_38C[i] = 0;
    }

    arg0->unk_44 = String_Init(0xB4, HEAP_ID_51);
    arg0->unk_48 = String_Init(0x28, HEAP_ID_51);
    arg0->unk_344 = 0;
    MessageLoader_GetString(arg0->unk_28, 0x11, arg0->unk_48);
    ov54_021D8E64(arg0);
    arg0->unk_3A8 = sub_02053708(HEAP_ID_51);
    arg0->unk_0C = 0;
    arg0->unk_14 = 0;
    arg0->unk_10 = 0;
    arg0->unk_18 = GfGfxLoader_GetPlttData(NARC_INDEX_GRAPHIC__RECORD, 1, &arg0->unk_1C, HEAP_ID_51);
    arg0->unk_4A44 = 0;
    arg0->unk_320 = 0;
    arg0->unk_4A48 = 2;
}
