#include "applications/trainer_case/main.h"

#include <nitro.h>

#include "constants/trainer_card_levels.h"
#include "constants/versions.h"
#include "generated/genders.h"

#include "applications/trainer_case/badge_chimes.h"
#include "applications/trainer_case/card_text.h"
#include "applications/trainer_case/defs.h"
#include "applications/trainer_case/sprites.h"

#include "appearance.h"
#include "badges.h"
#include "bg_window.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "render_oam.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "system.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "vram_transfer.h"

#include "res/graphics/trainer_case/trainer_case.naix"
#include "res/text/bank/trainer_card.h"

enum TrainerCaseState {
    TRAINER_CASE_STATE_INITIAL = 0,
    TRAINER_CASE_STATE_MAIN,
    TRAINER_CASE_STATE_EXIT,
    TRAINER_CASE_STATE_FLIP_CARD,
    TRAINER_CASE_STATE_OPEN_CLOSE_BADGE_CASE,
};

enum TrainerCardFlipSubState {
    FLIP_SUBSTATE_INITIAL = 0,
    FLIP_SUBSTATE_SCALE_DOWN,
    FLIP_SUBSTATE_DRAW_OTHER_SIDE,
    FLIP_SUBSTATE_SCALE_UP,
};

enum BadgeCaseOpenCloseSubState {
    BADGE_CASE_SUBSTATE_INITIAL = 0,
    BADGE_CASE_SUBSTATE_OPEN,
    BADGE_CASE_SUBSTATE_CLOSE,
    BADGE_CASE_SUBSTATE_DONE,
};

enum BadgeCaseTouchRectangle {
    TOUCH_RECTANGLE_OPEN_CLOSE_BADGE_CASE = 0,
    TOUCH_RECTANGLE_COAL_BADGE,
    TOUCH_RECTANGLE_FOREST_BADGE,
    TOUCH_RECTANGLE_COBBLE_BADGE,
    TOUCH_RECTANGLE_FEN_BADGE,
    TOUCH_RECTANGLE_RELIC_BADGE,
    TOUCH_RECTANGLE_MINE_BADGE,
    TOUCH_RECTANGLE_ICICLE_BADGE,
    TOUCH_RECTANGLE_BEACON_BADGE,
};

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

enum TrainerCardPlayerInput {
    INPUT_NONE = 0,
    INPUT_TOUCH_SCREEN_TAP,
    INPUT_TOUCH_SCREEN_HOLD,
    INPUT_A_BUTTON,
    INPUT_B_BUTTON,
};

enum BadgeCaseButtonSpriteIndex {
    BUTTON_NOT_PRESSED = 0,
    BUTTON_HALF_PRESSED,
    BUTTON_FULLY_PRESSED,
};

typedef struct TouchRectangleSet {
    const TouchScreenRect *touchRectangles[BADGE_CASE_OPEN_CLOSE_STATE_COUNT];
} TouchRectangleSet;

