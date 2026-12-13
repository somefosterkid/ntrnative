/* ov17_021D9B74: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "string_template.h"

#include "../notwin/ov17_021D9B74.h"

s32 ov17_021D9918(void *, s32, s32, s32, s32, s32);

void ov17_021D9B74(UnkStruct_ov17_021D9B74 *arg0, s32 arg1) {
    ov17_021D9918(arg0, arg1, 2, 0x13, 0x1B, 4);
    arg0->unk_6D4 = StringTemplate_Default(0xDU);
}
