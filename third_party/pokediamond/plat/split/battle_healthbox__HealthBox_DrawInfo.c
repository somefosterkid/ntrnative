#include "battle/healthbox.h"

#include <nitro.h>
#include <stdlib.h>
#include <string.h>

#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "constants/string.h"

#include "battle/battle_system.h"

#include "assert.h"
#include "bg_window.h"
#include "font_special_chars.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "palette.h"
#include "pokemon.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"
#include "unk_0208C098.h"

#include "res/graphics/battle/sprites.naix"
#include "res/text/bank/battle_strings.h"

#define HEALTHBOX_SCROLL_SPEED      24
#define HEALTHBOX_SCROLL_OUT_OFFSET 160

#define HEALTHBOX_X_OFFSET_SOLO_PLAYER   192
#define HEALTHBOX_Y_OFFSET_SOLO_PLAYER   116
#define HEALTHBOX_X_OFFSET_SOLO_ENEMY    58
#define HEALTHBOX_Y_OFFSET_SOLO_ENEMY    36
#define HEALTHBOX_X_OFFSET_PLAYER_SLOT_1 HEALTHBOX_X_OFFSET_SOLO_PLAYER
#define HEALTHBOX_Y_OFFSET_PLAYER_SLOT_1 HEALTHBOX_Y_OFFSET_SOLO_PLAYER - 13
#define HEALTHBOX_X_OFFSET_PLAYER_SLOT_2 HEALTHBOX_X_OFFSET_SOLO_PLAYER + 6
#define HEALTHBOX_Y_OFFSET_PLAYER_SLOT_2 HEALTHBOX_Y_OFFSET_SOLO_PLAYER + 16
#define HEALTHBOX_X_OFFSET_ENEMY_SLOT_1  HEALTHBOX_X_OFFSET_SOLO_ENEMY + 6
#define HEALTHBOX_Y_OFFSET_ENEMY_SLOT_1  HEALTHBOX_Y_OFFSET_SOLO_ENEMY - 20
#define HEALTHBOX_X_OFFSET_ENEMY_SLOT_2  HEALTHBOX_X_OFFSET_SOLO_ENEMY
#define HEALTHBOX_Y_OFFSET_ENEMY_SLOT_2  HEALTHBOX_Y_OFFSET_SOLO_ENEMY + 9

#define HEALTHBOX_WINDOW_BLOCK_SIZE 32

#define HEALTHBOX_NAME_BLOCK_COUNT_X    8
#define HEALTHBOX_NAME_BLOCK_COUNT_Y    2
#define HEALTHBOX_NAME_WINDOW_OFFSET    0
#define HEALTHBOX_NAME_BYTE_SIZE        (HEALTHBOX_NAME_BLOCK_COUNT_X * HEALTHBOX_NAME_BLOCK_COUNT_Y * HEALTHBOX_WINDOW_BLOCK_SIZE)
#define HEALTHBOX_NAME_BACKGROUND_COLOR 0xF
#define HEALTHBOX_NAME_TEXT_COLOR       TEXT_COLOR(14, 2, HEALTHBOX_NAME_BACKGROUND_COLOR)

#define HEALTHBOX_HP_CELL_COUNT  6
#define HEALTHBOX_EXP_CELL_COUNT 12

#define VRAM_TRANSFER_DST(vram, transferTable, index_0, index_1, imgProxy) ( \
    (void *)((u32)vram + transferTable[index_0][index_1].pos + imgProxy->vramLocation.baseAddrOfVram[NNS_G2D_VRAM_TYPE_2DMAIN]))

#define S32_MIN -2147483648

typedef struct VRAMTransfer {
    u16 pos;
    u16 size;
} VRAMTransfer;

typedef struct HealthboxLevelUpFlashState {
    HealthBox *healthbox;
    u8 *done;
    u8 state;
    u8 paletteOffset;
    s8 blendIntensity;
} HealthboxLevelUpFlashState;

