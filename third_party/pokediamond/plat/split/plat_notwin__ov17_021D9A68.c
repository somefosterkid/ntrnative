/* ov17_021D9A68: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/narc.h"
#include "error_handling.h"
#include "game_options.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "../notwin/ov17_021D9A68.h"

u8 ov17_021D9A68(UnkStruct_ov17_021D9A68 *arg0, u32 arg1) {
    MessageLoader *temp_r0;
    String *temp_r4;
    u8 temp_r6;
    u8 var_r0;

    if (arg0->unk_6D0 != NULL) {
        ErrorHandling_AssertFail();
    }
    Window_FillTilemap(arg0->unk_6A8, 0xFU);
    temp_r0 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x151U, 0xDU);
    temp_r4 = MessageLoader_GetNewString(temp_r0, arg1);
    arg0->unk_6D0 = String_Init(0x100U, 0xDU);
    StringTemplate_Format(arg0->unk_6D4, arg0->unk_6D0, temp_r4);
    if (arg0->unk_6C4->unk_16 == 0) {
        var_r0 = Options_TextFrameDelay(arg0->unk_6C8);
    } else {
        var_r0 = 1;
    }
    temp_r6 = Text_AddPrinterWithParamsAndColor(arg0->unk_6A8, 1U, arg0->unk_6D0, 0U, 0U, (u32) var_r0, 0x1020FU, NULL);
    String_Free(temp_r4);
    MessageLoader_Free(temp_r0);
    Window_CopyToVRAM(arg0->unk_6A8);
    return temp_r6;
}
