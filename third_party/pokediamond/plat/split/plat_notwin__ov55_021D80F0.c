/* ov55_021D80F0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "font.h"
#include "string_gf.h"
#include "text.h"

void ov55_021D80F0(Window *arg0, String *arg1, u32 arg2, s32 arg3, u32 arg4) {
    s32 temp_r3;
    u32 temp_r1;

    temp_r1 = arg3 - Font_CalcMaxLineWidth(FONT_SYSTEM, arg1, 0U);
    temp_r3 = (s32) (temp_r1 + (temp_r1 >> 0x1F)) >> 1;
    if (arg4 == 0) {
        Text_AddPrinterWithParams(arg0, 0U, arg1, (u32) temp_r3, 1U, arg2, NULL);
        return;
    }
    Text_AddPrinterWithParamsAndColor(arg0, 0U, arg1, (u32) temp_r3, 1U, arg2, arg4, NULL);
}
