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

BOOL TrainerCaseApp_Init(ApplicationManager *appMan, int *state)
{
    SetVBlankCallback(NULL, NULL);
    SetHBlankCallback(NULL, NULL);
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();

    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);

    SetAutorepeat(4, 8);
    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_TRAINER_CASE, HEAP_SIZE_TRAINER_CASE);

    TrainerCaseApp *trainerCaseApp = ApplicationManager_NewData(appMan, sizeof(TrainerCaseApp), HEAP_ID_TRAINER_CASE);

    memset(trainerCaseApp, 0, sizeof(TrainerCaseApp));

    trainerCaseApp->trainerCase = ApplicationManager_Args(appMan);
    trainerCaseApp->bgConfig = BgConfig_New(HEAP_ID_TRAINER_CASE);

    TrainerCaseApp_InitStrings(trainerCaseApp);
    TrainerCase_SetVRAMBanks();
    TrainerCaseApp_InitBackgrounds(trainerCaseApp->bgConfig);
    TrainerCase_DrawTrainerCard(trainerCaseApp);

    EnableTouchPad();
    InitializeTouchPad(4);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_56, SEQ_NONE, 0);
    TrainerCaseApp_InitBadgeChimeState(&trainerCaseApp->badgeChimeState);
    Sound_PlayEffect(SEQ_SE_DP_CARD3_sseq);
    TrainerCaseApp_InitSpriteData(&trainerCaseApp->spriteData);

    u8 badgesObtained[MAX_BADGES];

    for (int badgeID = 0; badgeID < MAX_BADGES; badgeID++) {
        if (trainerCaseApp->trainerCase->badges[badgeID].obtained) {
            badgesObtained[badgeID] = TRUE;
        } else {
            badgesObtained[badgeID] = FALSE;
        }
    }

    TrainerCase_DrawBadgeCaseSprites(&trainerCaseApp->spriteData, badgesObtained);

    TrainerCard_AddWindows(trainerCaseApp->bgConfig, trainerCaseApp->windows);

    for (u8 gymLeader = 0; gymLeader < MAX_BADGES; gymLeader++) {
        if ((trainerCaseApp->trainerCase->gymLeadersToHideUnused >> gymLeader) & 0x1) {
            // never reached, relevant field is always 0
            TrainerCase_HideGymLeaderFace_Unused(trainerCaseApp, gymLeader);
        }
    }

    Bg_CopyTilemapBufferToVRAM(trainerCaseApp->bgConfig, BG_LAYER_MAIN_3);

    TrainerCard_DrawFrontText(trainerCaseApp->windows, trainerCaseApp->trainerCase);

    if (trainerCaseApp->trainerCase->liveTimeDisplay) {
        TrainerCard_BlinkPlaytimeColon(&trainerCaseApp->windows[TRAINER_CARD_WINDOW_TIME], TRUE, trainerCaseApp->colonString);
    }

    trainerCaseApp->viewingBack = FALSE;
    trainerCaseApp->badgeCaseOpenState = BADGE_CASE_CLOSED;
    trainerCaseApp->touchedRectangleIndex = TOUCHSCREEN_INPUT_NONE;
    trainerCaseApp->badgeCaseButtonPushed = FALSE;
    trainerCaseApp->badgeCaseButtonState = BUTTON_STATE_DEFAULT;

    for (u8 badgeID = 0; badgeID < MAX_BADGES; badgeID++) {
        trainerCaseApp->polishingProgress[badgeID] = 0;

        if (trainerCaseApp->trainerCase->badges[badgeID].obtained) {
            u8 polishLevel = TrainerCase_GetBadgePolishLevel(trainerCaseApp->trainerCase->badges[badgeID].polish);

            if (polishLevel <= BADGE_POLISH_LEVEL_4_SPARKLES) {
                if (polishLevel == BADGE_POLISH_LEVEL_4_SPARKLES) {
                    TrainerCase_DrawBadgeDirt(&trainerCaseApp->spriteData, badgeID, 0);
                } else {
                    TrainerCase_DrawBadgeDirt(&trainerCaseApp->spriteData, badgeID, BADGE_POLISH_LEVEL_2_SPARKLES - polishLevel);
                }
            }

            if (polishLevel == BADGE_POLISH_LEVEL_2_SPARKLES) {
                Sprite_SetDrawFlag(trainerCaseApp->spriteData.sprites[TRAINER_CASE_TWO_SPARKLES_SPRITES_INDEX + badgeID], TRUE);
            } else if (polishLevel == BADGE_POLISH_LEVEL_4_SPARKLES) {
                Sprite_SetDrawFlag(trainerCaseApp->spriteData.sprites[TRAINER_CASE_FOUR_SPARKLES_SPRITES_INDEX + badgeID], TRUE);
            }
        }
    }

    TrainerCase_ResetAffineTransforms();

    SetVBlankCallback(TrainerCase_TransferGraphicsOnVBlank, NULL);
    NetworkIcon_InitIfConnected();
    Sound_SetPlayerVolume(PLAYER_FIELD, SOUND_VOLUME_MAX / 3);
    StartScreenFade(FADE_SUB_THEN_MAIN, FADE_TYPE_DOWNWARD_IN, FADE_TYPE_DOWNWARD_IN, COLOR_BLACK, 6, 1, HEAP_ID_TRAINER_CASE);

    return TRUE;
}

void TrainerCase_DrawTrainerCard(TrainerCaseApp *trainerCaseApp);

// D/P trainer card message bank 0x22d (pl_msg numbering differs): entries used by the front text
#define TRAINER_CARD_DP_TEXT_BANK                  0x22d
#define TRAINER_CARD_DP_TEXT_FORMAT_MONEY          14
#define TRAINER_CARD_DP_TEXT_FORMAT_HHMM_COLON     15
#define TRAINER_CARD_DP_TEXT_FORMAT_HHMM_NO_COLON  16
#define TRAINER_CARD_DP_TEXT_FORMAT_MMDD20YY       17

void TrainerCard_DrawFrontText(Window windows[], const TrainerCase *trainerCase);
