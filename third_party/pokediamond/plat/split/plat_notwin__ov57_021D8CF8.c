/* ov57_021D8CF8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/narc.h"
#include "constants/string.h"
#include "font.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"
#include "trainer_case.h"

extern int ov57_021D98C8[11];
void BufferString(StringTemplate *, u32, const String *, u32, u32, u32);
void TrainerCard_DrawNumber(Window *window, u32 windowWidth, u32 endXOffset, u32 yOffset, String *string, u32 num, u8 maxDigits, enum PaddingMode paddingMode);

void ov57_021D8CF8(Window *windows, const TrainerCase *trainerCase)
{
    u8 i;

    Window_FillRectWithColor(&windows[7], 0, 0, 0, 0xE0, 0x20);
    Window_FillRectWithColor(&windows[8], 0, 0, 0, 0xE0, 0x10);
    Window_FillRectWithColor(&windows[9], 0, 0, 0, 0xE0, 0x10);
    Window_FillRectWithColor(&windows[10], 0, 0, 0, 0xE0, 0x10);

    MessageLoader *messageLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x22D, 0x19);
    String *string = String_Init(32, 0x19);

    for (i = 7; i < 11; i++) {
        MessageLoader_GetString(messageLoader, ov57_021D98C8[i], string);
        Text_AddPrinterWithParamsAndColor(&windows[i], 0, string, 0, 0, 0, 0x10200, NULL);
    }

    String *fmtString = String_Init(32, 0x19);
    StringTemplate *template = StringTemplate_New(5, 32, 0x19);

    if (trainerCase->hofDebutMonth != 0) {
        StringTemplate_SetNumber(template, 2, trainerCase->hofDebutYear, 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
        StringTemplate_SetMonthName(template, 3, trainerCase->hofDebutMonth);
        StringTemplate_SetNumber(template, 4, trainerCase->hofDebutDay, 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
        StringTemplate_SetNumber(template, 0, trainerCase->hofDebutHour, 3, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        StringTemplate_SetNumber(template, 1, trainerCase->hofDebutMinute, 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
        MessageLoader_GetString(messageLoader, 0x11, fmtString);
        StringTemplate_Format(template, string, fmtString);
    } else {
        MessageLoader_GetString(messageLoader, 0xC, fmtString);
        BufferString(template, 0, fmtString, 0, 0, 2);
        BufferString(template, 1, fmtString, 0, 0, 2);
        MessageLoader_GetString(messageLoader, 0x14, string);
    }

    u32 xOffset = 0xE0 - Font_CalcMaxLineWidth(0, string, 0);
    Text_AddPrinterWithParamsAndColor(&windows[7], 0, string, xOffset, 0, 0, 0x10200, NULL);
    MessageLoader_GetString(messageLoader, 0xF, fmtString);
    StringTemplate_Format(template, string, fmtString);
    xOffset = 0xE0 - Font_CalcMaxLineWidth(0, string, 0);
    Text_AddPrinterWithParamsAndColor(&windows[7], 0, string, xOffset, 0x10, 0, 0x10200, NULL);

    TrainerCard_DrawNumber(&windows[8], 0xE0, 0, 0, string, trainerCase->timesLinked, 6, PADDING_MODE_SPACES);

    MessageLoader_GetString(messageLoader, 0x12, string);
    Text_AddPrinterWithParamsAndColor(&windows[9], 0, string, 0x70, 0, 0, 0x10200, NULL);
    TrainerCard_DrawNumber(&windows[9], 0xE0, 0, 0, string, trainerCase->linkBattleLosses, 4, PADDING_MODE_SPACES);
    MessageLoader_GetString(messageLoader, 0x13, string);
    Text_AddPrinterWithParamsAndColor(&windows[9], 0, string, 0xB0, 0, 0, 0x10200, NULL);
    TrainerCard_DrawNumber(&windows[9], 0xE0, 0x40, 0, string, trainerCase->linkBattleWins, 4, PADDING_MODE_SPACES);

    TrainerCard_DrawNumber(&windows[10], 0xE0, 0, 0, string, trainerCase->linkTrades, 6, PADDING_MODE_SPACES);

    String_Free(fmtString);
    StringTemplate_Free(template);
    String_Free(string);
    MessageLoader_Free(messageLoader);
}
