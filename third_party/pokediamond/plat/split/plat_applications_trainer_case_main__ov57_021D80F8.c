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

static void TrainerCaseApp_InitStrings(TrainerCaseApp *trainerCaseApp);
static void TrainerCase_FreeStrings(TrainerCaseApp *trainerCaseApp);
static void TrainerCase_SetVRAMBanks(void);
static void TrainerCaseApp_InitBackgrounds(BgConfig *bgConfig);
static void TrainerCase_DrawTrainerCard(TrainerCaseApp *trainerCaseApp, NARC *narc);
static void TrainerCase_TeardownBgs(BgConfig *bgConfig);
BOOL TrainerCase_FlipTrainerCard(TrainerCaseApp *trainerCaseApp);
BOOL TrainerCase_OpenCloseBadgeCase(TrainerCaseApp *trainerCaseApp);
static int TrainerCase_GetPlayerInput(TrainerCaseApp *trainerCaseApp);
static void TrainerCase_HandleBadgePolishing(TrainerCaseApp *trainerCaseApp);
static void TrainerCase_LoadCardPalette(u8 level, u8 pokedexObtained, NARC *narc);
static void TrainerCase_LoadCasePalette(u8 gameVersion, NARC *narc);
static void TrainerCase_LoadTrainerAppearancePalette(u8 trainerAppearance, NARC *narc);
static void TrainerCase_RedrawBadgeCaseButton(TrainerCaseApp *trainerCaseApp, u8 buttonSpriteIndex);
static void TrainerCase_HideGymLeaderFace_Unused(TrainerCaseApp *trainerCaseApp, u8 gymLeader);
static void TrainerCase_TransferGraphicsOnVBlank(void *unused);
static void TrainerCase_DrawTrainer(TrainerCaseApp *trainerCaseApp);
static void TrainerCase_ClearTrainerSprite(TrainerCaseApp *trainerCaseApp);
static void TrainerCase_PolishBadge(TrainerCaseApp *trainerCaseApp, u8 badgeID);
static void TrainerCase_ResetAffineTransforms(void);
static void TrainerCase_HandleBadgeCaseButtonAnimation(TrainerCaseApp *trainerCaseApp);
static BOOL TrainerCase_AnimateBadgeCaseButton(TrainerCaseApp *trainerCaseApp, const u8 *buttonAnimData);
static u8 TrainerCase_GetBadgePolishLevel(int polish);
static void TrainerCase_ResetBadgePolishingDirection(BadgePolishingState *badgePolishingState);
static void TrainerCase_ResetBadgePolishingState(BadgePolishingState *badgePolishingState);
static void TrainerCase_PlayPolishingSoundEffects(BadgePolishingState *badgePolishingState);
static void TrainerCase_ConvertSignature1BppTo8Bpp(const u8 *signature1Bpp, u8 *signature8BppOut);
static void TrainerCase_DisplaySignature(BgConfig *bgConfig, enum BgLayer bgLayer, u8 *signature);
void TrainerCase_PlayOpenCloseBadgeCaseSoundEffect(int unused);
static void TrainerCase_UpdatePlayTime(TrainerCaseApp *trainerCaseApp, u8 liveTimeDisplay);
static int TrainerCase_CheckBadgeOrButtonTouched(BgConfig *bgConfig, const TouchScreenRect rects[]);
static int TrainerCase_CheckBadgeOrButtonHeld(BgConfig *bgConfig, const TouchScreenRect rects[]);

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

BOOL TrainerCase_OpenCloseBadgeCase(TrainerCaseApp *trainerCaseApp)
{
    static const fx32 sBadgeCaseCoverScalingSpeeds[] = {
        2 << (FX32_SHIFT - 6),
        2 << (FX32_SHIFT - 6),
        2 << (FX32_SHIFT - 6),
        2 << (FX32_SHIFT - 6),
        2 << (FX32_SHIFT - 6),
        2 << (FX32_SHIFT - 5),
        2 << (FX32_SHIFT - 5),
        2 << (FX32_SHIFT - 5),
        2 << (FX32_SHIFT - 5),
        2 << (FX32_SHIFT - 5),
        2 << (FX32_SHIFT - 4),
        2 << (FX32_SHIFT - 4),
        2 << (FX32_SHIFT - 4),
        2 << (FX32_SHIFT - 4)
    };

    switch (trainerCaseApp->subState) {
    case BADGE_CASE_SUBSTATE_INITIAL:
        trainerCaseApp->badgeCaseTransitionIndex = 0;

        if (trainerCaseApp->badgeCaseOpenState == BADGE_CASE_CLOSED) {
            trainerCaseApp->badgeCaseCoverYScale = 1 << FX32_SHIFT;
            trainerCaseApp->subState = BADGE_CASE_SUBSTATE_OPEN;
        } else {
            trainerCaseApp->subState = BADGE_CASE_SUBSTATE_CLOSE;
        }

        TrainerCase_PlayOpenCloseBadgeCaseSoundEffect(trainerCaseApp->badgeCaseOpenState);
        break;
    case BADGE_CASE_SUBSTATE_OPEN:
        trainerCaseApp->badgeCaseCoverYScale -= sBadgeCaseCoverScalingSpeeds[trainerCaseApp->badgeCaseTransitionIndex++];

        if (trainerCaseApp->badgeCaseTransitionIndex == NELEMS(sBadgeCaseCoverScalingSpeeds)) {
            trainerCaseApp->badgeCaseOpenState = BADGE_CASE_OPEN;
            trainerCaseApp->subState = BADGE_CASE_SUBSTATE_DONE;
        }
        break;
    case BADGE_CASE_SUBSTATE_CLOSE:
        trainerCaseApp->badgeCaseCoverYScale += sBadgeCaseCoverScalingSpeeds[NELEMS(sBadgeCaseCoverScalingSpeeds) - 1 - trainerCaseApp->badgeCaseTransitionIndex++];

        if (trainerCaseApp->badgeCaseTransitionIndex == NELEMS(sBadgeCaseCoverScalingSpeeds)) {
            trainerCaseApp->badgeCaseOpenState = BADGE_CASE_CLOSED;
            trainerCaseApp->badgeCaseCoverYScale = 1 << FX32_SHIFT;
            trainerCaseApp->subState = BADGE_CASE_SUBSTATE_DONE;
        }
        break;
    case BADGE_CASE_SUBSTATE_DONE:
        return TRUE;
    }

    MtxFx22 affineTransform;

    fx32 xScale = FX_Inv(1 << FX32_SHIFT);
    fx32 yScale = FX_Inv(trainerCaseApp->badgeCaseCoverYScale);

    affineTransform._00 = xScale;
    affineTransform._01 = 0;
    affineTransform._10 = 0;
    affineTransform._11 = yScale;

    SVC_WaitVBlankIntr();
    G2_SetBG3Affine(&affineTransform, 128, 0, 0, 0);

    return FALSE;
}

int TrainerCase_GetPlayerInput(TrainerCaseApp *trainerCaseApp);

void TrainerCase_HandleBadgePolishing(TrainerCaseApp *trainerCaseApp);

void TrainerCase_RedrawBadgeCaseButton(TrainerCaseApp *trainerCaseApp, u8 buttonSpriteIndex);

void TrainerCase_HideGymLeaderFace_Unused(TrainerCaseApp *trainerCaseApp, u8 gymLeader);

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
