/* RenderHeight: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/narc.h"
#include "message.h"
#include "string_gf.h"
#include "text.h"

void RenderHeight(Window *arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 sp10;
    MessageLoader *temp_r0;
    String *temp_r4;

    sp10 = arg2;
    temp_r4 = String_Init(0x40U, arg1);
    temp_r0 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x26CU, arg1);
    MessageLoader_GetString(temp_r0, sp10, temp_r4);
    Text_AddPrinterWithParamsAndColor(arg0, 0U, temp_r4, 0xB8U, 0x58U, 0U, arg3, NULL);
    String_Free(temp_r4);
    MessageLoader_Free(temp_r0);
}