void TrainerCaseApp_InitStrings(TrainerCaseApp *trainerCaseApp);
void TrainerCase_FreeStrings(TrainerCaseApp *trainerCaseApp);
void TrainerCase_SetVRAMBanks(void);
void TrainerCaseApp_InitBackgrounds(BgConfig *bgConfig);
void TrainerCase_DrawTrainerCard(TrainerCaseApp *trainerCaseApp, NARC *narc);
void TrainerCase_TeardownBgs(BgConfig *bgConfig);
BOOL TrainerCase_FlipTrainerCard(TrainerCaseApp *trainerCaseApp);
BOOL TrainerCase_OpenCloseBadgeCase(TrainerCaseApp *trainerCaseApp);
int TrainerCase_GetPlayerInput(TrainerCaseApp *trainerCaseApp);
void TrainerCase_HandleBadgePolishing(TrainerCaseApp *trainerCaseApp);
void TrainerCase_LoadCardPalette(u8 level, u8 pokedexObtained, NARC *narc);
void TrainerCase_LoadCasePalette(u8 gameVersion, NARC *narc);
void TrainerCase_LoadTrainerAppearancePalette(u8 trainerAppearance, NARC *narc);
void TrainerCase_RedrawBadgeCaseButton(TrainerCaseApp *trainerCaseApp, u8 buttonSpriteIndex);
void TrainerCase_HideGymLeaderFace_Unused(TrainerCaseApp *trainerCaseApp, u8 gymLeader);
void TrainerCase_TransferGraphicsOnVBlank(void *unused);
void TrainerCase_DrawTrainer(TrainerCaseApp *trainerCaseApp);
void TrainerCase_ClearTrainerSprite(TrainerCaseApp *trainerCaseApp);
void TrainerCase_PolishBadge(TrainerCaseApp *trainerCaseApp, u8 badgeID);
void TrainerCase_ResetAffineTransforms(void);
void TrainerCase_HandleBadgeCaseButtonAnimation(TrainerCaseApp *trainerCaseApp);
BOOL TrainerCase_AnimateBadgeCaseButton(TrainerCaseApp *trainerCaseApp, const u8 *buttonAnimData);
u8 TrainerCase_GetBadgePolishLevel(int polish);
void TrainerCase_ResetBadgePolishingDirection(BadgePolishingState *badgePolishingState);
void TrainerCase_ResetBadgePolishingState(BadgePolishingState *badgePolishingState);
void TrainerCase_PlayPolishingSoundEffects(BadgePolishingState *badgePolishingState);
void TrainerCase_ConvertSignature1BppTo8Bpp(const u8 *signature1Bpp, u8 *signature8BppOut);
void TrainerCase_DisplaySignature(BgConfig *bgConfig, enum BgLayer bgLayer, u8 *signature);
void TrainerCase_PlayOpenCloseBadgeCaseSoundEffect(int unused);
void TrainerCase_UpdatePlayTime(TrainerCaseApp *trainerCaseApp, u8 liveTimeDisplay);
int TrainerCase_CheckBadgeOrButtonTouched(BgConfig *bgConfig, const TouchScreenRect rects[]);
int TrainerCase_CheckBadgeOrButtonHeld(BgConfig *bgConfig, const TouchScreenRect rects[]);

extern const u8 sPolishThresholds[BADGE_POLISH_LEVEL_COUNT];

extern const TouchScreenRect sTouchRectangles_BadgesEnabled[];

extern const TouchScreenRect sTouchRectangles_BadgesDisabled[];

extern const TouchRectangleSet sTouchRectangleSets[2];

extern const u8 sButtonPushAnimData[4];

extern const u8 sButtonSpringBackAnimData[4];

extern const u8 *const sButtonAnimData[2];

extern const int sTrainerAppearanceNarcIndices[16];

BOOL TrainerCaseApp_Init(ApplicationManager *appMan, int *state);

BOOL TrainerCaseApp_Main(ApplicationManager *appMan, int *state);

BOOL TrainerCaseApp_Exit(ApplicationManager *appMan, int *state);

void TrainerCaseApp_InitStrings(TrainerCaseApp *trainerCaseApp);

void TrainerCase_FreeStrings(TrainerCaseApp *trainerCaseApp);

void TrainerCase_SetVRAMBanks(void);

void TrainerCase_LoadCardPalette(u8 cardLevel, u8 pokedexObtained, NARC *narc);

void TrainerCase_LoadCasePalette(u8 gameVersion, NARC *narc);

void TrainerCase_LoadTrainerAppearancePalette(u8 trainerAppearance, NARC *narc);

void TrainerCaseApp_InitBackgrounds(BgConfig *bgConfig);

void TrainerCase_DrawTrainerCard(TrainerCaseApp *trainerCaseApp, NARC *narc);

void TrainerCase_TeardownBgs(BgConfig *bgConfig);

BOOL TrainerCase_FlipTrainerCard(TrainerCaseApp *trainerCaseApp);

BOOL TrainerCase_OpenCloseBadgeCase(TrainerCaseApp *trainerCaseApp);

