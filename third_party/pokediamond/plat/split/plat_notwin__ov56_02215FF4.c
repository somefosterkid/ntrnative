/* ov56_02215FF4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "message.h"
#include "render_window.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "../notwin/ov56_02215EA4.h"

void ov56_02216274(void *);

void ov56_02215FF4(UnkStruct_ov56_02215FF4 *arg0, u32 arg1) {
    ov56_02216274(arg0);
    if (Window_IsInUse(&arg0->unk_36C) != 0) {
        Window_EraseMessageBox(&arg0->unk_36C, 0);
        Window_Remove(&arg0->unk_36C);
    }
    if (Window_IsInUse(&arg0->unk_33C) != 0) {
        Window_EraseMessageBox(&arg0->unk_33C, 0);
        Window_Remove(&arg0->unk_33C);
    }
    Window_Add(arg0->unk_C0, &arg0->unk_36C, 2, 4, 4, 0x17, 0x10, 0xC, 0x69);
    MessageLoader_GetString(arg0->unk_D0, arg1, arg0->unk_158);
    StringTemplate_Format(arg0->unk_C8, arg0->unk_15C, arg0->unk_158);
    Window_FillTilemap(&arg0->unk_36C, 0xF);
    Window_DrawStandardFrame(&arg0->unk_36C, 1, 0x1D9, 0xB);
    arg0->unk_178 = Text_AddPrinterWithParams(&arg0->unk_36C, 1, arg0->unk_15C, 0, 0, 0xFF, NULL);
    Window_CopyToVRAM(&arg0->unk_36C);
}
