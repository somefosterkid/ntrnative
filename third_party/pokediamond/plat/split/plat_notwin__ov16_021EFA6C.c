/* ov16_021EFA6C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/narc.h"
#include "message.h"
#include "string_gf.h"
#include "text.h"

void ov16_021EFA6C(Window *arg0, u32 arg1) {
    MessageLoader *temp_r0;
    String *temp_r5;

    temp_r5 = String_Init(0x40U, arg1);
    temp_r0 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x266U, arg1);
    MessageLoader_GetString(temp_r0, 0x6DU, temp_r5);
    Text_AddPrinterWithParamsAndColor(arg0, 0U, temp_r5, 0x20U, 0U, 0U, 0x30400U, NULL);
    String_Free(temp_r5);
    MessageLoader_Free(temp_r0);
}