int TrainerCase_GetPlayerInput(TrainerCaseApp *trainerCaseApp)
{
    BOOL touchScreenInput = FALSE;
    int input = INPUT_NONE;

    trainerCaseApp->touchedRectangleIndex = TOUCHSCREEN_INPUT_NONE;

    if (gSystem.touchPressed) {
        trainerCaseApp->polishingEnabled = TRUE;
    }

    trainerCaseApp->touchedRectangleIndex = TrainerCase_CheckBadgeOrButtonTouched(trainerCaseApp->bgConfig, sTouchRectangleSets[trainerCaseApp->trainerCase->badgesInteractable].touchRectangles[trainerCaseApp->badgeCaseOpenState]);

    if (trainerCaseApp->touchedRectangleIndex != TOUCHSCREEN_INPUT_NONE) {
        touchScreenInput = TRUE;
        input = INPUT_TOUCH_SCREEN_TAP;
    } else if (gSystem.touchHeld) {
        trainerCaseApp->touchedRectangleIndex = TrainerCase_CheckBadgeOrButtonHeld(trainerCaseApp->bgConfig, sTouchRectangleSets[trainerCaseApp->trainerCase->badgesInteractable].touchRectangles[trainerCaseApp->badgeCaseOpenState]);

        if (trainerCaseApp->polishingEnabled) {
            touchScreenInput = TRUE;
            input = INPUT_TOUCH_SCREEN_HOLD;
        }
    } else {
        trainerCaseApp->polishingEnabled = FALSE;
    }

    if (!touchScreenInput) {
        if (JOY_NEW(PAD_BUTTON_A)) {
            input = INPUT_A_BUTTON;
        } else if (JOY_NEW(PAD_BUTTON_B)) {
            input = INPUT_B_BUTTON;
        }
    }

    return input;
}

void TrainerCase_HandleBadgePolishing(TrainerCaseApp *trainerCaseApp)
{
    int distance;
    BOOL validMovement = FALSE;

    if (gSystem.touchX != (u16)TOUCHSCREEN_INPUT_NONE && gSystem.touchY != (u16)TOUCHSCREEN_INPUT_NONE && trainerCaseApp->lastTouchedX != (u16)TOUCHSCREEN_INPUT_NONE && trainerCaseApp->lastTouchedY != (u16)TOUCHSCREEN_INPUT_NONE) {
        if (trainerCaseApp->touchedRectangleIndex != TOUCHSCREEN_INPUT_NONE && trainerCaseApp->touchedRectangleIndex != TOUCH_RECTANGLE_OPEN_CLOSE_BADGE_CASE) {
            if (trainerCaseApp->trainerCase->badges[trainerCaseApp->touchedRectangleIndex - TOUCH_RECTANGLE_COAL_BADGE].obtained) {
                if (trainerCaseApp->lastTouchedX > gSystem.touchX) {
                    distance = trainerCaseApp->lastTouchedX - gSystem.touchX;
                    trainerCaseApp->badgePolishingState.currentXDirection = -1;
                } else {
                    distance = gSystem.touchX - trainerCaseApp->lastTouchedX;
                    trainerCaseApp->badgePolishingState.currentXDirection = 1;
                }

                if (3 <= distance && distance <= 40) {
                    if (trainerCaseApp->lastTouchedY > gSystem.touchY) {
                        distance = trainerCaseApp->lastTouchedY - gSystem.touchY;
                        trainerCaseApp->badgePolishingState.currentYDirection = -1;
                    } else {
                        distance = gSystem.touchY - trainerCaseApp->lastTouchedY;
                        trainerCaseApp->badgePolishingState.currentYDirection = 1;
                    }

                    if (distance <= 40) {
                        validMovement = TRUE;
                        TrainerCase_PlayPolishingSoundEffects(&trainerCaseApp->badgePolishingState);
                    } else {
                        TrainerCase_ResetBadgePolishingDirection(&trainerCaseApp->badgePolishingState);
                    }
                } else if (distance <= 40) {
                    if (trainerCaseApp->lastTouchedY > gSystem.touchY) {
                        distance = trainerCaseApp->lastTouchedY - gSystem.touchY;
                        trainerCaseApp->badgePolishingState.currentYDirection = -1;
                    } else {
                        distance = gSystem.touchY - trainerCaseApp->lastTouchedY;
                        trainerCaseApp->badgePolishingState.currentYDirection = 1;
                    }

                    if (3 <= distance && distance <= 40) {
                        validMovement = TRUE;
                        TrainerCase_PlayPolishingSoundEffects(&trainerCaseApp->badgePolishingState);
                    } else {
                        TrainerCase_ResetBadgePolishingDirection(&trainerCaseApp->badgePolishingState);
                    }
                }

                if (validMovement) {
                    TrainerCase_PolishBadge(trainerCaseApp, trainerCaseApp->touchedRectangleIndex - TOUCH_RECTANGLE_COAL_BADGE);
                }
            }
        }
    }

    trainerCaseApp->lastTouchedX = gSystem.touchX;
    trainerCaseApp->lastTouchedY = gSystem.touchY;
}

