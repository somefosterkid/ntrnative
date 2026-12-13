/* ov55_021D868C: no Platinum/HGSS twin; hand-decompiled (k2) */
#include <nitro.h>

#include "bg_window.h"
#include "sprite.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D868C.h"

int Appearance_GetData(int gender, int appearance, int param);
void Window_EraseMessageBox(Window *window, u8 skipTransfer);
void ov55_021D86D4(UnkStruct_ov55_021D868C *param0);
void ov55_021D8978(UnkStruct_ov55_021D868C *param0);

s32 ov55_021D868C(UnkStruct_ov55_021D868C *param0, s32 param1)
{
    if (Text_IsPrinterActive(param0->printerId) == 0 && (gSystem.pressedKeys & PAD_BUTTON_A)) {
        Window_EraseMessageBox(&param0->msgWindow, 0);
        Window_ClearAndCopyToVRAM(&param0->msgWindow);
        param0->state = 6;
    }

    return param1;
}

void ov55_021D88D0(UnkStruct_ov55_021D868C *param0);

void ov55_021D8A28(UnkStruct_ov55_021D868C *param0);

void ov55_021D8CBC(UnkStruct_ov55_021D868C *param0, s32 param1);
