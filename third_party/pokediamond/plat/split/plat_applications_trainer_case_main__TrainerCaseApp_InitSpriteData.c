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

void TrainerCaseApp_InitSpriteData(TrainerCaseSpriteData *spriteData)
{
    TrainerCaseApp_InitCharPlttTransferBuffers();
    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 128, 0, 32, 0, 128, 0, 32, HEAP_ID_TRAINER_CASE);

    spriteData->spriteList = SpriteList_InitRendering(MAX_BADGES * 3 + 1, &spriteData->g2dRenderer, HEAP_ID_TRAINER_CASE);

    for (int resourceType = SPRITE_RESOURCE_CHAR; resourceType < MAX_SPRITE_RESOURCE_GEN4; resourceType++) {
        spriteData->spriteResourceCollection[resourceType] = SpriteResourceCollection_New(sSpriteResourceCapacities[resourceType], resourceType, HEAP_ID_TRAINER_CASE);
    }

    spriteData->spriteResources[SPRITE_RESOURCE_CHAR] = SpriteResourceCollection_AddTiles(spriteData->spriteResourceCollection[SPRITE_RESOURCE_CHAR], NARC_INDEX_GRAPHIC__TRAINER_CASE, 28, FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, HEAP_ID_TRAINER_CASE);
    spriteData->spriteResources[SPRITE_RESOURCE_PLTT] = SpriteResourceCollection_AddPalette(spriteData->spriteResourceCollection[SPRITE_RESOURCE_PLTT], NARC_INDEX_GRAPHIC__TRAINER_CASE, 11, FALSE, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 9, HEAP_ID_TRAINER_CASE);
    spriteData->spriteResources[SPRITE_RESOURCE_CELL] = SpriteResourceCollection_Add(spriteData->spriteResourceCollection[SPRITE_RESOURCE_CELL], NARC_INDEX_GRAPHIC__TRAINER_CASE, 37, FALSE, 1, SPRITE_RESOURCE_CELL, HEAP_ID_TRAINER_CASE);
    spriteData->spriteResources[SPRITE_RESOURCE_ANIM] = SpriteResourceCollection_Add(spriteData->spriteResourceCollection[SPRITE_RESOURCE_ANIM], NARC_INDEX_GRAPHIC__TRAINER_CASE, 39, FALSE, 1, SPRITE_RESOURCE_ANIM, HEAP_ID_TRAINER_CASE);

    SpriteTransfer_RequestChar(spriteData->spriteResources[SPRITE_RESOURCE_CHAR]);
    SpriteTransfer_RequestPlttWholeRange(spriteData->spriteResources[SPRITE_RESOURCE_PLTT]);

    const int badgePaletteNarcIndices[MAX_BADGES] = { 13, 14, 15, 16, 17, 18, 19, 20 };

    NARC *narc = NARC_ctor(NARC_INDEX_GRAPHIC__TRAINER_CASE, HEAP_ID_TRAINER_CASE);

    for (u8 badgeID = 0; badgeID < MAX_BADGES; badgeID++) {
        spriteData->badgePaletteBuffers[badgeID] = NARC_AllocAndReadWholeMember(narc, badgePaletteNarcIndices[badgeID], HEAP_ID_TRAINER_CASE);

        if (spriteData->badgePaletteBuffers[badgeID] != NULL) {
            if (!NNS_G2dGetUnpackedPaletteData(spriteData->badgePaletteBuffers[badgeID], &spriteData->badgePalettes[badgeID])) {
                Heap_Free(spriteData->badgePalettes[badgeID]);
                GF_ASSERT(FALSE);
            }
        } else {
            GF_ASSERT(FALSE);
        }
    }

    NARC_dtor(narc);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);
}

BOOL TrainerCaseApp_Init(ApplicationManager *appMan, int *state);

void TrainerCase_DrawTrainerCard(TrainerCaseApp *trainerCaseApp);

// D/P trainer card message bank 0x22d (pl_msg numbering differs): entries used by the front text
#define TRAINER_CARD_DP_TEXT_BANK                  0x22d
#define TRAINER_CARD_DP_TEXT_FORMAT_MONEY          14
#define TRAINER_CARD_DP_TEXT_FORMAT_HHMM_COLON     15
#define TRAINER_CARD_DP_TEXT_FORMAT_HHMM_NO_COLON  16
#define TRAINER_CARD_DP_TEXT_FORMAT_MMDD20YY       17

void TrainerCard_DrawFrontText(Window windows[], const TrainerCase *trainerCase);
