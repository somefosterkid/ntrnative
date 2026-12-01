#include "global.h"

#include "overlay_14_unk_struct_ov14_boxsys.h"
#include "overlay_14_unk_struct_ov14_boxapp.h"

#include "bg_window.h"
#include "font.h"
#include "message_format.h"
#include "msgdata.h"
#include "pm_string.h"
#include "text.h"
#include "overlay_14_box_funcs.h"

MsgData *ov14_021F6628(void);
void ov14_021F6928(UnkStruct_ov14_boxapp *param_1, s32 param_2, s32 param_3);

void ov14_021F6928(UnkStruct_ov14_boxapp *param_1, s32 param_2, s32 param_3) {
    MsgData *msgData;
    String *src;
    msgData = ov14_021F6628();
    switch (param_3) {
    case 0:
        param_3 = 0x24;
        break;

    case 1:
        param_3 = 0x25;
        break;

    case 2:
        param_3 = 0x26;
        break;

    case 3:
        param_3 = 0x27;
        break;

    case 4:
        param_3 = 0x1c;
        break;

    case 5:
        param_3 = 0x19;
        BufferItemName(param_1->sys->unk_24, 0, param_1->sys->unk_88C8);
        break;

    case 6:
        param_3 = 0x38;
        break;

    case 7:
        param_3 = 0x39;
        break;

    case 8:
        param_3 = 0x3a;
        break;

    case 9:
        param_3 = 0x3b;
        break;

    case 10:
        param_3 = 0x3c;
    }

    src = NewString_ReadMsgData(msgData, param_3);
    StringExpandPlaceholders(param_1->sys->unk_24, param_1->sys->unk_28, src);
    String_Delete(src);
    FillWindowPixelBuffer(&param_1->sys->windows[param_2], 0xf);
    AddTextPrinterParameterizedWithColor(&param_1->sys->windows[param_2], FONT_MESSAGE, param_1->sys->unk_28, 0, 0, 0xff, 0x1020f, (PrinterCallback_t)0x0);
    DestroyMsgData(msgData);
    return;
}
