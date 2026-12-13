/* ov56_02213624: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "list_menu.h"
#include "string_gf.h"
#include "struct_defs/wi_fi_list.h"

#include "../notwin/ov56_02213624.h"

void *ListMenuGetTemplateField(struct ListMenu *list, u32 attr);
void ReadMsgDataIntoString(struct MsgData *msgData, u32 msgId, String *dest);
u32 sub_02002E14(u32 fontId, String *str, u32 arg2);
void AddTextPrinterParameterized2(Window *window, u32 fontId, String *str, u32 x, u32 y, u32 speed, u32 colors, void *callback);
void ScheduleWindowCopyToVram(Window *window);
u32 sub_0202822C(struct WiFiList *wifiList, s32 index, u32 arg2);

void ov56_02213624(struct ListMenu *list, s32 index, u32 y)
{
    UnkStruct_ov56_022138A4 *app;
    u32 colors;
    u32 msgId;
    u32 width;
    u32 state;

    app = ListMenuGetTemplateField(list, 0x13);
    colors = 0x10200;

    if (index == 0x20 || index == -2) {
        return;
    }

    switch (app->unk_04->entries[index].unk_1B) {
    case 1:
        msgId = 0x1A;
        colors = 0x20E00;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        msgId = 0x17;
        colors = 0x20E00;
        break;
    case 9:
        msgId = 0x3B;
        break;
    case 10:
        msgId = 0x3C;
        break;
    case 11:
        msgId = 0x3A;
        break;
    case 12:
        msgId = 0x3E;
        break;
    case 13:
        msgId = 0x3F;
        break;
    case 14:
        msgId = 0x3D;
        break;
    case 8:
        msgId = 0x19;
        colors = 0x20E00;
        break;
    case 15:
        msgId = 0x18;
        break;
    case 16:
        msgId = 0x2D;
        break;
    case 0:
    case 17:
    default:
        msgId = 0x37;
        break;
    }

    if (msgId != 0) {
        ReadMsgDataIntoString(app->unk_CC, msgId, app->unk_158);
        width = sub_02002E14(0, app->unk_158, 0);
        AddTextPrinterParameterized2(&app->unk_37C, 0, app->unk_158, 0xA4 - width, y, 0xFF, colors, NULL);
        ScheduleWindowCopyToVram(&app->unk_37C);
    }

    state = sub_0202822C(app->unk_00, index, 8);
    colors = 0x10200;

    if (state == 0) {
        colors = 0x50600;
    } else if (state == 1) {
        colors = 0x30400;
    }

    AddTextPrinterParameterized2(&app->unk_37C, 0, app->unk_D4[index], 8, y, 0xFF, colors, NULL);
    ScheduleWindowCopyToVram(&app->unk_37C);
}
