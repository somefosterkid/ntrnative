/* UndergroundTextPrinter_SetTwoDigitNumber: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/string.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov18_0224DD10.h"

void UndergroundTextPrinter_SetTwoDigitNumber(UnkStruct_ov18_0224DE7C *arg0, s32 arg1) {
    StringTemplate_SetNumber(arg0->unk_28, 6U, arg1, 2U, PADDING_MODE_NONE, CHARSET_MODE_EN);
    arg0->unk_40 = (s32) (2 | arg0->unk_40);
}
