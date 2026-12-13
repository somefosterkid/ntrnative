#include "pch/global_pch.h"
#define Bg_ClearTilemap BgClearTilemapBufferAndCommit
#define Bg_ClearTilesRange BG_ClearCharDataRange
#define Bg_InitFromTemplate InitBgFromTemplate
#define SetAllGraphicsModes SetBothScreensModesAndDisable
/* m10: D/P party menu functions with no Platinum twin (D/P PartyMenuApplication layout): Platinum text on the D/P struct */
#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"
#include "narc.h"

#include <nitro.h>
#include <string.h>
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/menu.h"
#include "constants/moves.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/items.h"
#include "generated/moves.h"
#include "generated/pokemon_contest_types.h"
#include "applications/party_menu/defs.h"
#include "applications/pokemon_summary_screen/main.h"
#include "field/field_system.h"
#include "bag.h"
#include "battle_regulation.h"
#include "battle_regulation_validation.h"
#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "g3d_pipeline.h"
#include "game_options.h"
#include "game_overlay.h"
#include "graphics.h"
#include "grid_menu_cursor_position.h"
#include "gx_layers.h"
#include "heap.h"
#include "height_weight_data.h"
#include "item.h"
#include "item_use_pokemon.h"
#include "journal.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "tv_segment.h"
#include "unk_0206B9D8.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"
#include "res/graphics/party_menu/party_menu_graphics.naix"
#include "res/text/bank/party_menu.h"

#define MON_BALL_BUTTON_TOP_ROW_TOP_BOUND       24
#define MON_BALL_BUTTON_TOP_ROW_BOTTOM_BOUND    63
#define MON_BALL_BUTTON_MIDDLE_ROW_TOP_BOUND    80
#define MON_BALL_BUTTON_MIDDLE_ROW_BOTTOM_BOUND 119
#define MON_BALL_BUTTON_BOTTOM_ROW_TOP_BOUND    136
#define MON_BALL_BUTTON_BOTTOM_ROW_BOTTOM_BOUND 175
#define MON_BALL_BUTTON_LEFT_COL_LEFT_BOUND   8
#define MON_BALL_BUTTON_LEFT_COL_RIGHT_BOUND  47
#define MON_BALL_BUTTON_RIGHT_COL_LEFT_BOUND  208
#define MON_BALL_BUTTON_RIGHT_COL_RIGHT_BOUND 247
#define TOUCH_BUTTON_TILE_WIDTH  5
#define TOUCH_BUTTON_TILE_HEIGHT 5
enum PartyMenuCursorPosition {
    POS_MEMBER_0 = 0,
    POS_MEMBER_1,
    POS_MEMBER_2,
    POS_MEMBER_3,
    POS_MEMBER_4,
    POS_MEMBER_5,
    POS_CONFIRM,
    POS_CANCEL,
};
enum FieldMoveTransferHPTarget {
    HP_TRANSFER_VALID_TARGET,
    HP_TRANSFER_INVALID_TARGET,
    HP_TRANSFER_EGG_TARGET
};
enum PartyMenuInput {
    PARTY_MENU_INPUT_CONFIRM,
    PARTY_MENU_INPUT_DIRECTION_PAD,
    PARTY_MENU_INPUT_TOUCH_SCREEN,
    PARTY_MENU_INPUT_CANCEL,
    PARTY_MENU_INPUT_4,
    PARTY_MENU_INPUT_NONE
};
#define PARTY_MENU_SELECTION_INELIGIBLE 0
#define PARTY_MENU_SELECTION_ELIGIBLE   1
#define PARTY_MENU_SELECTION_ENTERED    2
#define TEACH_MOVE_RESULT_CANNOT_LEARN      ((u8)-1)
#define TEACH_MOVE_RESULT_MUST_FORGET_FIRST ((u8)-2)
#define TEACH_MOVE_RESULT_ALREADY_LEARNED   ((u8)-3)
#define PRINT_MESSAGE_PRELOADED -1

void InitBgMainLayer0(BgConfig *bgConfig);


// D/P: Platinum's InitBgs with main layer 0 inlined; the templates stay asm .rodata
extern const GraphicsModes UNK_020F9458;
extern const BgTemplate UNK_020F94D4; // main 0
extern const BgTemplate UNK_020F94F0; // main 1
extern const BgTemplate UNK_020F949C; // main 2
extern const BgTemplate UNK_020F9480; // main 3
extern const BgTemplate UNK_020F950C; // sub 0
extern const BgTemplate UNK_020F9528; // sub 1

void InitBgMainLayer0(BgConfig *bgConfig)
{
    GraphicsModes modes = UNK_020F9458;
    SetAllGraphicsModes(&modes);

    BgTemplate mainLayer0 = UNK_020F94D4;
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_0, &mainLayer0, 0);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_0);

    BgTemplate mainLayer1 = UNK_020F94F0;
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &mainLayer1, 0);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_1);

    BgTemplate mainLayer2 = UNK_020F949C;
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &mainLayer2, 0);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_2);

    BgTemplate mainLayer3 = UNK_020F9480;
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_3, &mainLayer3, 0);

    BgTemplate subLayer0 = UNK_020F950C;
    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_0, &subLayer0, 0);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_0);

    BgTemplate subLayer1 = UNK_020F9528;
    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_1, &subLayer1, 0);

    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_PARTY_MENU);
    Bg_ClearTilesRange(BG_LAYER_SUB_0, 32, 0, HEAP_ID_PARTY_MENU);
}