enum HealthBoxPart {
    HEALTHBOX_PART_HP_H = 0,
    HEALTHBOX_PART_HP_P,
    HEALTHBOX_PART_HP_GREEN_FILL_0,
    HEALTHBOX_PART_HP_GREEN_FILL_1,
    HEALTHBOX_PART_HP_GREEN_FILL_2,
    HEALTHBOX_PART_HP_GREEN_FILL_3,
    HEALTHBOX_PART_HP_GREEN_FILL_4,
    HEALTHBOX_PART_HP_GREEN_FILL_5,
    HEALTHBOX_PART_HP_GREEN_FILL_6,
    HEALTHBOX_PART_HP_GREEN_FILL_7,
    HEALTHBOX_PART_HP_GREEN_FILL_8,
    HEALTHBOX_PART_HP_YELLOW_FILL_0,
    HEALTHBOX_PART_HP_YELLOW_FILL_1,
    HEALTHBOX_PART_HP_YELLOW_FILL_2,
    HEALTHBOX_PART_HP_YELLOW_FILL_3,
    HEALTHBOX_PART_HP_YELLOW_FILL_4,
    HEALTHBOX_PART_HP_YELLOW_FILL_5,
    HEALTHBOX_PART_HP_YELLOW_FILL_6,
    HEALTHBOX_PART_HP_YELLOW_FILL_7,
    HEALTHBOX_PART_HP_YELLOW_FILL_8,
    HEALTHBOX_PART_HP_RED_FILL_0,
    HEALTHBOX_PART_HP_RED_FILL_1,
    HEALTHBOX_PART_HP_RED_FILL_2,
    HEALTHBOX_PART_HP_RED_FILL_3,
    HEALTHBOX_PART_HP_RED_FILL_4,
    HEALTHBOX_PART_HP_RED_FILL_5,
    HEALTHBOX_PART_HP_RED_FILL_6,
    HEALTHBOX_PART_HP_RED_FILL_7,
    HEALTHBOX_PART_HP_RED_FILL_8,
    HEALTHBOX_PART_EXP_FILL_0,
    HEALTHBOX_PART_EXP_FILL_1,
    HEALTHBOX_PART_EXP_FILL_2,
    HEALTHBOX_PART_EXP_FILL_3,
    HEALTHBOX_PART_EXP_FILL_4,
    HEALTHBOX_PART_EXP_FILL_5,
    HEALTHBOX_PART_EXP_FILL_6,
    HEALTHBOX_PART_EXP_FILL_7,
    HEALTHBOX_PART_EXP_FILL_8,
    HEALTHBOX_PART_STATUS_HEALTHY_0,
    HEALTHBOX_PART_STATUS_HEALTHY_1,
    HEALTHBOX_PART_STATUS_HEALTHY_2,
    HEALTHBOX_PART_STATUS_PARALYSIS_0,
    HEALTHBOX_PART_STATUS_PARALYSIS_1,
    HEALTHBOX_PART_STATUS_PARALYSIS_2,
    HEALTHBOX_PART_STATUS_FREEZE_0,
    HEALTHBOX_PART_STATUS_FREEZE_1,
    HEALTHBOX_PART_STATUS_FREEZE_2,
    HEALTHBOX_PART_STATUS_SLEEP_0,
    HEALTHBOX_PART_STATUS_SLEEP_1,
    HEALTHBOX_PART_STATUS_SLEEP_2,
    HEALTHBOX_PART_STATUS_POISON_0,
    HEALTHBOX_PART_STATUS_POISON_1,
    HEALTHBOX_PART_STATUS_POISON_2,
    HEALTHBOX_PART_STATUS_BURN_0,
    HEALTHBOX_PART_STATUS_BURN_1,
    HEALTHBOX_PART_STATUS_BURN_2,
    HEALTHBOX_PART_EMPTY_0,
    HEALTHBOX_PART_EMPTY_1,
    HEALTHBOX_PART_EMPTY_2,
    HEALTHBOX_PART_CAUGHT_INDICATOR,
    HEALTHBOX_PART_LEVEL_FEMALE_TOP_0,
    HEALTHBOX_PART_LEVEL_FEMALE_TOP_1,
    HEALTHBOX_PART_LEVEL_MALE_TOP_0,
    HEALTHBOX_PART_LEVEL_MALE_TOP_1,
    HEALTHBOX_PART_LEVEL_GENDERLESS_TOP_0,
    HEALTHBOX_PART_LEVEL_GENDERLESS_TOP_1,
    HEALTHBOX_PART_HP_H_2,
    HEALTHBOX_PART_HP_P_2,
    HEALTHBOX_PART_BAR_END,
    HEALTHBOX_PART_SLASH,
    HEALTHBOX_PART_NUMBERS_LEFT,
    HEALTHBOX_PART_NUMBERS_RIGHT,
    HEALTHBOX_PART_LEVEL_FEMALE_BOTTOM_0,
    HEALTHBOX_PART_LEVEL_FEMALE_BOTTOM_1,
    HEALTHBOX_PART_LEVEL_MALE_BOTTOM_0,
    HEALTHBOX_PART_LEVEL_MALE_BOTTOM_1,
    HEALTHBOX_PART_LEVEL_GENDERLESS_BOTTOM_0,
    HEALTHBOX_PART_LEVEL_GENDERLESS_BOTTOM_1,
};

