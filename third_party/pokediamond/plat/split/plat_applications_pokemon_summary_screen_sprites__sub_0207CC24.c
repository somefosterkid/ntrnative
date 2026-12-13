#include "applications/pokemon_summary_screen/sprites.h"

#include <nitro.h>
#include <string.h>

#include "constants/narc.h"
#include "constants/pokemon.h"
#include "generated/items.h"

#include "applications/pokemon_summary_screen/main.h"
#include "applications/pokemon_summary_screen/subscreen.h"

#include "bg_window.h"
#include "gx_layers.h"
#include "move_table.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "ribbon.h"
#include "sprite.h"
#include "sprite_system.h"
#include "type_icon.h"
#include "vram_transfer.h"

#include "res/graphics/pokemon_summary_screen/pl_pst_gra.naix"
#include "res/graphics/sprite_templates/pokemon_summary_screen.h"

void SetTypeIcon(PokemonSummaryScreen *summaryScreen, u8 spriteIndex, u8 param2, u8 type);
static void SetMonAndTypeIcons(PokemonSummaryScreen *summaryScreen);
static void DrawConditionFlash(Sprite *sprite, u32 statValue, u32 highestValue, const s16 *bounds);

enum SummaryContestType {
    SUMMARY_CONTEST_TYPE_COOL = 0,
    SUMMARY_CONTEST_TYPE_BEAUTY,
    SUMMARY_CONTEST_TYPE_CUTE,
    SUMMARY_CONTEST_TYPE_SMART,
    SUMMARY_CONTEST_TYPE_TOUGH,
};

enum ConditionFlashBounds {
    FLASH_MAX_X = 0,
    FLASH_MAX_Y,
    FLASH_MIN_X,
    FLASH_MIN_Y,

    FLASH_BOUNDS_MAX,
};

#define MAX_SHEEN_SPRITES           SUMMARY_SHEEN_SPRITES_END - SUMMARY_SHEEN_SPRITES_START + 1
#define MAX_CONDITION_ARROW_SPRITES SUMMARY_CONDITION_ARROW_SPRITES_END - SUMMARY_CONDITION_ARROW_SPRITES_START + 1
#define MAX_CONDITION_FLASH_SPRITES SUMMARY_CONDITION_FLASH_SPRITES_END - SUMMARY_CONDITION_FLASH_SPRITES_START + 1

#define RIBBON_CURSOR_BASE_X 132
#define RIBBON_CURSOR_BASE_Y 56
#define RIBBON_SPACING_X     32
#define RIBBON_SPACING_Y     40

#define MOVE_SELECTOR_X      194
#define MOVE_SELECTOR_BASE_Y 48
#define PIXELS_BETWEEN_MOVES 32

#define CENTERED_TAB_POS_X  188
#define FOCUSED_TAB_WIDTH   24
#define UNFOCUSED_TAB_WIDTH 16

#define PAGE_ARROW_LEFT_X  -12
#define PAGE_ARROW_RIGHT_X -4
#define PAGE_ARROW_Y       24

// info page type icons
#define INFO_SOLO_MON_TYPE_ICON_X 216
#define INFO_MON_TYPE_ICON_1_X    199
#define INFO_MON_TYPE_ICON_2_X    233
#define INFO_MON_TYPE_ICON_Y      80

// moves page type icons
#define MOVES_MON_TYPE_ICON_1_X 63
#define MOVES_MON_TYPE_ICON_2_X 97
#define MOVES_MON_TYPE_ICON_Y   52

#define MOVE_TYPE_ICON_X      151
#define MOVE_TYPE_ICON_BASE_Y 42

#define MOVE_CATEGORY_ICON_X 108
#define MOVE_CATEGORY_ICON_Y 72

#define BATTLE_MOVE_MON_ICON_X 24
#define BATTLE_MOVE_MON_ICON_Y 48

#define CONTEST_MOVE_MON_ICON_X 32
#define CONTEST_MOVE_MON_ICON_Y 68

// contest stat dot position info for the contest move info
#define COOL_MAX_X 88
#define COOL_MIN_X 88
#define COOL_MAX_Y 49
#define COOL_MIN_Y 73

