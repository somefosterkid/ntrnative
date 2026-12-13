#include "pch/global_pch.h"
#define ErrorHandling_AssertFail GF_AssertFail
#define Font_CalcStringWidth sub_02002E14
#define MessageLoader_Free DestroyMsgData
#define MessageLoader_GetString ReadMsgDataIntoString
#define MessageLoader_Init NewMsgDataFromNarc
#define PlayTime_GetHours GetIGTHours
#define PlayTime_GetMinutes GetIGTMinutes
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_Free MessageFormat_Delete
#define StringTemplate_New MessageFormat_New_Custom
#define StringTemplate_SetNumber BufferIntegerAsString
#define String_Free String_Delete
#define String_Init String_New
#define Text_AddPrinterWithParamsAndColor AddTextPrinterParameterized2
#define Window_FillRectWithColor FillWindowPixelRect
#include "pch/global_pch.h"
#include "applications/trainer_case/card_text.h"

#include <nitro.h>

#include "constants/heap.h"

#include "applications/trainer_case/defs.h"

#include "bg_window.h"
#include "font.h"
#include "message.h"
#include "play_time.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"
#include "trainer_case.h"

#include "res/text/bank/trainer_card.h"
#define FWD_NEED_GF_AssertFail
#include "notwin/fwd_decls_dp.h"

#define TRAINER_CARD_WINDOW_PARTIAL_WIDTH 17
#define TRAINER_CARD_WINDOW_FULL_WIDTH    28
#define TRAINER_CARD_WINDOW_HEIGHT        2

#define BASE_TILE_ID                111
#define BASE_TILE_NAME              (BASE_TILE_ID + TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TRAINER_CARD_WINDOW_HEIGHT)
#define BASE_TILE_MONEY             (BASE_TILE_NAME + TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TRAINER_CARD_WINDOW_HEIGHT)
#define BASE_TILE_POKEDEX           (BASE_TILE_MONEY + TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TRAINER_CARD_WINDOW_HEIGHT)
#define BASE_TILE_SCORE             (BASE_TILE_POKEDEX + TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TRAINER_CARD_WINDOW_HEIGHT)
#define BASE_TILE_TIME              (BASE_TILE_SCORE + TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TRAINER_CARD_WINDOW_HEIGHT)
#define BASE_TILE_ADVENTURE_STARTED (BASE_TILE_TIME + TRAINER_CARD_WINDOW_FULL_WIDTH * TRAINER_CARD_WINDOW_HEIGHT)

#define BASE_TILE_HOF_DEBUT    (1 + SIGNATURE_WIDTH * SIGNATURE_HEIGHT)
#define BASE_TILE_TIMES_LINKED (BASE_TILE_HOF_DEBUT + TRAINER_CARD_WINDOW_FULL_WIDTH * TRAINER_CARD_WINDOW_HEIGHT * 2)
#define BASE_TILE_LINK_BATTLES (BASE_TILE_TIMES_LINKED + TRAINER_CARD_WINDOW_FULL_WIDTH * TRAINER_CARD_WINDOW_HEIGHT)
#define BASE_TILE_LINK_TRADES  (BASE_TILE_LINK_BATTLES + TRAINER_CARD_WINDOW_FULL_WIDTH * TRAINER_CARD_WINDOW_HEIGHT)

void TrainerCard_DrawNumber(Window *window, u32 windowWidth, u32 endXOffset, u32 yOffset, String *string, u32 num, u8 maxDigits, enum PaddingMode paddingMode);
void TrainerCard_DrawString(Window *window, u32 windowWidth, u32 endXOffset, u32 yOffset, const String *string);

extern const WindowTemplate sTrainerCardWindowTemplates[];

void TrainerCard_AddWindows(BgConfig *bgConfig, Window windows[]);

void TrainerCard_RemoveWindows(Window windows[]);

extern const int sTrainerCardTextFields[11];

void TrainerCard_DrawFrontText(Window windows[], const TrainerCase *trainerCase);

void ov57_021D8CF8(Window windows[], const TrainerCase *trainerCase);

void TrainerCard_ClearWindows(Window windows[], u8 start, u8 end);

void TrainerCard_DrawNumber(Window *window, u32 windowWidth, u32 endXOffset, u32 yOffset, String *string, u32 num, u8 maxDigits, enum PaddingMode paddingMode);

void TrainerCard_DrawString(Window *window, u32 windowWidth, u32 endXOffset, u32 yOffset, const String *string);

void TrainerCard_DrawUpdatedTime(Window windows[], const TrainerCase *trainerCase, String *unused)
{
    GF_ASSERT(trainerCase->playTime != NULL);

    int hoursUnused = PlayTime_GetHours(trainerCase->playTime);

    if (hoursUnused > PLAYTIME_MAX_HOURS) {
        hoursUnused = PLAYTIME_MAX_HOURS;
    }

    Window_FillRectWithColor(&windows[TRAINER_CARD_WINDOW_TIME], 0, 184, 0, 5 * TILE_WIDTH_PIXELS, TRAINER_CARD_WINDOW_HEIGHT * TILE_HEIGHT_PIXELS);

    MessageLoader *messageLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 0x22d, HEAP_ID_TRAINER_CASE);
    String *string = String_Init(32, HEAP_ID_TRAINER_CASE);
    String *fmtString = String_Init(32, HEAP_ID_TRAINER_CASE);
    StringTemplate *template = StringTemplate_New(2, 32, HEAP_ID_TRAINER_CASE);

    StringTemplate_SetNumber(template, 0, PlayTime_GetHours(trainerCase->playTime), 3, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    StringTemplate_SetNumber(template, 1, PlayTime_GetMinutes(trainerCase->playTime), 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    MessageLoader_GetString(messageLoader, TrainerCard_Text_Format_HHMMWithoutColon, fmtString);
    StringTemplate_Format(template, string, fmtString);
    u32 xOffset = TRAINER_CARD_WINDOW_FULL_WIDTH * TILE_WIDTH_PIXELS - Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    Text_AddPrinterWithParamsAndColor(&windows[TRAINER_CARD_WINDOW_TIME], FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);

    MessageLoader_Free(messageLoader);
    String_Free(string);
    String_Free(fmtString);
    StringTemplate_Free(template);
}

void TrainerCard_BlinkPlaytimeColon(Window *window, BOOL showColon, String *string);
