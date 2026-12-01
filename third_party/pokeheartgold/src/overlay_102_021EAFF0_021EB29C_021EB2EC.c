#include "global.h"

#include "bg_window.h"
#include "font.h"
#include "pm_string.h"
#include "text.h"
#include "overlay_102_app_021eb1e0.h"

BgConfig *ov102_021EA268(struct Ov102App_021E937C *);

void ov102_021EB524(UnkStruct_ov20_021D3980 *param0, BOOL draw);

void ov102_021EB2EC(Ov102App_021EB1E0 *arg0, s32 arg1, s32 arg2) {
    BgConfig *sp1C;
    BgConfig *temp_r0;
    s32 var_r6;
    s32 temp_r3;

    temp_r0 = ov102_021EA268(arg0->unk_0.unk_00);
    sp1C = temp_r0;
    FillBgTilemapRect(temp_r0, 0U, 0U, 0x17U, 0xDU, 9U, 7U, 0x11U);
    ov102_021EB524(&arg0->unk_0, arg2);
    if (arg1 == 0) {
        BgCommitTilemapBufferToVram(sp1C, 0U);
        return;
    }
    CopyToBgTilemapRect(sp1C, 0U, 0x17U, 0xDU, 9U, 7U, arg0->unk_5C->rawData, 0U, 0U, (u8)((u32)arg0->unk_5C->screenWidth >> 3), (u8)((u32)arg0->unk_5C->screenHeight >> 3));
    for (var_r6 = 0; var_r6 < 2; var_r6++) {
        FillWindowPixelBuffer(&arg0->unk_24[var_r6], 0xEU);
        temp_r3 = 0x38 - FontID_String_GetWidth(FONT_UNK_4, arg0->unk_18[var_r6], 0U);
        AddTextPrinterParameterizedWithColor(&arg0->unk_24[var_r6], FONT_UNK_4, arg0->unk_18[var_r6], (u32)(temp_r3 / 2), 0U, 0U, 0x3010EU, NULL);
    }
    BgCommitTilemapBufferToVram(sp1C, 0U);
}

void ov102_021EB3B4(Ov102App_021EB1E0 *arg0, s32 arg1) {
    BgConfig *temp_r0;
    BgConfig *temp_r6;
    s32 temp_r3;
    NNSG2dScreenData *temp_r2;

    temp_r0 = ov102_021EA268(arg0->unk_0.unk_00);
    temp_r6 = temp_r0;
    if (arg1 == 0) {
        FillBgTilemapRect(temp_r0, 0U, 0U, 0x18U, 0x14U, 8U, 4U, 0x11U);
        ClearWindowTilemapAndCopyToVram(&arg0->unk_24[2]);
        ScheduleBgTilemapBufferTransfer(temp_r6, 0U);
        return;
    }
    temp_r2 = arg0->unk_5C;
    CopyToBgTilemapRect(temp_r0, 0U, 0x18U, 0x14U, 8U, 4U, temp_r2->rawData, 0U, 7U, (u8)((u32)temp_r2->screenWidth >> 3), (u8)((u32)temp_r2->screenHeight >> 3));
    FillWindowPixelBuffer(&arg0->unk_24[2], 0xEU);
    temp_r3 = 0x30 - FontID_String_GetWidth(FONT_UNK_4, arg0->unk_18[2], 0U);
    AddTextPrinterParameterizedWithColor(&arg0->unk_24[2], FONT_UNK_4, arg0->unk_18[2], (u32)((s32)temp_r3 / 2), 0U, 0U, 0x3010EU, NULL);
    ScheduleBgTilemapBufferTransfer(temp_r6, 0U);
}