void TrainerCase_RedrawBadgeCaseButton(TrainerCaseApp *trainerCaseApp, u8 buttonSpriteIndex)
{
    u16 *tilemapBuffer = (u16 *)Bg_GetTilemapBuffer(trainerCaseApp->bgConfig, BG_LAYER_MAIN_2);
    u16 baseTile = 4 * 32 + 4 * buttonSpriteIndex;

    u8 x, y;
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            tilemapBuffer[(y + 19) * SCREEN_WIDTH_TILES + x + 14] = baseTile + y * 32 + x;
        }
    }

    Bg_CopyTilemapBufferToVRAM(trainerCaseApp->bgConfig, BG_LAYER_MAIN_2);
}

void TrainerCase_HideGymLeaderFace_Unused(TrainerCaseApp *trainerCaseApp, u8 gymLeader)
{
    u8 portraitToReplaceX = 3;
    u8 portraitToReplaceY = 4;
    u8 gymLeaderColumn = gymLeader % 4;
    u8 gymLeaderRow = gymLeader / 4;

    portraitToReplaceX += gymLeaderColumn * 7;
    portraitToReplaceY += gymLeaderRow * 7;

    u8 *tilemapBuffer = (u8 *)Bg_GetTilemapBuffer(trainerCaseApp->bgConfig, BG_LAYER_MAIN_3);
    u16 anonymousPortraitBaseTile = 11 * 16 + 10;

    u8 x, y;
    for (y = 0; y < 5; y++) {
        for (x = 0; x < 5; x++) {
            tilemapBuffer[(y + portraitToReplaceY) * SCREEN_WIDTH_TILES + x + portraitToReplaceX] = anonymousPortraitBaseTile + y * 16 + x;
        }
    }
}

void TrainerCase_TransferGraphicsOnVBlank(void *unused);

void TrainerCase_PolishBadge(TrainerCaseApp *trainerCaseApp, u8 badgeID);

void TrainerCase_ResetAffineTransforms(void);

void TrainerCase_HandleBadgeCaseButtonAnimation(TrainerCaseApp *trainerCaseApp);

BOOL TrainerCase_AnimateBadgeCaseButton(TrainerCaseApp *trainerCaseApp, const u8 *buttonAnimData);

void TrainerCase_DrawTrainer(TrainerCaseApp *trainerCaseApp);

void TrainerCase_ClearTrainerSprite(TrainerCaseApp *trainerCaseApp);

u8 TrainerCase_GetBadgePolishLevel(int badgePolish);

void TrainerCase_ResetBadgePolishingDirection(BadgePolishingState *badgePolishingState);

void TrainerCase_ResetBadgePolishingState(BadgePolishingState *badgePolishingState);

void TrainerCase_PlayPolishingSoundEffects(BadgePolishingState *badgePolishingState);

void TrainerCase_ConvertSignature1BppTo8Bpp(const u8 *signature1Bpp, u8 *signature8BppOut);

void TrainerCase_DisplaySignature(BgConfig *bgConfig, enum BgLayer bgLayer, u8 *signature);

void TrainerCase_PlayOpenCloseBadgeCaseSoundEffect(int unused);

void TrainerCase_UpdatePlayTime(TrainerCaseApp *trainerCaseApp, u8 liveTimeDisplay);

int TrainerCase_CheckBadgeOrButtonTouched(BgConfig *bgConfig, const TouchScreenRect rects[]);

int TrainerCase_CheckBadgeOrButtonHeld(BgConfig *bgConfig, const TouchScreenRect rects[]);