static s32 HealthBox_DrawGauge(HealthBox *healthbox, enum HealthBoxGaugeType gaugeType);
static s32 UpdateGauge(s32 max, s32 cur, s32 diff, s32 *temp, u8 size, u16 fillOffset);
static u8 FillCells(s32 max, s32 cur, s32 diff, s32 *temp, u8 *cells, u8 cellNum);
static u32 CalcGaugeFill(s32 curVal, s32 diff, s32 maxVal, u8 gaugeSize);
static const u8 *GetHealthBoxPartsTile(enum HealthBoxPart part);
static void DrawGauge(HealthBox *healthbox, u8 gaugeType);
static void HealthBox_DrawBattlerName(HealthBox *healthbox);
static void HealthBox_DrawLevelText(HealthBox *healthbox);
static void HealthBox_DrawLevelNumber(HealthBox *healthbox);
static void HealthBox_DrawCurrentHP(HealthBox *healthbox, u32 hp);
static void HealthBox_DrawMaxHP(HealthBox *healthbox);
static void HealthBox_DrawCaughtIcon(HealthBox *healthbox);
static void HealthBox_DrawStatusIcon(HealthBox *healthbox, enum HealthBoxPart part);
static void HealthBox_DrawBallCount(HealthBox *healthbox, u32 flags);
static void HealthBox_DrawBallsLeftMessage(HealthBox *healthbox, u32 flags);
void HealthBox_LoadMainPalette(SpriteSystem *spriteSys, SpriteManager *handler, PaletteData *palette, int type);
void Healthbox_DeleteArrowSprite(HealthBox *healthbox);
void Healthbox_UnloadArrowSpriteObjects(HealthBox *healthbox);
const SpriteTemplate *HealthBox_MainSpriteTemplate(u8 type);
const SpriteTemplate *HealthBox_ArrowSpriteTemplate(u8 type);
static void Healthbox_Task_Scroll(SysTask *task, void *data);
static void Healthbox_Task_LevelUpFlashAnimation(SysTask *task, void *param1);
static void Healthbox_StartBobAnimation(HealthBox *healthbox);
static void Healthbox_StopBobAnimation(HealthBox *healthbox);
static void Healthbox_Task_Bob(SysTask *task, void *data);
static void HealthBox_EnableArrow(HealthBox *healthbox, BOOL enable);

extern ALIGN_4 const s8 sArrowOffsetX[];

extern const VRAMTransfer sBattlerNameVRAMTransfer[][4];

extern const VRAMTransfer sLevelIconVRAMTransfer[6][2];

extern const VRAMTransfer sLevelNumberVRAMTransfer[6][2];

extern const VRAMTransfer sCurrentHPNumberVRAMTransfer[6][2];

extern const VRAMTransfer sMaxHPNumberVRAMTransfer[6];

extern const VRAMTransfer sHPGaugeVRAMTransfer[6][2];

extern const VRAMTransfer sCaughtIconVRAMTransfer[6];

extern const VRAMTransfer sStatusIconVRAMTransfer[6];

extern const VRAMTransfer sBallCountVRAMTransfer[4];

