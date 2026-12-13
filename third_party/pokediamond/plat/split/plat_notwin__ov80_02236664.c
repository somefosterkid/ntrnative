/* GTSWFCInit_InitTitle: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "message.h"
#include "string_gf.h"

#include "../notwin/ov80_02236488.h"

void GTSWFCInit_InitTitle(UnkStruct_ov80_02236664 *arg0) {
    arg0->unk_B4C = String_Init(0xB4U, 0x3EU);
    arg0->unk_B7C = String_Init(0x100U, 0x3EU);
    arg0->unk_B50 = MessageLoader_GetNewString(arg0->unk_B34, 0x1FU);
}
