/* ov84_021D87B0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "font.h"
#include "message.h"
#include "string_gf.h"
#include "text.h"

#include "../notwin/ov84_021D87B0.h"

void ov84_021D87B0(UnkStruct_ov84_021D87B0 *arg0, s32 arg1) {
    u32 temp_r3;
    u32 var_r4;

    arg0->unk_1C = 2;
    arg0->unk_18 = 0;
    if (arg1 != 0) {
        Window_FillTilemap(arg0->unk_24, 0xFU);
        var_r4 = 0x1020F;
    } else {
        var_r4 = 0x10200;
    }
    MessageLoader_GetString(arg0->unk_2C, 0xD7U, arg0->unk_30);
    temp_r3 = (u32) (0x100 - Font_CalcMaxLineWidth(FONT_SYSTEM, arg0->unk_30, 0U)) >> 1;
    arg0->unk_00 = 0;
    Text_AddPrinterWithParamsColorAndSpacing(arg0->unk_24, 0U, arg0->unk_30, temp_r3, 0x50U, 0xFFU, var_r4, 3U, 0U, NULL);
    Window_LoadTiles(arg0->unk_24);
}
