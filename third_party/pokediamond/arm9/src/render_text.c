#include "render_text.h"

#include "global.h"

#include "constants/sndseq.h"

#include "font.h"
#include "game_init.h"
#include "string_control_code.h"
#include "string_util.h"
#include "text.h"
#include "unk_020051F4.h"

u16 unk00;

TextFlags gTextFlags;

const u8 UNK_020ECB50[] = { 0, 1, 2, 1 };

u32 RenderText(struct TextPrinter *printer) {

    struct TextPrinterSubStruct *subStruct = (struct TextPrinterSubStruct *)(&printer->subStructFields);
    u16 currentChar;

    switch (printer->state) {
    case 0:
        if (((gSystem.heldKeys & 3) != 0 && subStruct->hasPrintBeenSpedUp != 0) || (gSystem.touchHeld != 0 && gTextFlags.unk0_4 != 0)) {
            printer->delayCounter = 0;
            if (printer->textSpeedBottom != 0) {
                gTextFlags.unk0_6 = 1;
            }
        }

        if (printer->delayCounter && printer->textSpeedBottom) {
            printer->delayCounter--;

            if (gTextFlags.canABSpeedUpPrint != 0) {
                if ((gSystem.newKeys & 3) || (gSystem.touchNew != 0 && gTextFlags.unk0_4)) {
                    subStruct->hasPrintBeenSpedUp = 1;
                    printer->delayCounter = 0;
                }
            }

            return 3;
        }

        printer->delayCounter = printer->textSpeedBottom;
        currentChar = *printer->template.toPrint.raw;
        printer->template.toPrint.raw++;

        GF_ASSERT(currentChar != 0xF100);

        switch (currentChar) {
        case EOS:
            return 1;
        case CHAR_LF:
            printer->template.currentX = printer->template.x;
            s32 fontAttribute = GetFontAttribute(printer->template.fontID, 1);

            printer->template.currentY += printer->template.lineSpacing + fontAttribute;

            return 2;

        case 0xF0FD:
            printer->template.toPrint.raw++;
            return 2;
        case EXT_CTRL_CODE_BEGIN:
            printer->template.toPrint.raw--;
            switch ((u16)MsgArray_GetControlCode(printer->template.toPrint.raw)) {
            case 0xFF00:
                u16 field = (u16)MsgArray_ControlCodeGetField(
                    printer->template.toPrint.raw, 0);
                if (field == 0xff) {
                    u8 r2 = printer->template.unk4;
                    printer->template.unk4 = (u8)((printer->template.fgColor - 1) / 2 + 100);

                    if (!(r2 >= 100 && r2 < 107)) {
                        break;
                    }

                    field = (u16)(r2 - 100);
                } else {
                    if (field >= 0x64) {
                        printer->template.unk4 = (u8)field;
                        break;
                    }
                }

                printer->template.fgColor = (u8)(field * 2 + 1);
                printer->template.shadowColor = (u8)(field * 2 + 2);

                GenerateFontHalfRowLookupTable(printer->template.fgColor,
                    printer->template.bgColor,
                    printer->template.shadowColor);

                break;

            case 0x200:
                field = (u16)MsgArray_ControlCodeGetField(
                    printer->template.toPrint.raw, 0);

                sub_0201C1EC(printer,
                    printer->template.currentX,
                    printer->template.currentY,
                    field);
                if (printer->textSpeedTop != 0) {
                    CopyWindowToVram(printer->template.window);
                }

                break;
            case 0x201:
                printer->delayCounter = (u8)MsgArray_ControlCodeGetField(
                    printer->template.toPrint.raw, 0);
                printer->template.toPrint.raw = MsgArray_SkipControlCode(printer->template.toPrint.raw);
                printer->state = 6;

                return 3;
            case 0x202:
                printer->Unk2A = (u16)MsgArray_ControlCodeGetField(
                    printer->template.toPrint.raw, 0);
                printer->template.toPrint.raw = MsgArray_SkipControlCode(printer->template.toPrint.raw);

                return 3;
            case 0x203:
                printer->template.currentX = (u8)MsgArray_ControlCodeGetField(
                    printer->template.toPrint.raw, 0);
                break;
            case 0x204:
                printer->template.currentY = (u8)MsgArray_ControlCodeGetField(
                    printer->template.toPrint.raw, 0);
                break;

            case 0xFF01:
                field = (u16)MsgArray_ControlCodeGetField(
                    printer->template.toPrint.raw, 0);

                switch (field) {
                case 100:
                    printer->template.unk2 = 0;
                    printer->template.unk3 = 0;
                    break;
                case 200:
                    printer->template.unk2 = 0xFFFC;
                    printer->template.unk3 = 0;
                    break;
                }

                break;

            case 0xFE06:
                field = (u16)MsgArray_ControlCodeGetField(
                    printer->template.toPrint.raw, 0);
                if (field != 0xFE00) {
                    if (field != 0xFE01) {
                        break;
                    }

                    printer->state = 2;
                    TextPrinterInitDownArrowCounters(printer);
                    printer->template.toPrint.raw = MsgArray_SkipControlCode(
                        printer->template.toPrint.raw);

                    return 3;
                }

                printer->state = 3;
                TextPrinterInitDownArrowCounters(printer);
                printer->template.toPrint.raw = MsgArray_SkipControlCode(printer->template.toPrint.raw);

                return 3;
            }

            printer->template.toPrint.raw = MsgArray_SkipControlCode(printer->template.toPrint.raw);
            return 2;

        case 0x25BC:
            printer->state = 2;
            TextPrinterInitDownArrowCounters(printer);
            return 3;

        case 0x25BD:
            printer->state = 3;
            TextPrinterInitDownArrowCounters(printer);
            return 3;
        }

        struct UnkStruct_02002C14_sub *r5 = sub_02002D94(subStruct->glyphId, currentChar);
        CopyGlyphToWindow(printer->template.window,
            r5->buf,
            r5->width,
            r5->height,
            printer->template.currentX,
            printer->template.currentY,
            printer->template.unk2);

        printer->template.currentX += r5->width + printer->template.letterSpacing;

        return 0;
    case 1:
        if (TextPrinterWait(printer) != 0) {
            TextPrinterClearDownArrow(printer);

            printer->state = 0;
        }

        return 3;
    case 2:
        if (TextPrinterWaitWithDownArrow(printer) != 0) {
            TextPrinterClearDownArrow(printer);
            FillWindowPixelBuffer(
                printer->template.window, printer->template.bgColor);
            printer->template.currentX = printer->template.x;
            printer->template.currentY = printer->template.y;
            printer->state = 0;
        }

        return 3;
    case 3:
        if (TextPrinterWaitWithDownArrow(printer) != 0) {
            TextPrinterClearDownArrow(printer);
            printer->scrollDistance = (u8)(GetFontAttribute(printer->template.fontID, 1) + printer->template.lineSpacing);
            printer->template.currentX = printer->template.x;
            printer->state = 4;
        }

        return 3;
    case 4:
        if (printer->scrollDistance != 0) {
            if ((int)printer->scrollDistance < 4) {
                ScrollWindow(printer->template.window,
                    0,
                    printer->scrollDistance,
                    (u8)(printer->template.bgColor | (printer->template.bgColor << 4)));
                printer->scrollDistance = 0;
            } else {
                ScrollWindow(printer->template.window,
                    0,
                    4,
                    (u8)(printer->template.bgColor | (printer->template.bgColor << 4)));

                printer->scrollDistance -= 4;
            }

            CopyWindowToVram(printer->template.window);
        } else {
            printer->state = 0;
        }

        return 3;
    case 5:
        printer->state = 0;
        return 3;
    case 6:
        if (printer->delayCounter != 0) {
            printer->delayCounter--;
        } else {
            printer->state = 0;
        }

        return 3;
    }

    return 1;
}

