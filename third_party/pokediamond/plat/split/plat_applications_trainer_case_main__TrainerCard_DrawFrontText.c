#include "pch/global_pch.h"
#include "applications/trainer_case/badge_chimes.h"
#include "applications/trainer_case/card_text.h"
#include "applications/trainer_case/defs.h"
#include "applications/trainer_case/main.h"

#include <nitro.h>

#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/versions.h"
#include "generated/genders.h"

#include "appearance.h"
#include "badges.h"
#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "play_time.h"
#include "trainer_case.h"

#include "res/text/bank/trainer_card.h"

#define TRAINER_CARD_WINDOW_PARTIAL_WIDTH 17
#define TRAINER_CARD_WINDOW_FULL_WIDTH    28
#define TRAINER_CARD_WINDOW_HEIGHT        2

enum BadgeCaseOpenCloseState {
    BADGE_CASE_CLOSED = 0,
    BADGE_CASE_OPEN,
    BADGE_CASE_OPEN_CLOSE_STATE_COUNT,
};

enum BadgeCaseButtonState {
    BUTTON_STATE_DEFAULT = 0,
    BUTTON_STATE_PUSHED,
    BUTTON_STATE_SPRING_BACK,
};

#define TRAINER_CASE_TWO_SPARKLES_SPRITES_INDEX  MAX_BADGES
#define TRAINER_CASE_FOUR_SPARKLES_SPRITES_INDEX (MAX_BADGES * 2)

void TrainerCaseApp_InitSpriteData(TrainerCaseSpriteData *spriteData);
void TrainerCase_DrawBadgeCaseSprites(TrainerCaseSpriteData *spriteData, u8 *badgesObtained);
void TrainerCase_DrawBadgeDirt(TrainerCaseSpriteData *spriteData, u8 badgeID, u8 dirtLevel);

extern const u8 sSpriteResourceCapacities[MAX_SPRITE_RESOURCE_GEN4];
extern const int sTrainerAppearanceNarcIndices[16];
extern const int sTrainerCardTextFields[TRAINER_CARD_WINDOW_HOF_DEBUT + 4];

void TrainerCaseApp_InitCharPlttTransferBuffers(void);
void TrainerCaseApp_InitStrings(TrainerCaseApp *trainerCaseApp);
void TrainerCase_SetVRAMBanks(void);
void TrainerCaseApp_InitBackgrounds(BgConfig *bgConfig);
void TrainerCase_LoadCardPalette(u8 cardLevel, u8 pokedexObtained);
void TrainerCase_LoadCasePalette(u8 gameVersion);
void TrainerCase_LoadTrainerAppearancePalette(u8 trainerAppearance);
void TrainerCase_DrawTrainerCard(TrainerCaseApp *trainerCaseApp);
void TrainerCase_DrawTrainer(TrainerCaseApp *trainerCaseApp);
void TrainerCase_HideGymLeaderFace_Unused(TrainerCaseApp *trainerCaseApp, u8 gymLeader);
void TrainerCase_TransferGraphicsOnVBlank(void *unused);
void TrainerCase_ResetAffineTransforms(void);
u8 TrainerCase_GetBadgePolishLevel(int polish);
void TrainerCase_ConvertSignature1BppTo8Bpp(const u8 *signature1Bpp, u8 *signature8BppOut);
void TrainerCard_DrawNumber(Window *window, u32 windowWidth, u32 endXOffset, u32 yOffset, String *string, u32 num, u8 maxDigits, enum PaddingMode paddingMode);
void TrainerCard_DrawString(Window *window, u32 windowWidth, u32 endXOffset, u32 yOffset, const String *string);

void TrainerCaseApp_InitSpriteData(TrainerCaseSpriteData *spriteData);

BOOL TrainerCaseApp_Init(ApplicationManager *appMan, int *state);

void TrainerCase_DrawTrainerCard(TrainerCaseApp *trainerCaseApp);

// D/P trainer card message bank 0x22d (pl_msg numbering differs): entries used by the front text
#define TRAINER_CARD_DP_TEXT_BANK                  0x22d
#define TRAINER_CARD_DP_TEXT_FORMAT_MONEY          14
#define TRAINER_CARD_DP_TEXT_FORMAT_HHMM_COLON     15
#define TRAINER_CARD_DP_TEXT_FORMAT_HHMM_NO_COLON  16
#define TRAINER_CARD_DP_TEXT_FORMAT_MMDD20YY       17

