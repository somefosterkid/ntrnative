/* ov82_0222E4AC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "message.h"
#include "string_gf.h"

#include "../notwin/ov82_0222E264.h"

void ov82_0222E4AC(UnkStruct_ov82_0222E4AC *arg0) {
    arg0->unk_B88 = String_Init(0xB4U, 0x44U);
    arg0->unk_B90 = String_Init(4U, 0x44U);
    arg0->unk_B94 = String_Init(3U, 0x44U);
    arg0->unk_B8C = MessageLoader_GetNewString(arg0->unk_B7C, 0xAU);
    arg0->unk_B98 = String_Init(0x100U, 0x44U);
}
