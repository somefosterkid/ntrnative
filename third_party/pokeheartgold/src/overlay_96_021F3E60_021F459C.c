#include "global.h"

#include "constants/heap.h"

#include "bg_window.h"
#include "message_format.h"
#include "msgdata.h"
#include "pm_string.h"
#include "text.h"
#include "overlay_96_ov96_hud.h"

void ov96_021F459C(Ov96Hud *param_1, s32 param_2);

void ov96_021F459C(Ov96Hud *param_1, s32 param_2) {
    String *string;

    FillWindowPixelBuffer(&param_1->windows[4], 0);
    BufferIntegerAsString(param_1->msgFmt, 0, param_2, 2, PRINTING_MODE_LEFT_ALIGN, 1);
    string = ReadMsgData_ExpandPlaceholders(param_1->msgFmt, param_1->msgData, 0x98, param_1->heapId);
    AddTextPrinterParameterizedWithColor(&param_1->windows[4], FONT_SYSTEM, string, 0, 0, 0xff, 0xf0e00, (PrinterCallback_t)0x0);
    String_Delete(string);
    return;
}
