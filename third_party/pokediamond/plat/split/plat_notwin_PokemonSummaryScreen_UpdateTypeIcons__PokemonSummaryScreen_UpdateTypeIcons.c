#include "pch/global_pch.h"
#define MoveTable_LoadParam GetWazaAttr
/* PokemonSummaryScreen_UpdateTypeIcons: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (platauto), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "constants/moves.h"
#include "generated/move_attributes.h"
#include "generated/moves.h"
#include "inlines.h"
#include "move_table.h"
#include "sprite.h"
#include "sprite_system.h"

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
#define INFO_SOLO_MON_TYPE_ICON_X 216
#define INFO_MON_TYPE_ICON_1_X    199
#define INFO_MON_TYPE_ICON_2_X    233
#define INFO_MON_TYPE_ICON_Y      80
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
void SetTypeIcon(PokemonSummaryScreen *summaryScreen, u8 spriteIndex, u8 param2, u8 type);
void SetMonAndTypeIcons(PokemonSummaryScreen *summaryScreen);
void DrawConditionFlash(Sprite *sprite, u32 statValue, u32 highestValue, const s16 *bounds);

void PokemonSummaryScreen_UpdateTypeIcons(PokemonSummaryScreen *summaryScreen)
{
    u16 i;
    for (i = SUMMARY_SPRITE_MON_TYPE_ICON_1; i <= SUMMARY_SPRITE_MON_ICON; i++) {
        Sprite_SetDrawFlag2(summaryScreen->sprites[i], FALSE);
    }

    switch (summaryScreen->page) {
    case SUMMARY_PAGE_INFO:
        Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_1], TRUE);

        if (summaryScreen->monData.type1 == summaryScreen->monData.type2) {
            Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_1], INFO_SOLO_MON_TYPE_ICON_X, INFO_MON_TYPE_ICON_Y);
        } else {
            Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_1], INFO_MON_TYPE_ICON_1_X, INFO_MON_TYPE_ICON_Y);
            Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_2], TRUE);
            Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_2], INFO_MON_TYPE_ICON_2_X, INFO_MON_TYPE_ICON_Y);
        }
        break;
    case SUMMARY_PAGE_BATTLE_MOVES:
        for (i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (summaryScreen->monData.moves[i] == MOVE_NONE) {
                continue;
            }

            SetTypeIcon(summaryScreen, SUMMARY_MOVE_TYPE_ICON_SPRITE_START + i, 5 + i, MoveTable_LoadParam(summaryScreen->monData.moves[i], MOVEATTRIBUTE_TYPE));
            Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_MOVE_TYPE_ICON_SPRITE_START + i], TRUE);
            Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_MOVE_TYPE_ICON_SPRITE_START + i], MOVE_TYPE_ICON_X, MOVE_TYPE_ICON_BASE_Y + i * PIXELS_BETWEEN_MOVES);
        }

        if (summaryScreen->data->move != MOVE_NONE) {
            SetTypeIcon(summaryScreen, SUMMARY_SPRITE_MOVE_TYPE_ICON_5, 5 + 4, MoveTable_LoadParam(summaryScreen->data->move, MOVEATTRIBUTE_TYPE));
            Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_MOVE_TYPE_ICON_5], TRUE);
            Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MOVE_TYPE_ICON_5], MOVE_TYPE_ICON_X, MOVE_TYPE_ICON_BASE_Y + LEARNED_MOVES_MAX * PIXELS_BETWEEN_MOVES);
        }

        Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_1], MOVES_MON_TYPE_ICON_1_X, MOVES_MON_TYPE_ICON_Y);
        Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_2], MOVES_MON_TYPE_ICON_2_X, MOVES_MON_TYPE_ICON_Y);
        Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MOVE_CATEGORY_ICON], MOVE_CATEGORY_ICON_X, MOVE_CATEGORY_ICON_Y);
        break;
    case SUMMARY_PAGE_CONTEST_MOVES:
        for (i = 0; i < LEARNED_MOVES_MAX; i++) {
            if (summaryScreen->monData.moves[i] == MOVE_NONE) {
                continue;
            }

            SetTypeIcon(summaryScreen, SUMMARY_MOVE_TYPE_ICON_SPRITE_START + i, 5 + i, MoveTable_LoadParam(summaryScreen->monData.moves[i], MOVEATTRIBUTE_CONTEST_TYPE) + 18);
            Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_MOVE_TYPE_ICON_SPRITE_START + i], 1);
            Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_MOVE_TYPE_ICON_SPRITE_START + i], MOVE_TYPE_ICON_X, MOVE_TYPE_ICON_BASE_Y + i * PIXELS_BETWEEN_MOVES);
        }

        if (summaryScreen->data->move != MOVE_NONE) {
            SetTypeIcon(summaryScreen, SUMMARY_SPRITE_MOVE_TYPE_ICON_5, 5 + 4, MoveTable_LoadParam(summaryScreen->data->move, MOVEATTRIBUTE_CONTEST_TYPE) + 18);
            Sprite_SetDrawFlag2(summaryScreen->sprites[SUMMARY_SPRITE_MOVE_TYPE_ICON_5], 1);
            Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MOVE_TYPE_ICON_5], MOVE_TYPE_ICON_X, MOVE_TYPE_ICON_BASE_Y + LEARNED_MOVES_MAX * PIXELS_BETWEEN_MOVES);
        }

        Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_1], MOVES_MON_TYPE_ICON_1_X, MOVES_MON_TYPE_ICON_Y);
        Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MON_TYPE_ICON_2], MOVES_MON_TYPE_ICON_2_X, MOVES_MON_TYPE_ICON_Y);
        Sprite_SetPositionXY(summaryScreen->sprites[SUMMARY_SPRITE_MOVE_CATEGORY_ICON], MOVE_CATEGORY_ICON_X, MOVE_CATEGORY_ICON_Y);
        break;
    }
}
