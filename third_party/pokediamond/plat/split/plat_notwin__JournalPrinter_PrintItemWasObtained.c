/* JournalPrinter_PrintItemWasObtained: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "../notwin/ov67_021D8914.h"

void JournalPrinter_PrintItemWasObtained(UnkStruct_JournalPrinter_PrintItemWasObtained *arg0, Window *arg1, UnkStruct_JournalPrinter_PrintItemWasObtained_1 *arg2, s32 arg3) {
    Window *sp10;
    String *temp_r7;

    sp10 = arg1;
    temp_r7 = MessageLoader_GetNewString(arg0->unk_50, 0x1DU);
    StringTemplate_SetItemName(arg0->unk_54, 0U, (u32) arg2->unk_06);
    StringTemplate_Format(arg0->unk_54, arg0->unk_58, temp_r7);
    Text_AddPrinterWithParamsAndColor(sp10, 0U, arg0->unk_58, 0U, (arg3 * 0x10) + 0x10, 0xFFU, 0x10200U, NULL);
    String_Free(temp_r7);
}
