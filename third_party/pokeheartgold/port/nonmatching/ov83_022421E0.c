#include "pokemon_types_def.h"
#include "bg_window.h"
#include "font.h"
#include "message_format.h"
#include "msgdata.h"
#include "pm_string.h"
#include "pokemon.h"
#include "overlay_83_battle_castle_self_app.h"
s32 ov83_02240C48(void *, s32, s32, s32, s32);


s32 ov83_02241DD8(void *, void *, MsgData *, s32, s32, s32, s32, s32, s32);
s32 ov83_02247998();

s32 ov83_022479E4();



void ov83_022421E0(BattleCastleSelfApp *arg0, s32 arg1) {
    String *sp2C;
    String *sp28;
    s32 sp24;
    s32 sp20;
    s32 sp14;
    String *temp_r0_3;
    Window *var_r4;
    u32 temp_r1;
    u32 var_r5;
    u32 var_r5_2;

    sp14 = arg1;
    FillWindowPixelBuffer(&arg0->windows[18], 0U);
    FillWindowPixelBuffer(&arg0->windows[19], 0U);
    FillWindowPixelBuffer(&arg0->windows[21], 0U);
    FillWindowPixelBuffer(&arg0->windows[23], 0U);
    FillWindowPixelBuffer(&arg0->windows[25], 0U);
    FillWindowPixelBuffer(&arg0->windows[27], 0U);
    FillWindowPixelBuffer(&arg0->windows[29], 0U);
    FillWindowPixelBuffer(&arg0->windows[31], 0U);
    FillWindowPixelBuffer(&arg0->windows[33], 0U);
    FillWindowPixelBuffer(&arg0->windows[35], 0U);
    FillWindowPixelBuffer(&arg0->windows[37], 0U);
    FillWindowPixelBuffer(&arg0->windows[39], 0U);
    FillWindowPixelBuffer(&arg0->windows[40], 0U);
    FillWindowPixelBuffer(&arg0->windows[41], 0U);
    FillWindowPixelBuffer(&arg0->windows[42], 0U);
    FillWindowPixelBuffer(&arg0->windows[43], 0U);
    FillWindowPixelBuffer(&arg0->windows[44], 0U);
    FillWindowPixelBuffer(&arg0->windows[45], 0U);
    FillWindowPixelBuffer(&arg0->windows[46], 0U);
    FillWindowPixelBuffer(&arg0->windows[47], 0U);
    BufferBoxMonNickname(arg0->strTemplate, 0U, Mon_GetBoxMon(arg0->mon));
    ov83_02241DD8(arg0, &arg0->windows[18], arg0->msgLoader, 0x5B, 0, 0, 0, 0x10200, 0);
    if (!(arg0->noPrintGender)) {
        if ((arg0->gender) == 0) {
            ov83_022479E4(&arg0->windows[19], arg0->msgLoader, 0x56, 0, 0, 0, 0x50600, 0);
        } else if ((arg0->gender) == 1) {
            ov83_022479E4(&arg0->windows[19], arg0->msgLoader, 0x57, 0, 0, 0, 0x30400, 0);
        }
    }
    ov83_02240C48(arg0, 0, arg0->level, 3, 0);
    ov83_02241DD8(arg0, &arg0->windows[21], arg0->msgLoader, 0x5E, 0, 0, 0, 0x10200, 0);
    BufferAbilityName(arg0->strTemplate, 0U, (u32) arg0->unk_810);
    ov83_02241DD8(arg0, &arg0->windows[23], arg0->msgLoader, 0x4B, 0, 0, 0, 0x10200, 0);
    BufferNatureName(arg0->strTemplate, 0U, (u32) arg0->nature);
    ov83_02241DD8(arg0, &arg0->windows[25], arg0->msgLoader, 0x49, 0, 0, 0, 0x10200, 0);
    BufferItemName(arg0->strTemplate, 0U, (u32) arg0->heldItem);
    ov83_02241DD8(arg0, &arg0->windows[27], arg0->msgLoader, 0x47, 0, 0, 0, 0x10200, 0);
    ov83_02240C48(arg0, 0, arg0->stats[0], 3, 0);
    ov83_02240C48(arg0, 1, arg0->stats[1], 3, 0);
    ov83_02241DD8(arg0, &arg0->windows[29], arg0->msgLoader, 0x5F, GetWindowWidth(&arg0->windows[29]) * 8, 0, 0, 0x10200, 1);
    ov83_02240C48(arg0, 0, arg0->stats[2], 3, 0);
    ov83_02241DD8(arg0, &arg0->windows[31], arg0->msgLoader, 0x4D, GetWindowWidth(&arg0->windows[31]) * 8, 0, 0, 0x10200, 1);
    ov83_02240C48(arg0, 0, arg0->stats[3], 3, 0);
    ov83_02241DD8(arg0, &arg0->windows[33], arg0->msgLoader, 0x51, GetWindowWidth(&arg0->windows[33]) * 8, 0, 0, 0x10200, 1);
    ov83_02240C48(arg0, 0, arg0->stats[4], 3, 0);
    ov83_02241DD8(arg0, &arg0->windows[35], arg0->msgLoader, 0x4F, GetWindowWidth(&arg0->windows[35]) * 8, 0, 0, 0x10200, 1);
    ov83_02240C48(arg0, 0, arg0->stats[5], 3, 0);
    ov83_02241DD8(arg0, &arg0->windows[37], arg0->msgLoader, 0x53, GetWindowWidth(&arg0->windows[37]) * 8, 0, 0, 0x10200, 1);
    ov83_02240C48(arg0, 0, arg0->stats[6], 3, 0);
    ov83_02241DD8(arg0, &arg0->windows[39], arg0->msgLoader, 0x55, GetWindowWidth(&arg0->windows[39]) * 8, 0, 0, 0x10200, 1);
    var_r5 = 0;
loop_6:
    BufferMoveName(arg0->strTemplate, var_r5, (u32)arg0->moves[var_r5]);
    ov83_02241DD8(arg0, &arg0->windows[var_r5 + 0x28], arg0->msgLoader, var_r5 + 0x60, 0, 0, 0, 0x10200, 0);
    if (arg0->moves[var_r5] == 0) {
        ov83_022479E4(&arg0->windows[var_r5 + 0x2C], arg0->msgLoader, 0x66, ((GetWindowWidth(&arg0->windows[var_r5 + 0x2C]) * 8) / 2), 0, 0, 0x10200, 2);
    } else {
        sp28 = NewString_ReadMsgData(arg0->msgLoader, 0x5A);
        sp24 = (u32) (FontID_String_GetWidth(FONT_SYSTEM, sp28, 0U) << 0xF) >> 0x10;
        temp_r1 = GetWindowWidth(&arg0->windows[var_r5 + 0x2C]) * 8;
        sp20 = (u32) ((temp_r1 + (temp_r1 >> 0x1F)) << 0xF) >> 0x10;
        ov83_02247998(&arg0->windows[var_r5 + 0x2C], sp28, sp20, 0, 0, 0x10200, 2);
        String_Delete(sp28);
        ov83_02240C48(arg0, 0, arg0->movePP[var_r5], 2, 0);
        temp_r0_3 = NewString_ReadMsgData(arg0->msgLoader, 0x65);
        sp2C = temp_r0_3;
        StringExpandPlaceholders(arg0->strTemplate, arg0->displayStr, sp2C);
        temp_r1 = FontID_String_GetWidth(FONT_SYSTEM, arg0->displayStr, 0U);
        ov83_02247998(&arg0->windows[var_r5 + 0x2C], arg0->displayStr, (sp20 - sp24) - temp_r1, 0, 0, 0x10200, 0);
        String_Delete(temp_r0_3);
        ov83_02240C48(arg0, 0, arg0->moveMaxPP[var_r5], 2, 0);
        ov83_02241DD8(arg0, &arg0->windows[var_r5 + 0x2C], arg0->msgLoader, 0x65, sp20 + sp24, 0, 0, 0x10200, 0);
    }
    var_r5 += 1;
    if (var_r5 < 4U) {
        goto loop_6;
    }
    if (sp14 == 1) {
        var_r5_2 = 0x12;
        var_r4 = &arg0->windows[18];
        do {
            ScheduleWindowCopyToVram(var_r4);
            var_r5_2 += 1;
            var_r4 += 1;
        } while (var_r5_2 <= 0x2FU);
        return;
    }
    CopyWindowPixelsToVram_TextMode(&arg0->windows[18]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[19]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[21]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[23]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[25]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[27]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[29]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[31]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[33]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[35]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[37]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[39]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[40]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[41]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[42]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[43]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[44]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[45]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[46]);
    CopyWindowPixelsToVram_TextMode(&arg0->windows[47]);
}