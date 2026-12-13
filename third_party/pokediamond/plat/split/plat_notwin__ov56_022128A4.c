/* ov56_022128A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "font.h"
#include "message.h"
#include "render_window.h"
#include "string_gf.h"
#include "text.h"

#include "../notwin/ov56_0221257C.h"

void ov56_022128A4(UnkStruct_ov56_022128A4 *arg0) {
    if (Window_IsInUse(&arg0->unk_35C) != 0) {
        Window_EraseStandardFrame(&arg0->unk_35C, 0);
        Window_Remove(&arg0->unk_35C);
    }
    Window_Add(arg0->unk_C0, &arg0->unk_35C, 3, 5, 1, 0x16, 2, 0xD, 0x1CA);
    Window_FillTilemap(&arg0->unk_35C, 0);
    MessageLoader_GetString(arg0->unk_CC, 0x11, arg0->unk_160);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_35C, 1, arg0->unk_160, Font_CalcCenterAlignment(FONT_MESSAGE, arg0->unk_160, 0, 0xB0), 0, 0xFF, 0xF0E00, NULL);
    Window_CopyToVRAM(&arg0->unk_35C);
}