#define BEAUTY_MAX_X 110
#define BEAUTY_MIN_X 88
#define BEAUTY_MAX_Y 65
#define BEAUTY_MIN_Y 73

#define CUTE_MAX_X 103
#define CUTE_MIN_X 88
#define CUTE_MAX_Y 92
#define CUTE_MIN_Y 73

#define SMART_MAX_X 72
#define SMART_MIN_X 87
#define SMART_MAX_Y 92
#define SMART_MIN_Y 73

#define TOUGH_MAX_X 65
#define TOUGH_MIN_X 87
#define TOUGH_MAX_Y 65
#define TOUGH_MIN_Y 73

#define DOT_MAX_POS 300
#define DOT_MIN_POS 44

#define TAP_CIRCLE_BASE_Y 192

extern const SpriteTemplateFromResourceHeader sSummaryScreenSpriteTemplates[];

extern const u8 sBallIDToPaletteNum[];

void PokemonSummaryScreen_InitSpriteResources(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_FreeSpriteResources(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_UpdateArrowAndTapAnims(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_SetDefaultSpriteStates(PokemonSummaryScreen *summaryScreen);

u8 CalcPageTabsBaseXPos(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_UpdatePageTabSprites(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_SetPageArrowsPos(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_UpdatePageArrows(PokemonSummaryScreen *summaryScreen, BOOL showArrows);

void PokemonSummaryScreen_SetCaughtBallGfx(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_UpdateStatusIcon(PokemonSummaryScreen *summaryScreen);

void SetMonAndTypeIcons(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_UpdateTypeIcons(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_SetMonTypeIcons(PokemonSummaryScreen *summaryScreen);

void SetTypeIcon(PokemonSummaryScreen *summaryScreen, u8 spriteIndex, u8 param2, u8 type);

void GetMoveTypeIconPos(PokemonSummaryScreen *summaryScreen, u8 *moveIndex, s16 *outX, s16 *outY);

void PokemonSummaryScreen_SwapMoveTypeIcons(PokemonSummaryScreen *summaryScreen, u8 moveIndex1, u8 moveIndex2);

void PokemonSummaryScreen_UpdateMoveCategoryIcon(PokemonSummaryScreen *summaryScreen, u32 move);

void PokemonSummaryScreen_UpdateMoveSelectorPos(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_SetMoveSelector2Pos(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_InitSheenSprites(PokemonSummaryScreen *summaryScreen)
{
    summaryScreen->sheenState = 0;
    summaryScreen->sheenCount = 0;
    summaryScreen->sheenPos = 0;

    if (summaryScreen->monData.sheen == 0) {
        summaryScreen->sheenMax = 0;
    } else if (summaryScreen->monData.sheen == MAX_POKEMON_SHEEN) {
        summaryScreen->sheenMax = MAX_SHEEN_SPRITES;
    } else {
        summaryScreen->sheenMax = (((MAX_SHEEN_SPRITES << 8) / MAX_POKEMON_SHEEN) * summaryScreen->monData.sheen) >> 8;
    }

    for (u32 spriteIndex = SUMMARY_SHEEN_SPRITES_START; spriteIndex <= SUMMARY_SHEEN_SPRITES_END; spriteIndex++) {
        Sprite_SetDrawFlag(summaryScreen->sprites[spriteIndex], FALSE);
        Sprite_SetAnimFrame(summaryScreen->sprites[spriteIndex], 0);
    }
}

void PokemonSummaryScreen_DrawSheenSprites(PokemonSummaryScreen *summaryScreen)
{
    if (summaryScreen->page != SUMMARY_PAGE_CONDITION) {
        return;
    }

    if (summaryScreen->sheenMax == 0) {
        return;
    }

    u32 i;

    switch (summaryScreen->sheenState) {
    case 0:
        summaryScreen->sheenCount++;

        if (summaryScreen->sheenCount == 8) {
            summaryScreen->sheenState = 1;
            summaryScreen->sheenCount = 0;
            summaryScreen->sheenPos = 0;
        }
        break;
    case 1:
        if (summaryScreen->sheenCount == 0) {
            Sprite_SetDrawFlag(summaryScreen->sprites[SUMMARY_SHEEN_SPRITES_START + summaryScreen->sheenPos], TRUE);
            Sprite_SetAnimFrame(summaryScreen->sprites[SUMMARY_SHEEN_SPRITES_START + summaryScreen->sheenPos], FALSE);
            Sprite_SetAnim(summaryScreen->sprites[SUMMARY_SHEEN_SPRITES_START + summaryScreen->sheenPos], FALSE);

            summaryScreen->sheenPos++;

            if (summaryScreen->sheenPos == summaryScreen->sheenMax) {
                summaryScreen->sheenState = 2;
                break;
            }
        }

        summaryScreen->sheenCount = (summaryScreen->sheenCount + 1) % 10;
        break;
    case 2:
        if (Sprite_GetDrawFlag(summaryScreen->sprites[SUMMARY_SHEEN_SPRITES_START + summaryScreen->sheenMax - 1]) == FALSE) {
            summaryScreen->sheenCount = 0;
            summaryScreen->sheenState = 3;
            break;
        }
        break;
    case 3:
        summaryScreen->sheenCount++;

        if (summaryScreen->sheenCount == 32) {
            for (i = SUMMARY_SHEEN_SPRITES_START; i < SUMMARY_SHEEN_SPRITES_START + summaryScreen->sheenMax; i++) {
                Sprite_SetDrawFlag(summaryScreen->sprites[i], TRUE);
                Sprite_SetAnimFrame(summaryScreen->sprites[i], FALSE);
                Sprite_SetAnim(summaryScreen->sprites[i], FALSE);
            }

            summaryScreen->sheenCount = 0;
            summaryScreen->sheenState = 4;
        }
        break;
    case 4:
        summaryScreen->sheenCount++;

        if (summaryScreen->sheenCount == 32) {
            summaryScreen->sheenState = 0;
            summaryScreen->sheenCount = 0;
            summaryScreen->sheenPos = 0;
        }
        break;
    }

    for (i = SUMMARY_SHEEN_SPRITES_START; i < SUMMARY_SHEEN_SPRITES_START + summaryScreen->sheenMax; i++) {
        if (Sprite_GetDrawFlag(summaryScreen->sprites[i]) == FALSE) {
            continue;
        }

        Sprite_UpdateAnim(summaryScreen->sprites[i], FX32_ONE);

        if (Sprite_GetAnimFrame(summaryScreen->sprites[i]) == 6) {
            Sprite_SetDrawFlag(summaryScreen->sprites[i], FALSE);
        }
    }
}

void PokemonSummaryScreen_UpdateMiscMonDataSprites(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_InitButtonTapAnim(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_HideButtonTapCircle(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_UpdateConditionArrowSprites(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_UpdateAButtonSprite(PokemonSummaryScreen *summaryScreen, Window *window);

void PokemonSummaryScreen_SetMonIcon(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_ShowMonIcon(PokemonSummaryScreen *summaryScreen);

s16 CalcContestStatDotPos(u32 statValue, s16 max, s16 min);

void PokemonSummaryScreen_DrawContestStatDots(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_HideContestStatDots(PokemonSummaryScreen *summaryScreen);

void SetRibbonSpriteGfx(PokemonSummaryScreen *summaryScreen, u8 ribbonID, u8 ribbonIndex);

void PokemonSummaryScreen_UpdateRibbonSprites(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_UpdateShownRibbonRows(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_UpdateRibbonCursorPos(PokemonSummaryScreen *summaryScreen);

void PokemonSummaryScreen_UpdateRibbonFlashAnim(PokemonSummaryScreen *summaryScreen);

extern const s16 sConditionFlashCoordBounds[][FLASH_BOUNDS_MAX];

void PokemonSummaryScreen_UpdateConditionFlashSprites(PokemonSummaryScreen *summaryScreen, BOOL showFlashes);

void DrawConditionFlash(Sprite *sprite, u32 statValue, u32 highestValue, const s16 *bounds);

void PokemonSummaryScreen_UpdateConditionFlashAnim(PokemonSummaryScreen *summaryScreen);