extern const VRAMTransfer sBallsLeftVRAMTransfer[4];

extern const VRAMTransfer sHPDisplayLeftVRAMTransfer[6];

extern const VRAMTransfer sHPDisplayRightVRAMTransfer[6];

extern const VRAMTransfer sHPDisplaySlashVRAMTransfer[6];

#define HEALTHBOX_MAIN_PALETTE_RESID    20006
#define HEALTHBOX_EFFECTS_PALETTE_RESID 20007
#define HEALTHBOX_SAFARI_PALETTE_RESID  20008

extern const SpriteTemplate sHealthBoxTemplate_SoloPlayer;

extern const SpriteTemplate sHealthBoxTemplate_SoloEnemy;

extern const SpriteTemplate sHealthBoxTemplate_PlayerSlot1;

extern const SpriteTemplate sHealthBoxTemplate_EnemySlot1;

extern const SpriteTemplate sHealthBoxTemplate_PlayerSlot2;

extern const SpriteTemplate sHealthBoxTemplate_EnemySlot2;

extern const SpriteTemplate sHealthBoxTemplate_Arrow;

extern const SpriteTemplate sHealthBoxTemplate_NoPlayerMon;

#include "res/graphics/battle/healthbox/healthbox_parts.4bpp.h"

void HealthBox_LoadResources(SpriteSystem *spriteSys, SpriteManager *spriteMan, PaletteData *palette, enum HealthBoxType healthbox);

void HealthBox_LoadMainPalette(SpriteSystem *spriteSys, SpriteManager *handler, PaletteData *palette, int type);

ManagedSprite *HealthBox_DrawSprite(SpriteSystem *spriteSys, SpriteManager *handler, int type);

void HealthBox_DrawInfo(HealthBox *healthbox, u32 hp, u32 flags);

void Healthbox_DeleteMainSprite(HealthBox *healthbox);

void Healthbox_DeleteArrowSprite(HealthBox *healthbox);

void Healthbox_UnloadMainSpriteObjects(HealthBox *healthbox);

void Healthbox_UnloadArrowSpriteObjects(HealthBox *healthbox);

void Healthbox_CreateMainSprite(HealthBox *healthbox);

void Healthbox_DestroySprites(HealthBox *healthbox);

void Healthbox_ToggleHPDisplayMode(HealthBox *healthbox);

void HealthBox_CalcHP(HealthBox *healthbox, int damage) // CLEANUP: all calls pass in damage from healthbox, pls fix.
;

s32 Healthbox_DrawHPBar(HealthBox *healthbox);

void HealthBox_CalcExp(HealthBox *healthbox, int expReward);

s32 Healthbox_DrawExpBar(HealthBox *healthbox);

void Healthbox_Activate(HealthBox *healthbox);

void Healthbox_Deactivate(HealthBox *healthbox);

void Healthbox_SetExplicitPriority(HealthBox *healthbox, int priority);

/**
 * @brief Enable the extended arrow-graphic used by the healthbox for Pokemon battlers.
 *
 * @param battleSys
 * @param enable
 */
void HealthBox_EnableArrow(HealthBox *battleSys, BOOL enable);

void HealthBox_Enable(HealthBox *battleSys, BOOL enable);

void HealthBox_OffsetPositionXY(HealthBox *healthbox, int x, int y);

void HealthBox_Scroll(HealthBox *healthbox, enum HealthBoxScrollDirection direction);

/**
 * @brief Scroll the healthbox in or out by the configured scroll-speed value.
 *
 * @param task
 * @param data
 */
void Healthbox_Task_Scroll(SysTask *task, void *data);

/**
 * @brief Draw the battler's name onto the healthbox.
 *
 * @param healthbox
 */
void HealthBox_DrawBattlerName(HealthBox *healthbox);

void HealthBox_DrawLevelText(HealthBox *healthbox);

void HealthBox_DrawLevelNumber(HealthBox *healthbox);

void HealthBox_DrawCurrentHP(HealthBox *healthbox, u32 hp);

void HealthBox_DrawMaxHP(HealthBox *healthbox);

void HealthBox_DrawCaughtIcon(HealthBox *healthbox);

