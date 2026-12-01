#include "unk_0200CE7C.h"

void FontSpecialChars_DrawPartyScreenText(MessagePrinter *msgPrinter, u32 glyphId, u32 num, u32 ndigits, PrintingMode mode, Window *window, u32 x, u32 y) {
    sub_0200CDAC(msgPrinter, glyphId, window, x, y);
    PrintUIntOnWindow(msgPrinter, num, ndigits, mode, window, x + 16, y);
}

void sub_0200CEB0(MessagePrinter *unk, u32 num, u32 ndigits, PrintingMode strConvMode, u16 *dest) {
    u8 fillVal = (unk->backgroundColor << 4) | unk->backgroundColor;
    ConvertUIntToDecimalString(unk->string, num, strConvMode, ndigits);
    for (int i = 0; unk->string[i] != EOS; ++i) {
        if (unk->string[i] >= CHAR_JP_0 && unk->string[i] <= CHAR_JP_9) {
            const u8 *src = (const u8 *)unk->ppCharData->pRawData + 32 * (unk->string[i] - CHAR_JP_0);
            u8 *dst = (u8 *)dest + i * 32;
            MI_CpuCopy32(
                src,
                dst,
                32);
        } else {
            u8 *dst = (u8 *)dest + i * 32;
            MI_CpuFill8(dst, fillVal, 32);
        }
    }
}
