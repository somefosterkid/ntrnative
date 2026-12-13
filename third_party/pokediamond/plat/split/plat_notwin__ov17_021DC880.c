/* ov17_021DC880: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "error_handling.h"
#include "message.h"
#include "string_gf.h"
#include "text.h"

#include "../notwin/ov17_021DC880.h"

Window *ov17_021DC880(UnkStruct_ov17_021DC880 *arg0, enum NarcID arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5) {
    MessageLoader *temp_r0_2;
    String *temp_r7;
    Window *temp_r0;

    temp_r0_2 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, arg1, arg2, 0xDU);
    if (temp_r0_2 == NULL) {
        ErrorHandling_AssertFail();
    }
    temp_r7 = MessageLoader_GetNewString(temp_r0_2, arg3);
    temp_r0 = Window_New(HEAP_ID_14, 1U);
    Window_Init(temp_r0);
    Window_AddToTopLeftCorner(arg0->unk_38, temp_r0, (u8) arg4, (u8) arg5, 0U, 0U);
    Text_AddPrinterWithParamsAndColor(temp_r0, 2U, temp_r7, 0U, 0U, 0xFFU, 0x10203U, NULL);
    String_Free(temp_r7);
    MessageLoader_Free(temp_r0_2);
    return temp_r0;
}