void sub_02002840(u16 flag) {
    unk00 = flag;
}

void TextPrinterInitDownArrowCounters(struct TextPrinter *printer) {
    struct TextPrinterSubStruct *subStruct = (struct TextPrinterSubStruct *)(&printer->subStructFields);

    if (gTextFlags.autoScroll) {
        subStruct->autoScrollDelay = 0;
        return;
    }

    subStruct->downArrowYPosIdx = 0;
    subStruct->downArrowDelay = 0;
}

void TextPrinterDrawDownArrow(struct TextPrinter *printer) {
    struct TextPrinterSubStruct *subStruct = (struct TextPrinterSubStruct *)(&printer->subStructFields);

    if (gTextFlags.autoScroll) {
        return;
    }

    if (subStruct->downArrowDelay != 0) {
        subStruct->downArrowDelay--;
        return;
    }

    u8 bg_id = GetWindowBgId(printer->template.window);
    u8 x = GetWindowX(printer->template.window);
    u8 y = GetWindowY(printer->template.window);
    u8 width = GetWindowWidth(printer->template.window);
    u16 r6 = unk00;

    FillBgTilemapRect(printer->template.window->bgConfig,
        bg_id,
        (u16)(r6 + 18 + UNK_020ECB50[subStruct->downArrowYPosIdx] * 4),
        (u8)(x + width + 1),
        (u8)(y + 2),
        1,
        1,
        0x10);

    FillBgTilemapRect(printer->template.window->bgConfig,
        bg_id,
        (u16)(r6 + 19 + UNK_020ECB50[subStruct->downArrowYPosIdx] * 4),
        (u8)(x + width + 2),
        (u8)(y + 2),
        1,
        1,
        0x10);
    FillBgTilemapRect(printer->template.window->bgConfig,
        bg_id,
        (u16)(r6 + 20 + UNK_020ECB50[subStruct->downArrowYPosIdx] * 4),
        (u8)(x + width + 1),
        (u8)(y + 3),
        1,
        1,
        0x10);
    FillBgTilemapRect(printer->template.window->bgConfig,
        bg_id,
        (u16)(r6 + 21 + UNK_020ECB50[subStruct->downArrowYPosIdx] * 4),
        (u8)(x + width + 2),
        (u8)(y + 3),
        1,
        1,
        0x10);

    BgCommitTilemapBufferToVram(printer->template.window->bgConfig, bg_id);
    subStruct->downArrowDelay = 8;
    subStruct->downArrowYPosIdx++;
}

