/* ov56_02215EA4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "game_options.h"
#include "message.h"
#include "render_text.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "../notwin/ov56_02215EA4.h"

struct Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);
void sub_0201BD7C(s32);

void ov56_02215EA4(UnkStruct_ov56_02215EA4 *arg0, u32 arg1, BOOL arg2) {
    int textSpeed = Options_TextFrameDelay(Save_PlayerData_GetOptionsAddr(arg0->unk_C4));

    if (Window_IsInUse(&arg0->unk_36C) != 0) {
        Window_EraseMessageBox(&arg0->unk_36C, 0);
        Window_Remove(&arg0->unk_36C);
    }
    if (Window_IsInUse(&arg0->unk_33C) != 0) {
        Window_EraseMessageBox(&arg0->unk_33C, 0);
        Window_Remove(&arg0->unk_33C);
    }
    if (arg0->unk_178 != 8 && sub_0201BD70((u8)arg0->unk_178) != 0) {
        sub_0201BD7C((u8)arg0->unk_178);
        arg0->unk_178 = 8;
    }
    Window_Add(arg0->unk_C0, &arg0->unk_33C, 2, 2, 0x13, 0x1B, 4, 0xC, 0x12D);
    if (arg2) {
        MessageLoader_GetString(arg0->unk_D0, arg1, arg0->unk_158);
    } else {
        MessageLoader_GetString(arg0->unk_CC, arg1, arg0->unk_158);
    }
    StringTemplate_Format(arg0->unk_C8, arg0->unk_15C, arg0->unk_158);
    Window_FillTilemap(&arg0->unk_33C, 0xF);
    Window_DrawMessageBoxWithScrollCursor(&arg0->unk_33C, 1, 0x1E2, 0xA);
    RenderControlFlags_SetCanABSpeedUpPrint(1);
    RenderControlFlags_SetAutoScrollFlags(0);
    arg0->unk_178 = Text_AddPrinterWithParams(&arg0->unk_33C, 1, arg0->unk_15C, 0, 0, textSpeed, NULL);
    Window_CopyToVRAM(&arg0->unk_33C);
}
