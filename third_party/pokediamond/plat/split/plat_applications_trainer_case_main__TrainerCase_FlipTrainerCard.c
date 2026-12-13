#include "pch/global_pch.h"
#define Bg_ClearTilemap BgClearTilemapBufferAndCommit
#define Graphics_LoadTilemapToBgLayer GfGfxLoader_LoadScrnData
#define Sound_PlayEffect PlaySE
#define TrainerCard_DrawBackText ov57_021D8CF8
#include "pch/global_pch.h"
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
void TrainerCase_DrawTrainerCard(TrainerCaseApp *trainerCaseApp);
void TrainerCase_TeardownBgs(BgConfig *bgConfig);
BOOL TrainerCase_FlipTrainerCard(TrainerCaseApp *trainerCaseApp);
BOOL TrainerCase_OpenCloseBadgeCase(TrainerCaseApp *trainerCaseApp);
int TrainerCase_GetPlayerInput(TrainerCaseApp *trainerCaseApp);
void TrainerCase_HandleBadgePolishing(TrainerCaseApp *trainerCaseApp);
void TrainerCase_LoadCardPalette(u8 level, u8 pokedexObtained);
void TrainerCase_LoadCasePalette(u8 gameVersion);
void TrainerCase_LoadTrainerAppearancePalette(u8 trainerAppearance);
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

void TrainerCase_LoadCardPalette(u8 cardLevel, u8 pokedexObtained);

void TrainerCase_LoadCasePalette(u8 gameVersion);

void TrainerCase_LoadTrainerAppearancePalette(u8 trainerAppearance);

void TrainerCaseApp_InitBackgrounds(BgConfig *bgConfig);

void TrainerCase_DrawTrainerCard(TrainerCaseApp *trainerCaseApp);

void TrainerCase_TeardownBgs(BgConfig *bgConfig);

BOOL TrainerCase_FlipTrainerCard(TrainerCaseApp *trainerCaseApp)
{
    BOOL doneFlipping = FALSE;

    switch (trainerCaseApp->subState) {
    case FLIP_SUBSTATE_INITIAL:
        trainerCaseApp->cardScalingSpeed = 8;
        trainerCaseApp->cardXScale = 1 << FX32_SHIFT;
        trainerCaseApp->cardYScale = 1 << FX32_SHIFT;
        trainerCaseApp->cardXScale += 2 << (FX32_SHIFT - 6);
        trainerCaseApp->cardYScale += 2 << (FX32_SHIFT - 6);

        Sound_PlayEffect(SEQ_SE_DP_CARD5_sseq);

        trainerCaseApp->subState++;
        break;
    case FLIP_SUBSTATE_SCALE_DOWN:
        trainerCaseApp->cardXScale -= 2 << (FX32_SHIFT - trainerCaseApp->cardScalingSpeed);

        if (trainerCaseApp->cardXScale <= 0) {
            trainerCaseApp->cardXScale = 36;
            trainerCaseApp->subState++;
        }

        trainerCaseApp->cardScalingSpeed--;

        if (trainerCaseApp->cardScalingSpeed <= 1) {
            trainerCaseApp->cardScalingSpeed = 1;
        }
        break;
    case FLIP_SUBSTATE_DRAW_OTHER_SIDE:
        if (!trainerCaseApp->viewingBack) {
            trainerCaseApp->viewingBack = TRUE;
            Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__TRAINER_CASE, 31, trainerCaseApp->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, HEAP_ID_TRAINER_CASE);
            TrainerCard_ClearWindows(trainerCaseApp->windows, TRAINER_CARD_WINDOW_ID, TRAINER_CARD_WINDOW_ADVENTURE_STARTED);
            TrainerCase_ClearTrainerSprite(trainerCaseApp);
            Bg_ClearTilemap(trainerCaseApp->bgConfig, BG_LAYER_SUB_3);
            TrainerCard_DrawBackText(trainerCaseApp->windows, trainerCaseApp->trainerCase);
            TrainerCase_DisplaySignature(trainerCaseApp->bgConfig, BG_LAYER_SUB_3, trainerCaseApp->signature);
        } else {
            trainerCaseApp->viewingBack = FALSE;
            Graphics_LoadTilemapToBgLayer(NARC_INDEX_GRAPHIC__TRAINER_CASE, 30, trainerCaseApp->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, HEAP_ID_TRAINER_CASE);
            TrainerCard_ClearWindows(trainerCaseApp->windows, TRAINER_CARD_WINDOW_HOF_DEBUT, TRAINER_CARD_WINDOW_LINK_TRADES);
            Bg_ClearTilemap(trainerCaseApp->bgConfig, BG_LAYER_SUB_3);
            TrainerCase_DrawTrainer(trainerCaseApp);
            TrainerCard_DrawFrontText(trainerCaseApp->windows, trainerCaseApp->trainerCase);
        }

        trainerCaseApp->subState++;
        break;
    case FLIP_SUBSTATE_SCALE_UP:
        trainerCaseApp->cardScalingSpeed++;

        if (trainerCaseApp->cardScalingSpeed > 8) {
            trainerCaseApp->cardScalingSpeed = 8;
        }

        trainerCaseApp->cardXScale += 2 << (FX32_SHIFT - trainerCaseApp->cardScalingSpeed);

        if (trainerCaseApp->cardXScale >= 1 << FX32_SHIFT) {
            trainerCaseApp->cardXScale = 1 << FX32_SHIFT;
            trainerCaseApp->cardXScale = 1 << FX32_SHIFT;
            trainerCaseApp->cardYScale = 1 << FX32_SHIFT;
            doneFlipping = TRUE;
        }
        break;
    }

    MtxFx22 affineTransform;

    fx32 xScale = FX_Inv(trainerCaseApp->cardXScale);
    fx32 yScale = FX_Inv(trainerCaseApp->cardYScale);

    affineTransform._00 = xScale;
    affineTransform._01 = 0;
    affineTransform._10 = 0;
    affineTransform._11 = yScale;

    SVC_WaitVBlankIntr();

    G2S_SetBG2Affine(&affineTransform, HW_LCD_WIDTH / 2, HW_LCD_HEIGHT / 2, 0, 0);
    G2S_SetBG3Affine(&affineTransform, HW_LCD_WIDTH / 2, HW_LCD_HEIGHT / 2, 0, 0);

    return doneFlipping;
}

BOOL TrainerCase_OpenCloseBadgeCase(TrainerCaseApp *trainerCaseApp);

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
