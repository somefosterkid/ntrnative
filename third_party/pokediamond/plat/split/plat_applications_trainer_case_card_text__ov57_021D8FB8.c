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

void TrainerCard_DrawBackText(Window windows[], const TrainerCase *trainerCase);

void TrainerCard_ClearWindows(Window windows[], u8 start, u8 end)
{
    for (u8 i = start; i <= end; i++) {
        Window_ClearAndCopyToVRAM(&windows[i]);
    }
}

void TrainerCard_DrawNumber(Window *window, u32 windowWidth, u32 endXOffset, u32 yOffset, String *string, u32 num, u8 maxDigits, enum PaddingMode paddingMode)
{
    String_FormatInt(string, num, maxDigits, paddingMode, CHARSET_MODE_EN);
    u32 width = Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, windowWidth - (width + endXOffset), yOffset, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);
}

void TrainerCard_DrawString(Window *window, u32 windowWidth, u32 endXOffset, u32 yOffset, const String *string)
{
    u32 width = Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, windowWidth - (width + endXOffset), yOffset, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);
}

void TrainerCard_DrawUpdatedTime(Window windows[], const TrainerCase *trainerCase, String *unused);

void TrainerCard_BlinkPlaytimeColon(Window *window, BOOL showColon, String *string);
