/* ov82_0222F7C0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/string.h"
#include "render_window.h"
#include "string_gf.h"
#include "string_template.h"

#include "../notwin/ov82_0222F740.h"

s32 ov82_0222F740(void *, s32);

void ov82_0222F7C0(UnkStruct_ov82_0222F7C0 *arg0, s32 arg1, s32 arg2) {
    s32 var_r4;

    var_r4 = arg1;
    if (var_r4 == -1) {
        var_r4 = 0xB;
    }
    StringTemplate_SetNumber(arg0->unk_B78, 0U, arg2, 5U, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    Window_EraseMessageBox(&arg0->unk_D80, 1U);
    ov82_0222F740(arg0, var_r4);
}
