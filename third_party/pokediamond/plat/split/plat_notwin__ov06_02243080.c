/* ov06_02243080: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "../notwin/ov06_02243024.h"

void ov06_02243080(EternaGymFlowerClock *arg0, u32 arg1, u32 arg2) {
    u32 spC;
    String *temp_r4;
    String *temp_r6;

    spC = arg1;
    temp_r4 = String_Init(0x40U, 4U);
    temp_r6 = String_Init(0x40U, 4U);
    Window_FillTilemap(&arg0->msgWindow, 0xFU);
    MessageLoader_GetString(arg0->msgLoader, arg1, temp_r4);
    StringTemplate_Format(arg0->template, temp_r6, temp_r4);
    Text_AddPrinterWithParams(&arg0->msgWindow, 1U, temp_r6, 0U, 0U, arg2, NULL);
    String_Free(temp_r4);
    String_Free(temp_r6);
}
