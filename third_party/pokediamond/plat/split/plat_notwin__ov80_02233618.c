/* ov80_02233618: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/screens/deposit.h"
#include "heap.h"
#include "message.h"
#include "nitro/mi/memory.h"
#include "string_gf.h"

#include "../notwin/ov80_02233500.h"

s32 ov80_022346D8(void *);

void ov80_02233618(UnkStruct_ov80_02233618 *arg0) {
    arg0->unk_B4C = String_Init(0xB4U, 0x3EU);
    arg0->unk_B50 = MessageLoader_GetNewString(arg0->unk_B34, 0x5AU);
    arg0->unk_FE0 = Heap_Alloc(0x3EU, sizeof(UnkStruct_ov80_02233618_1));
    MIi_CpuClearFast(0U, arg0->unk_FE0, sizeof(UnkStruct_ov80_02233618_1));
    arg0->unk_FE0->unk_18 = GTS_LoadAlphabeticalPokedex(0x3E, 0, arg0->unk_FE0->unk_1C);
    arg0->unk_FE0->unk_14 = GTS_LoadNationalDexLookup(0x3E);
    ov80_022346D8(arg0->unk_1018);
}
