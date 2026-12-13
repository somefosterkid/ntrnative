/* ov82_0222F4D8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "message.h"
#include "render_window.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "../notwin/ov82_0222F4D8.h"

void ov82_0222F4D8(UnkStruct_ov82_0222F4D8 *arg0, MessageLoader *arg1, u32 arg2, u32 arg3) {
    String *temp_r0;

    temp_r0 = MessageLoader_GetNewString(arg1, arg2);
    StringTemplate_Format(arg0->unk_B78, arg0->unk_B88, temp_r0);
    Window_FillTilemap(&arg0->unk_D80, 0xFU);
    Window_DrawMessageBoxWithScrollCursor(&arg0->unk_D80, 0U, 1U, 0xAU);
    arg0->unk_B9C = (s32) Text_AddPrinterWithParams(&arg0->unk_D80, 1U, arg0->unk_B88, 0U, 0U, arg3, NULL);
    String_Free(temp_r0);
}
