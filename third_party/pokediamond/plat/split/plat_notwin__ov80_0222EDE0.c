/* GTSMainMenu_LoadTitle: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "message.h"
#include "string_gf.h"

#include "../notwin/ov80_0222EB40.h"

void GTSMainMenu_LoadTitle(UnkStruct_ov80_0222EDE0 *arg0) {
    arg0->unk_B4C = String_Init(0xB4U, 0x3EU);
    arg0->unk_B50 = MessageLoader_GetNewString(arg0->unk_B34, 0x27U);
}
