/* ov17_021D9BA4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/string.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov17_021D9BA4.h"

void ov17_021D9BA4(UnkStruct_ov17_021D9BA4 *arg0, u32 arg1, s32 arg2) {
    StringTemplate_SetNumber(arg0->unk_6D4, arg1, arg2, 2U, PADDING_MODE_NONE, CHARSET_MODE_EN);
}
