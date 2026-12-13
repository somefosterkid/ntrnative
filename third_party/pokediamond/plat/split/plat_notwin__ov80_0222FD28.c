/* GTS_DrawTrainerInfo: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/screens/wfc_init.h"
#include "message.h"
#include "string_gf.h"

void GTS_DrawTrainerInfo(MessageLoader *arg0, s32 arg1, u16 *arg2) {
    String *temp_r4;
    String *temp_r6;

    temp_r4 = String_Init(0x10U, 0x3EU);
    temp_r6 = MessageLoader_GetNewString(arg0, 0x30U);
    String_CopyChars(temp_r4, arg2);
    Window_DrawAlignedSystemText(arg1, temp_r6, 0, 0, 0, 0xF0200);
    Window_DrawAlignedSystemText(arg1 + 0x10, temp_r4, 0, 0, 0, 0xF0200);
    String_Free(temp_r6);
    String_Free(temp_r4);
}