void TrainerCard_DrawFrontText(Window windows[], const TrainerCase *trainerCase)
{
    u8 i;

    Window_FillRectWithColor(&windows[TRAINER_CARD_WINDOW_ID], 0, 0, 0, TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TILE_WIDTH_PIXELS, TRAINER_CARD_WINDOW_HEIGHT * TILE_HEIGHT_PIXELS);
    Window_FillRectWithColor(&windows[TRAINER_CARD_WINDOW_NAME], 0, 0, 0, TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TILE_WIDTH_PIXELS, TRAINER_CARD_WINDOW_HEIGHT * TILE_HEIGHT_PIXELS);
    Window_FillRectWithColor(&windows[TRAINER_CARD_WINDOW_MONEY], 0, 0, 0, TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TILE_WIDTH_PIXELS, TRAINER_CARD_WINDOW_HEIGHT * TILE_HEIGHT_PIXELS);
    Window_FillRectWithColor(&windows[TRAINER_CARD_WINDOW_POKEDEX], 0, 0, 0, TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TILE_WIDTH_PIXELS, TRAINER_CARD_WINDOW_HEIGHT * TILE_HEIGHT_PIXELS);
    Window_FillRectWithColor(&windows[TRAINER_CARD_WINDOW_SCORE], 0, 0, 0, TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TILE_WIDTH_PIXELS, TRAINER_CARD_WINDOW_HEIGHT * TILE_HEIGHT_PIXELS);
    Window_FillRectWithColor(&windows[TRAINER_CARD_WINDOW_TIME], 0, 0, 0, TRAINER_CARD_WINDOW_FULL_WIDTH * TILE_WIDTH_PIXELS, TRAINER_CARD_WINDOW_HEIGHT * TILE_HEIGHT_PIXELS);
    Window_FillRectWithColor(&windows[TRAINER_CARD_WINDOW_ADVENTURE_STARTED], 0, 0, 0, TRAINER_CARD_WINDOW_FULL_WIDTH * TILE_WIDTH_PIXELS, TRAINER_CARD_WINDOW_HEIGHT * TILE_HEIGHT_PIXELS);

    MessageLoader *messageLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, TRAINER_CARD_DP_TEXT_BANK, HEAP_ID_TRAINER_CASE);
    String *string = String_Init(32, HEAP_ID_TRAINER_CASE);

    for (i = TRAINER_CARD_WINDOW_ID; i < TRAINER_CARD_WINDOW_HOF_DEBUT; i++) {
        if (i != TRAINER_CARD_WINDOW_POKEDEX || i == TRAINER_CARD_WINDOW_POKEDEX && trainerCase->pokedexObtained) {
            MessageLoader_GetString(messageLoader, sTrainerCardTextFields[i], string);
            Text_AddPrinterWithParamsAndColor(&windows[i], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);
        }
    }

    String *fmtString = String_Init(32, HEAP_ID_TRAINER_CASE);
    StringTemplate *template = StringTemplate_New(6, 32, HEAP_ID_TRAINER_CASE);

    TrainerCard_DrawNumber(&windows[TRAINER_CARD_WINDOW_ID], TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TILE_WIDTH_PIXELS, 0, 0, string, trainerCase->trainerId, 5, PADDING_MODE_ZEROES);
    String_CopyChars(string, trainerCase->name);
    TrainerCard_DrawString(&windows[TRAINER_CARD_WINDOW_NAME], TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TILE_WIDTH_PIXELS, 0, 0, string);

    StringTemplate_SetNumber(template, 5, trainerCase->money, 6, PADDING_MODE_NONE, CHARSET_MODE_EN);
    MessageLoader_GetString(messageLoader, TRAINER_CARD_DP_TEXT_FORMAT_MONEY, fmtString);
    StringTemplate_Format(template, string, fmtString);

    u32 xOffset = TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TILE_WIDTH_PIXELS - Font_CalcStringWidth(FONT_SYSTEM, string, 0);

    Text_AddPrinterWithParamsAndColor(&windows[TRAINER_CARD_WINDOW_MONEY], FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);

    if (trainerCase->pokedexObtained) {
        TrainerCard_DrawNumber(&windows[TRAINER_CARD_WINDOW_POKEDEX], TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TILE_WIDTH_PIXELS, 0, 0, string, trainerCase->seenPokemon, 3, PADDING_MODE_SPACES);
    }

    TrainerCard_DrawNumber(&windows[TRAINER_CARD_WINDOW_SCORE], TRAINER_CARD_WINDOW_PARTIAL_WIDTH * TILE_WIDTH_PIXELS, 0, 0, string, trainerCase->score, 9, PADDING_MODE_SPACES);

    if (trainerCase->liveTimeDisplay) {
        StringTemplate_SetNumber(template, 0, PlayTime_GetHours(trainerCase->playTime), 3, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        StringTemplate_SetNumber(template, 1, PlayTime_GetMinutes(trainerCase->playTime), 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
        MessageLoader_GetString(messageLoader, TRAINER_CARD_DP_TEXT_FORMAT_HHMM_NO_COLON, fmtString);
    } else {
        StringTemplate_SetNumber(template, 0, trainerCase->playTimeHours, 3, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        StringTemplate_SetNumber(template, 1, trainerCase->playTimeMinutes, 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
        MessageLoader_GetString(messageLoader, TRAINER_CARD_DP_TEXT_FORMAT_HHMM_COLON, fmtString);
    }

    StringTemplate_Format(template, string, fmtString);
    xOffset = TRAINER_CARD_WINDOW_FULL_WIDTH * TILE_WIDTH_PIXELS - Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    Text_AddPrinterWithParamsAndColor(&windows[TRAINER_CARD_WINDOW_TIME], FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);

    StringTemplate_SetNumber(template, 2, trainerCase->adventureStartedYear, 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    StringTemplate_SetMonthName(template, 3, trainerCase->adventureStartedMonth);
    StringTemplate_SetNumber(template, 4, trainerCase->adventureStartedDay, 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    MessageLoader_GetString(messageLoader, TRAINER_CARD_DP_TEXT_FORMAT_MMDD20YY, fmtString);
    StringTemplate_Format(template, string, fmtString);

    xOffset = TRAINER_CARD_WINDOW_FULL_WIDTH * TILE_WIDTH_PIXELS - Font_CalcStringWidth(FONT_SYSTEM, string, 0);

    Text_AddPrinterWithParamsAndColor(&windows[TRAINER_CARD_WINDOW_ADVENTURE_STARTED], FONT_SYSTEM, string, xOffset, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);

    String_Free(fmtString);
    StringTemplate_Free(template);

    String_Free(string);
    MessageLoader_Free(messageLoader);
}
