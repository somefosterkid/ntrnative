/* UndergroundTextPrinter_SetSingleDigitNumber: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/string.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov18_0224DD10.h"

void UndergroundTextPrinter_SetSingleDigitNumber(UnkStruct_ov18_0224DE5C *arg0, u32 arg1, s32 arg2) {
    StringTemplate_SetNumber(arg0->unk_28, arg1, arg2, 1U, PADDING_MODE_NONE, CHARSET_MODE_EN);
    arg0->unk_40 = (s32) (2 | arg0->unk_40);
}
