/* AddMapLegend: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/narc.h"
#include "message.h"
#include "string_gf.h"
#include "text.h"

#include "../notwin/ov43_02254CD0.h"

void PutWindowTilemap(Window *window);

void AddMapLegend(UnkStruct_ov43_02254CD0 *arg0, u16 arg1) {
    Window sp14;
    String *temp_r0;

    temp_r0 = MessageBank_GetNewStringFromNARC(NARC_INDEX_MSGDATA__PL_MSG, 0x198U, 0U, 8U);
    if (temp_r0 != NULL) {
        Window_Add(arg0->unk_04, &sp14, 6U, 0x12U, 0x14U, 8U, 2U, 0U, (u16) (s32) arg1);
        Window_FillTilemap(&sp14, 4U);
        Text_AddPrinterWithParamsAndColor(&sp14, 0U, temp_r0, 0U, 0U, 0xFFU, 0x10104U, NULL);
        PutWindowTilemap(&sp14);
        Window_LoadTiles(&sp14);
        Window_Remove(&sp14);
        String_Free(temp_r0);
    }
}
