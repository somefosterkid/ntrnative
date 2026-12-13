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

s32 ov55_021D868C(UnkStruct_ov55_021D868C *param0, s32 param1);

void ov55_021D88D0(UnkStruct_ov55_021D868C *param0);

void ov55_021D8A28(UnkStruct_ov55_021D868C *param0);

void ov55_021D8CBC(UnkStruct_ov55_021D868C *param0, s32 param1)
{
    int page = param0->cursor / 8;

    if (param0->unk_3C9 == 4) {
        param0->unk_3CB = 1;
    } else if (param0->unk_3CB == 1) {
        param0->unk_3CB = 0;
    } else {
        param0->cursor += param1;
        param0->cursor %= 32;
    }

    ov55_021D86D4(param0);

    if (page != param0->cursor / 8) {
        ov55_021D8978(param0);
        ov55_021D88D0(param0);
    }
}
