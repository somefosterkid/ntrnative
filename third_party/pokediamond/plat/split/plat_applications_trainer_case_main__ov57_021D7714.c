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

BOOL TrainerCaseApp_Main(ApplicationManager *appMan, int *state)
{
    TrainerCaseApp *trainerCaseApp = ApplicationManager_Data(appMan);

    switch (*state) {
    case TRAINER_CASE_STATE_INITIAL:
        if (IsScreenFadeDone()) {
            *state = TRAINER_CASE_STATE_MAIN;
        }

        break;

    case TRAINER_CASE_STATE_MAIN: {
        int input = TrainerCase_GetPlayerInput(trainerCaseApp);

        if (input == INPUT_TOUCH_SCREEN_TAP) {
            if (trainerCaseApp->touchedRectangleIndex == TOUCH_RECTANGLE_OPEN_CLOSE_BADGE_CASE) {
                trainerCaseApp->badgeCaseButtonPushed = TRUE;
                trainerCaseApp->badgeCaseButtonState = BUTTON_STATE_PUSHED;

                Sprite_SetDrawFlag(trainerCaseApp->spriteData.sprites[TRAINER_CASE_BADGE_CASE_BUTTON_EFFECT_SPRITE_INDEX], TRUE);
                Sprite_SetAnimateFlag(trainerCaseApp->spriteData.sprites[TRAINER_CASE_BADGE_CASE_BUTTON_EFFECT_SPRITE_INDEX], TRUE);
                Sprite_SetAnim(trainerCaseApp->spriteData.sprites[TRAINER_CASE_BADGE_CASE_BUTTON_EFFECT_SPRITE_INDEX], BADGE_CASE_ANIM_BUTTON_PRESS_EFFECT);

                trainerCaseApp->subState = BADGE_CASE_SUBSTATE_INITIAL;
                trainerCaseApp->badgeCaseButtonAnimIndex = 0;
                trainerCaseApp->badgeCaseButtonAnimTimer = 0;
                trainerCaseApp->badgeCaseCoverMoving = FALSE;
                *state = TRAINER_CASE_STATE_OPEN_CLOSE_BADGE_CASE;
            } else {
                u8 badgeID = trainerCaseApp->touchedRectangleIndex - TOUCH_RECTANGLE_COAL_BADGE;

                if (trainerCaseApp->trainerCase->badges[badgeID].obtained) {
                    u8 polishLevel = TrainerCase_GetBadgePolishLevel(trainerCaseApp->trainerCase->badges[badgeID].polish);
                    TrainerCase_PlayBadgeChime(&trainerCaseApp->badgeChimeState, badgeID, polishLevel);
                }
            }
        } else if (input == INPUT_TOUCH_SCREEN_HOLD) {
            if (trainerCaseApp->badgeCaseButtonPushed && trainerCaseApp->touchedRectangleIndex != TOUCH_RECTANGLE_OPEN_CLOSE_BADGE_CASE) {
                trainerCaseApp->badgeCaseButtonPushed = FALSE;
                trainerCaseApp->badgeCaseButtonState = BUTTON_STATE_SPRING_BACK;
            }

            TrainerCase_HandleBadgePolishing(trainerCaseApp);
        } else {
            if (trainerCaseApp->badgeCaseButtonPushed && trainerCaseApp->badgeCaseButtonState == BUTTON_STATE_DEFAULT) {
                trainerCaseApp->badgeCaseButtonPushed = FALSE;
                trainerCaseApp->badgeCaseButtonState = BUTTON_STATE_SPRING_BACK;
            }

            if (trainerCaseApp->trainerCase->badgesInteractable) {
                TrainerCase_ResetBadgePolishingState(&trainerCaseApp->badgePolishingState);
            }

            if (input == INPUT_A_BUTTON) {
                trainerCaseApp->subState = FLIP_SUBSTATE_INITIAL;
                *state = TRAINER_CASE_STATE_FLIP_CARD;
            } else if (input == INPUT_B_BUTTON) {
                Sound_PlayEffect(SE_CONFIRM_sseq_3);

                StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_UPWARD_OUT, FADE_TYPE_UPWARD_OUT, COLOR_BLACK, 6, 1, HEAP_ID_TRAINER_CASE);
                *state = TRAINER_CASE_STATE_EXIT;
            }
        }

        TrainerCase_UpdatePlayTime(trainerCaseApp, trainerCaseApp->trainerCase->liveTimeDisplay);
        break;
    }
    case TRAINER_CASE_STATE_EXIT:
        if (IsScreenFadeDone()) {
            return TRUE;
        }
        break;
    case TRAINER_CASE_STATE_FLIP_CARD:
        if (TrainerCase_FlipTrainerCard(trainerCaseApp)) {
            *state = TRAINER_CASE_STATE_MAIN;
        }
        break;
    case TRAINER_CASE_STATE_OPEN_CLOSE_BADGE_CASE:
        if (trainerCaseApp->badgeCaseButtonState == BUTTON_STATE_DEFAULT) {
            int input = TrainerCase_GetPlayerInput(trainerCaseApp);

            if (input == INPUT_TOUCH_SCREEN_TAP) {
                if (trainerCaseApp->touchedRectangleIndex == TOUCH_RECTANGLE_OPEN_CLOSE_BADGE_CASE) {
                    trainerCaseApp->badgeCaseButtonPushed = TRUE;
                    trainerCaseApp->badgeCaseButtonState = BUTTON_STATE_PUSHED;
                    trainerCaseApp->badgeCaseButtonAnimIndex = 0;
                    trainerCaseApp->badgeCaseButtonAnimTimer = 0;
                }
            } else if (input == INPUT_TOUCH_SCREEN_HOLD) {
                if (trainerCaseApp->badgeCaseButtonPushed && trainerCaseApp->touchedRectangleIndex != TOUCH_RECTANGLE_OPEN_CLOSE_BADGE_CASE) {
                    trainerCaseApp->badgeCaseButtonPushed = FALSE;
                    trainerCaseApp->badgeCaseButtonState = BUTTON_STATE_SPRING_BACK;
                }
            } else {
                if (trainerCaseApp->badgeCaseButtonPushed) {
                    trainerCaseApp->badgeCaseButtonPushed = FALSE;
                    trainerCaseApp->badgeCaseButtonState = BUTTON_STATE_SPRING_BACK;
                }
            }
        }

        if (!trainerCaseApp->badgeCaseCoverMoving) {
            trainerCaseApp->badgeCaseCoverMoving = TrainerCase_OpenCloseBadgeCase(trainerCaseApp);
        }

        if (trainerCaseApp->badgeCaseCoverMoving) {
            trainerCaseApp->badgeCaseCoverMoving = FALSE;
            *state = TRAINER_CASE_STATE_MAIN;
        }
        break;
    }

    TrainerCase_HandleBadgeCaseButtonAnimation(trainerCaseApp);
    SpriteList_Update(trainerCaseApp->spriteData.spriteList);

    return FALSE;
}

BOOL TrainerCaseApp_Exit(ApplicationManager *appMan, int *state)
{
    TrainerCaseApp *trainerCaseApp = ApplicationManager_Data(appMan);

    TrainerCase_ResetAffineTransforms();
    TrainerCase_FreeStrings(trainerCaseApp);
    TrainerCase_FreeSprites(&trainerCaseApp->spriteData);

    Heap_Free(trainerCaseApp->trainerSprite);
    Heap_Free(trainerCaseApp->trainerScreenDataNSCRBuffer);

    TrainerCard_RemoveWindows(trainerCaseApp->windows);
    TrainerCase_TeardownBgs(trainerCaseApp->bgConfig);

    DisableTouchPad();
    ApplicationManager_FreeData(appMan);
    SetVBlankCallback(NULL, NULL);
    Heap_Destroy(HEAP_ID_TRAINER_CASE);
    Sound_SetPlayerVolume(PLAYER_FIELD, SOUND_VOLUME_MAX);

    return TRUE;
}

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
