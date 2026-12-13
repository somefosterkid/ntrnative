/* ov17_021D99E0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/narc.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "../notwin/ov17_021D970C.h"

void ov17_021D99E0(UnkStruct_ov17_021D99E0 *arg0, u32 arg1) {
    MessageLoader *temp_r0;
    String *temp_r0_2;
    String *temp_r6;

    Window_FillTilemap(arg0->unk_6A8, 0xFU);
    temp_r0 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x151U, 0xDU);
    temp_r6 = MessageLoader_GetNewString(temp_r0, arg1);
    temp_r0_2 = String_Init(0x100U, 0xDU);
    StringTemplate_Format(arg0->unk_6D4, temp_r0_2, temp_r6);
    Text_AddPrinterWithParamsAndColor(arg0->unk_6A8, 1U, temp_r0_2, 0U, 0U, 0U, 0x1020FU, NULL);
    String_Free(temp_r0_2);
    String_Free(temp_r6);
    MessageLoader_Free(temp_r0);
    Window_CopyToVRAM(arg0->unk_6A8);
}
