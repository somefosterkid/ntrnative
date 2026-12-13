/* ov82_0222F740: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "message.h"
#include "render_window.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "../notwin/ov82_0222F740.h"

void ov82_0222F740(UnkStruct_ov82_0222F740 *arg0, u32 arg1) {
    String *temp_r0;

    temp_r0 = String_Init(0x100U, 0x44U);
    MessageLoader_GetString(arg0->unk_B84, arg1, temp_r0);
    StringTemplate_Format(arg0->unk_B78, arg0->unk_B98, temp_r0);
    Window_FillTilemap(&arg0->unk_DC0, 0xFU);
    Window_DrawStandardFrame(&arg0->unk_DC0, 1U, 0x1FU, 0xBU);
    arg0->unk_B9C = (s32) Text_AddPrinterWithParams(&arg0->unk_DC0, 1U, arg0->unk_B98, 0U, 0U, 0U, NULL);
    String_Free(temp_r0);
}