void TextPrinterClearDownArrow(struct TextPrinter *printer) {
    u8 bg_id = GetWindowBgId(printer->template.window);
    u8 x = GetWindowX(printer->template.window);
    u8 y = GetWindowY(printer->template.window);
    u8 width = GetWindowWidth(printer->template.window);
    u16 r6 = unk00;

    FillBgTilemapRect(printer->template.window->bgConfig,
        bg_id,
        (u16)(r6 + 10),
        (u8)(x + width + 1),
        (u8)(y + 2),
        1,
        2,
        0x10);
    FillBgTilemapRect(printer->template.window->bgConfig,
        bg_id,
        (u16)(r6 + 11),
        (u8)(x + width + 2),
        (u8)(y + 2),
        1,
        2,
        0x10);
    BgCommitTilemapBufferToVram(printer->template.window->bgConfig, bg_id);
}

BOOL TextPrinterContinue(struct TextPrinter *printer) {
#pragma unused(printer)
    if ((gSystem.newKeys & 3) != 0 || (gSystem.touchNew != 0 && gTextFlags.unk0_4 != 0)) {
        PlaySE(SEQ_SE_DP_SELECT);

        gTextFlags.unk0_7 = 1;

        return TRUE;
    }

    return FALSE;
}

BOOL TextPrinterWaitAutoMode(struct TextPrinter *printer) {
    struct TextPrinterSubStruct *subStruct = (struct TextPrinterSubStruct *)(&printer->subStructFields);

    if (subStruct->autoScrollDelay == 100) {
        return TRUE;
    }

    subStruct->autoScrollDelay++;
    if (gTextFlags.unk0_5) {
        return TextPrinterContinue(printer);
    }

    return FALSE;
}

BOOL TextPrinterWaitWithDownArrow(struct TextPrinter *printer) {
    if (gTextFlags.autoScroll) {
        return TextPrinterWaitAutoMode(printer);
    }
    TextPrinterDrawDownArrow(printer);

    return TextPrinterContinue(printer);
}

u8 TextPrinterWait(struct TextPrinter *printer) {
    if (gTextFlags.autoScroll) {
        return (u8)TextPrinterWaitAutoMode(printer);
    }

    return (u8)TextPrinterContinue(printer);
}

void TextFlags_SetCanABSpeedUpPrint(BOOL param0) {
    gTextFlags.canABSpeedUpPrint = param0;
}

void RenderControlFlags_SetAutoScrollFlags(s32 param0) {
    gTextFlags.autoScroll = param0 & 1;
    gTextFlags.unk0_5 = (param0 >> 1) & 1;
}

void RenderControlFlags_SetSpeedUpOnTouch(u32 param0) {
    gTextFlags.unk0_4 = param0;
}

u8 RenderControlFlags_GetSpeedUpBattle() {
    return gTextFlags.unk0_6;
}

void RenderControlFlags_ZeroSpeedUpBattle() {
    gTextFlags.unk0_6 = 0;
}

u8 RenderControlFlags_GetWaitBattle() {
    return gTextFlags.unk0_7;
}

void RenderControlFlags_ZeroWaitBattle() {
    gTextFlags.unk0_7 = 0;
}
