/* GTSSelectMon_AllocState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "message.h"
#include "string_gf.h"

#include "../notwin/ov80_02231CBC.h"

void GTSSelectMon_AllocState(UnkStruct_ov80_0223205C *arg0) {
    s32 temp_r0;

    arg0->unk_B44 = String_Init(0x12U, 0x3EU);
    arg0->unk_B4C = String_Init(0xB4U, 0x3EU);
    temp_r0 = arg0->unk_24;
    if (temp_r0 == 5) {
        arg0->unk_B50 = MessageLoader_GetNewString(arg0->unk_B34, 0x15U);
    } else if (temp_r0 == 6) {
        arg0->unk_B50 = MessageLoader_GetNewString(arg0->unk_B34, 0x11U);
    }
    arg0->unk_B48 = MessageLoader_GetNewString(arg0->unk_B34, 0x67U);
    if (arg0->unk_BA == 0x1E) {
        arg0->unk_BA = 0U;
    }
    arg0->unk_1004 = Heap_Alloc(0x3EU, 0x78U);
}
