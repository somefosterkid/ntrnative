/* ov56_022154BC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov56_02213624.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "heap.h"
#include "sprite.h"
#include "struct_defs/wi_fi_list.h"
#include "trainer_info.h"

void ov56_022160E4(UnkStruct_ov56_022138A4 *app, u32 param1);
void ov56_02215EA4(UnkStruct_ov56_022138A4 *app, u32 param1, u32 param2);
u32 sub_020283E8(struct WiFiList *wifiList, s32 index);
u32 sub_0202822C(struct WiFiList *wifiList, s32 index, s32 param2);

s32 ov56_022154BC(UnkStruct_ov56_022138A4 *app, s32 ret)
{
    TrainerInfo *profile;
    u16 listPos;
    u16 idx;
    u32 value;
    u32 width;
    u32 x;

    BgClearTilemapBufferAndCommit(app->unk_C0, 3);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DATA__WIFIP2PMATCH, 6, app->unk_C0, 1, 0, 0, FALSE, HEAP_ID_54);
    Sprite_SetDrawFlag(app->unk_328[1], FALSE);
    Sprite_SetDrawFlag(app->unk_328[2], FALSE);
    Sprite_SetDrawFlag(app->unk_328[0], FALSE);

    if (WindowIsInUse(&app->unk_39C)) {
        ClearFrameAndWindow1(&app->unk_39C, FALSE);
        RemoveWindow(&app->unk_39C);
    }
    AddWindowParameterized(app->unk_C0, &app->unk_39C, 3, 3, 2, 0x1A, 0xE, 0xD, 1);
    FillWindowPixelBuffer(&app->unk_39C, 0);

    ListMenuGetCurrentItemArrayId(app->unk_B4, &listPos);
    idx = app->unk_0C[listPos] - 1;
    ov56_022160E4(app, idx);

    ReadMsgDataIntoString(app->unk_CC, 0x20, app->unk_158);
    StringExpandPlaceholders(app->unk_C8, app->unk_160, app->unk_158);
    AddTextPrinterParameterized2(&app->unk_39C, 1, app->unk_160, 0, 0, 0xFF, 0x10200, NULL);
    ScheduleWindowCopyToVram(&app->unk_39C);
    ov56_02215EA4(app, 0x29, 0);

    ReadMsgDataIntoString(app->unk_CC, 0x21, app->unk_160);
    AddTextPrinterParameterized2(&app->unk_39C, 0, app->unk_160, 0, 0x10, 0xFF, 0x10200, NULL);

    profile = TrainerInfo_New(HEAP_ID_54);
    TrainerInfo_SetName(profile, (u16 *)sub_020283E8(app->unk_00, idx));
    BufferPlayersName(app->unk_C8, 0, profile);
    Heap_Free(profile);
    ReadMsgDataIntoString(app->unk_CC, 0x4E, app->unk_158);
    StringExpandPlaceholders(app->unk_C8, app->unk_160, app->unk_158);
    x = 0xCE - sub_02002E14(0, app->unk_160, 0);
    AddTextPrinterParameterized2(&app->unk_39C, 0, app->unk_160, x, 0x10, 0xFF, 0x10200, NULL);

    ReadMsgDataIntoString(app->unk_CC, 0x22, app->unk_160);
    AddTextPrinterParameterized2(&app->unk_39C, 0, app->unk_160, 0, 0x20, 0xFF, 0x10200, NULL);
    value = sub_0202822C(app->unk_00, idx, 1);
    BufferIntegerAsString(app->unk_C8, 0, value, 4, 1, 1);
    ReadMsgDataIntoString(app->unk_CC, 0x23, app->unk_158);
    StringExpandPlaceholders(app->unk_C8, app->unk_160, app->unk_158);
    AddTextPrinterParameterized2(&app->unk_39C, 0, app->unk_160, 0x1E, 0x30, 0xFF, 0x10200, NULL);

    value = sub_0202822C(app->unk_00, idx, 2);
    BufferIntegerAsString(app->unk_C8, 0, value, 4, 1, 1);
    ReadMsgDataIntoString(app->unk_CC, 0x24, app->unk_158);
    StringExpandPlaceholders(app->unk_C8, app->unk_160, app->unk_158);
    width = sub_02002E14(0, app->unk_160, 0);
    AddTextPrinterParameterized2(&app->unk_39C, 0, app->unk_160, 0xCE - width, 0x30, 0xFF, 0x10200, NULL);

    ReadMsgDataIntoString(app->unk_CC, 0x25, app->unk_160);
    AddTextPrinterParameterized2(&app->unk_39C, 0, app->unk_160, 0, 0x40, 0xFF, 0x10200, NULL);
    value = sub_0202822C(app->unk_00, idx, 3);
    BufferIntegerAsString(app->unk_C8, 0, value, 4, 1, 1);
    if (value == 1) {
        ReadMsgDataIntoString(app->unk_CC, 0x26, app->unk_158);
    } else {
        ReadMsgDataIntoString(app->unk_CC, 0x4F, app->unk_158);
    }
    StringExpandPlaceholders(app->unk_C8, app->unk_160, app->unk_158);
    width = sub_02002E14(0, app->unk_160, 0);
    AddTextPrinterParameterized2(&app->unk_39C, 0, app->unk_160, 0xCE - width, 0x40, 0xFF, 0x10200, NULL);

    ReadMsgDataIntoString(app->unk_CC, 0x27, app->unk_160);
    AddTextPrinterParameterized2(&app->unk_39C, 0, app->unk_160, 0, 0x50, 0xFF, 0x10200, NULL);
    value = sub_0202822C(app->unk_00, idx, 6);
    if (value != 0) {
        BufferIntegerAsString(app->unk_C8, 2, value, 2, 1, 1);
        value = sub_0202822C(app->unk_00, idx, 4);
        BufferIntegerAsString(app->unk_C8, 0, value, 4, 1, 1);
        value = sub_0202822C(app->unk_00, idx, 5);
        BufferMonthNameAbbr(app->unk_C8, 1, value);
        ReadMsgDataIntoString(app->unk_CC, 0x28, app->unk_158);
        StringExpandPlaceholders(app->unk_C8, app->unk_160, app->unk_158);
        width = sub_02002E14(0, app->unk_160, 0);
        AddTextPrinterParameterized2(&app->unk_39C, 0, app->unk_160, 0xCE - width, 0x60, 0xFF, 0x10200, NULL);
    }

    ScheduleWindowCopyToVram(&app->unk_39C);
    app->unk_3B0 = 0x36;
    return ret;
}