void HealthBox_DrawStatusIcon(HealthBox *healthbox, enum HealthBoxPart part);

void HealthBox_DrawBallCount(HealthBox *healthbox, u32 flags);

void HealthBox_DrawBallsLeftMessage(HealthBox *healthbox, u32 flags);

s32 HealthBox_DrawGauge(HealthBox *healthbox, enum HealthBoxGaugeType gaugeType);

void DrawGauge(HealthBox *healthbox, u8 gaugeType);

/**
 * @brief Update the pixels of a gauge based on the calculated
 * change in the current value of a gauge.
 *
 * @param cur       Current value of the gauge
 * @param diff      Change to be applied to the current value
 * @param max       Max value of the gauge
 * @param size      Size of the gauge, in squares of fill
 * @param temp      Temporary value stored in the gauge
 * @return          Number of pixels to be filled
 */
s32 UpdateGauge(s32 max, s32 cur, s32 diff, s32 *temp, u8 size, u16 fillOffset);

u8 FillCells(s32 max, s32 cur, s32 diff, s32 *temp, u8 *cells, u8 cellNum);

/**
 * @brief Calculate the number of pixels that will need to be filled to account
 * for a change in the current value of a gauge.
 *
 * @param curVal    Current value of the gauge
 * @param diff      Change to be applied to the current value
 * @param maxVal    Max value of the gauge
 * @param gaugeSize Size of the gauge, in squares of fill
 * @return          Number of pixels to be filled
 */
u32 CalcGaugeFill(s32 curVal, s32 diff, s32 maxVal, u8 gaugeSize);

const u8 *GetHealthBoxPartsTile(enum HealthBoxPart part);

u8 HealthBox_Type(int battlerType, u32 battleType);

/**
 * @brief Grab the sprite template that applies to a given healthbox type.
 *
 * @param type  The healthbox type. See enum HealthBoxType for accepted values.
 * @return      Address of the SpriteTemplate struct which applies to this
 *              healthbox type.
 */
const SpriteTemplate *HealthBox_MainSpriteTemplate(u8 type);

const SpriteTemplate *HealthBox_ArrowSpriteTemplate(u8 type);

void Healthbox_StartLevelUpFlash(HealthBox *healthbox, u8 *doneFlag);

void Healthbox_Task_LevelUpFlashAnimation(SysTask *task, void *param1);

void dummy_02268468(HealthBox *healthbox);

void dummy_0226846C(HealthBox *healthbox);

void Healthbox_StartBobAnimation(HealthBox *healthbox);

void Healthbox_StopBobAnimation(HealthBox *healthbox);

void Healthbox_Task_Bob(SysTask *task, void *data);

