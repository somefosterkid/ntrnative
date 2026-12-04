#include "global.h"

#include "constants/heap.h"

#include "pokeathlon/pokeathlon.h"

#include "bg_window.h"
#include "font.h"
#include "message_format.h"
#include "msgdata.h"
#include "pm_string.h"
#include "string_util.h"
#include "text.h"

#include "overlay_96_ov96_rd_work.h"

void ov96_022193F8(PokeathlonCourseData *param_1, s32 param_2);

void ov96_022193F8(PokeathlonCourseData *param_1, s32 param_2) {
    Ov96RdWork *pHVar1;
    String *string;
    MessageFormat *messageFormat;
    MsgData *msgData;

    pHVar1 = PokeathlonCourse_GetHeapAllocPtr4(param_1);
    messageFormat = pHVar1->msgFormat;
    msgData = pHVar1->msgData;
    FillWindowPixelBuffer(&pHVar1->window, 0);
    BufferIntegerAsString(messageFormat, 0, param_2, 3, PRINTING_MODE_LEFT_ALIGN, 1);
    string = ReadMsgData_ExpandPlaceholders(messageFormat, msgData, 0xa3, pHVar1->heapId);
    AddTextPrinterParameterizedWithColor(&pHVar1->window, FONT_UNK_4, string, 0, 0, 0xff, 0xf0e00, NULL);
    String_Delete(string);
    CopyWindowToVram(&pHVar1->window);
    return;
}
