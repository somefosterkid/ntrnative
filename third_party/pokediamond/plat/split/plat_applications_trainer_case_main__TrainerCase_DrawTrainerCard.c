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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

void TrainerCase_DrawTrainerCard(TrainerCaseApp *trainerCaseApp)
{
    NNSG2dPaletteData *cardPaletteData;

    // will mostly be overwritten by TrainerCase_LoadCardPalette, with the exception of the palette for the trainer sprite
    void *nclrBuffer = Graphics_GetPlttData(NARC_INDEX_GRAPHIC__TRAINER_CASE, 0, &cardPaletteData, HEAP_ID_TRAINER_CASE);

    DC_FlushRange(cardPaletteData->pRawData, PALETTE_SIZE_EXT_BYTES);
    GXS_LoadBGPltt(cardPaletteData->pRawData, 0, PALETTE_SIZE_EXT_BYTES);
    Heap_Free(nclrBuffer);

    TrainerCase_LoadCardPalette(trainerCaseApp->trainerCase->cardLevel, trainerCaseApp->trainerCase->pokedexObtained);

    NNSG2dPaletteData *lidPaletteData;

    nclrBuffer = Graphics_GetPlttData(NARC_INDEX_GRAPHIC__TRAINER_CASE, 10, &lidPaletteData, HEAP_ID_TRAINER_CASE);

    DC_FlushRange(lidPaletteData->pRawData, PALETTE_SIZE_EXT_BYTES);
    GX_LoadBGPltt(lidPaletteData->pRawData, 0, PALETTE_SIZE_EXT_BYTES);
    Heap_Free(nclrBuffer);

    TrainerCase_LoadCasePalette(trainerCaseApp->trainerCase->gameVersion);

    if (trainerCaseApp->trainerCase->trainerAppearance == (u8)TRAINER_APPEARANCE_DEFAULT) {
        trainerCaseApp->trainerSprite = LoadMemberFromNARC(NARC_INDEX_GRAPHIC__TRAINER_CASE, 27, FALSE, HEAP_ID_TRAINER_CASE, FALSE);
        GF_ASSERT(trainerCaseApp->trainerSprite != NULL);

        BOOL success = NNS_G2dGetUnpackedBGCharacterData(trainerCaseApp->trainerSprite, &trainerCaseApp->trainerCharacterData);
        GF_ASSERT(success);

        if (trainerCaseApp->trainerCase->gender == GENDER_MALE) {
            trainerCaseApp->trainerScreenDataNSCRBuffer = Graphics_GetScrnData(NARC_INDEX_GRAPHIC__TRAINER_CASE, 35, FALSE, &trainerCaseApp->trainerScreenData, HEAP_ID_TRAINER_CASE);
        } else {
            trainerCaseApp->trainerScreenDataNSCRBuffer = Graphics_GetScrnData(NARC_INDEX_GRAPHIC__TRAINER_CASE, 36, FALSE, &trainerCaseApp->trainerScreenData, HEAP_ID_TRAINER_CASE);
        }
    } else {
        trainerCaseApp->trainerSprite = LoadMemberFromNARC(NARC_INDEX_GRAPHIC__TRAINER_CASE, sTrainerAppearanceNarcIndices[trainerCaseApp->trainerCase->trainerAppearance], FALSE, HEAP_ID_TRAINER_CASE, FALSE);
        GF_ASSERT(trainerCaseApp->trainerSprite != NULL);

        BOOL success = NNS_G2dGetUnpackedBGCharacterData(trainerCaseApp->trainerSprite, &trainerCaseApp->trainerCharacterData);
        GF_ASSERT(success);

        trainerCaseApp->trainerScreenDataNSCRBuffer = Graphics_GetScrnData(NARC_INDEX_GRAPHIC__TRAINER_CASE, 42, FALSE, &trainerCaseApp->trainerScreenData, HEAP_ID_TRAINER_CASE);

        TrainerCase_LoadTrainerAppearancePalette(trainerCaseApp->trainerCase->trainerAppearance);
    }

    TrainerCase_DrawTrainer(trainerCaseApp);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__TRAINER_CASE, 23, trainerCaseApp->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, HEAP_ID_TRAINER_CASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__TRAINER_CASE, 30, trainerCaseApp->bgConfig, BG_LAYER_SUB_2, 0, 0, FALSE, HEAP_ID_TRAINER_CASE);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__TRAINER_CASE, 24, trainerCaseApp->bgConfig, BG_LAYER_SUB_1, 0, 0, FALSE, HEAP_ID_TRAINER_CASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__TRAINER_CASE, 32, trainerCaseApp->bgConfig, BG_LAYER_SUB_1, 0, 0, FALSE, HEAP_ID_TRAINER_CASE);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__TRAINER_CASE, 25, trainerCaseApp->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, HEAP_ID_TRAINER_CASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__TRAINER_CASE, 33, trainerCaseApp->bgConfig, BG_LAYER_MAIN_2, 0, 0, FALSE, HEAP_ID_TRAINER_CASE);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__TRAINER_CASE, 26, trainerCaseApp->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, HEAP_ID_TRAINER_CASE);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__TRAINER_CASE, 34, trainerCaseApp->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, HEAP_ID_TRAINER_CASE);

    TrainerCase_ConvertSignature1BppTo8Bpp(trainerCaseApp->trainerCase->signature, trainerCaseApp->signature);
}

// D/P trainer card message bank 0x22d (pl_msg numbering differs): entries used by the front text
#define TRAINER_CARD_DP_TEXT_BANK                  0x22d
#define TRAINER_CARD_DP_TEXT_FORMAT_MONEY          14
#define TRAINER_CARD_DP_TEXT_FORMAT_HHMM_COLON     15
#define TRAINER_CARD_DP_TEXT_FORMAT_HHMM_NO_COLON  16
#define TRAINER_CARD_DP_TEXT_FORMAT_MMDD20YY       17

void TrainerCard_DrawFrontText(Window windows[], const TrainerCase *trainerCase);