void HealthBox_DrawInfo(HealthBox *healthbox, u32 hp, u32 flags)
{
    BOOL caughtSpecies = FALSE;

    GF_ASSERT(healthbox->mainSprite != NULL);

    u32 flagsCopy = flags;

    if (healthbox->type == HEALTHBOX_TYPE_SAFARI_ZONE) {
        flags &= HEALTHBOX_INFO_ALL_SAFARI;
    } else if (healthbox->type == HEALTHBOX_TYPE_PAL_PARK) {
        flags &= HEALTHBOX_INFO_ALL_PARK;
    } else {
        flags &= ~(HEALTHBOX_INFO_ALL_SAFARI | HEALTHBOX_INFO_ALL_PARK);
    }

    switch (healthbox->type) {
    case HEALTHBOX_TYPE_ENEMY_SOLO:
    case HEALTHBOX_TYPE_ENEMY_SLOT_1:
    case HEALTHBOX_TYPE_ENEMY_SLOT_2:
        // Never display current HP, max HP, or the EXP bar on an enemy healthbox
        flags &= ~HEALTHBOX_INFO_NOT_ON_ENEMY;
        caughtSpecies = TRUE;
        break;

    case HEALTHBOX_TYPE_PLAYER_SLOT_1:
    case HEALTHBOX_TYPE_PLAYER_SLOT_2:
        // Never display the EXP bar in doubles
        flags &= ~(HEALTHBOX_INFO_EXP_GAUGE | HEALTHBOX_INFO_CAUGHT_SPECIES);

        // Allow toggling between showing the HP bar and raw current/max numbers
        if (healthbox->numberMode == FALSE) {
            flags &= ~(HEALTHBOX_INFO_CURRENT_HP | HEALTHBOX_INFO_MAX_HP);
        } else {
            flags &= ~HEALTHBOX_INFO_HP_GAUGE;
        }
        break;

    case HEALTHBOX_TYPE_PLAYER_SOLO:
        // Never show the pokeball icon on a player's healthbox for a captured species
        flags &= ~HEALTHBOX_INFO_CAUGHT_SPECIES;
        break;

    case HEALTHBOX_TYPE_SAFARI_ZONE:
    case HEALTHBOX_TYPE_PAL_PARK:
        break;
    }

    if (BattleSystem_GetBattleType(healthbox->battleSys) & BATTLE_TYPE_TRAINER) {
        // Never show the pokeball icon on an enemy trainer's healthbox
        flags &= ~HEALTHBOX_INFO_CAUGHT_SPECIES;
    }

    if (flags & HEALTHBOX_INFO_HP_GAUGE) {
        HealthBox_CalcHP(healthbox, 0);
        HealthBox_DrawGauge(healthbox, HEALTHBOX_GAUGE_HP);
    }

    if (flags & HEALTHBOX_INFO_CURRENT_HP) {
        HealthBox_DrawCurrentHP(healthbox, hp);
    }

    if (flags & HEALTHBOX_INFO_MAX_HP) {
        HealthBox_DrawMaxHP(healthbox);
    }

    if ((flags & HEALTHBOX_INFO_LEVEL_TEXT) || (flags & HEALTHBOX_INFO_GENDER)) {
        HealthBox_DrawLevelText(healthbox);
    }

    if (flags & HEALTHBOX_INFO_LEVEL) {
        HealthBox_DrawLevelNumber(healthbox);
    }

    if (flags & HEALTHBOX_INFO_NAME) {
        HealthBox_DrawBattlerName(healthbox);
    }

    if (flags & HEALTHBOX_INFO_EXP_GAUGE) {
        HealthBox_CalcExp(healthbox, 0);
        HealthBox_DrawGauge(healthbox, HEALTHBOX_GAUGE_EXP);
    }

    if (flags & HEALTHBOX_INFO_CAUGHT_SPECIES) {
        HealthBox_DrawCaughtIcon(healthbox);
    }

    if (flags & HEALTHBOX_INFO_STATUS) {
        switch (healthbox->status) {
        default:
        case BATTLE_ANIMATION_NONE:
            HealthBox_DrawStatusIcon(healthbox, HEALTHBOX_PART_EMPTY_0);
            break;
        case BATTLE_ANIMATION_ASLEEP:
            HealthBox_DrawStatusIcon(healthbox, HEALTHBOX_PART_STATUS_SLEEP_0);
            break;
        case BATTLE_ANIMATION_POISONED:
            HealthBox_DrawStatusIcon(healthbox, HEALTHBOX_PART_STATUS_POISON_0);
            break;
        case BATTLE_ANIMATION_BURNED:
            HealthBox_DrawStatusIcon(healthbox, HEALTHBOX_PART_STATUS_BURN_0);
            break;
        case BATTLE_ANIMATION_FROZEN:
            HealthBox_DrawStatusIcon(healthbox, HEALTHBOX_PART_STATUS_FREEZE_0);
            break;
        case BATTLE_ANIMATION_PARALYZED:
            HealthBox_DrawStatusIcon(healthbox, HEALTHBOX_PART_STATUS_PARALYSIS_0);
            break;
        }
    }

    if (flags & (HEALTHBOX_INFO_COUNT_SAFARI_BALLS | HEALTHBOX_INFO_COUNT_PARK_BALLS)) {
        HealthBox_DrawBallCount(healthbox, flags);
    }

    if (flags & (HEALTHBOX_INFO_REMAINING_SAFARI_BALLS | HEALTHBOX_INFO_REMAINING_PARK_BALLS)) {
        HealthBox_DrawBallsLeftMessage(healthbox, flags);
    }
}
