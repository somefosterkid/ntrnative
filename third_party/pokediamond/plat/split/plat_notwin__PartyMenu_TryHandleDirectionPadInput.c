#include "pch/global_pch.h"
#define Bg_ScheduleTilemapTransfer ScheduleBgTilemapBufferTransfer
#define Sound_PlayEffect PlaySE
#define Sprite_SetAnim sub_02020130
#define Unk_020F1BD4 UNK_020F9468
#define sub_0207FBE0 sub_02070CDC
#define sub_0207FC30 sub_02070D2C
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

u8 PartyMenu_GetMemberPanelAnim(u8 menuType, u8 slot);
u8 GetFieldMoveIndex(u16 moveID);
void PartyMenu_SetKnownFieldMove(PartyMenuApplicationDP *application, u16 move, u8 menuEntry);
u8 PartyMenu_HandleInput(PartyMenuApplicationDP *application);
void InitAnimAndPaletteForSlot(PartyMenuApplicationDP *application, u8 slot, u8 isSelected);
void DrawMemberTouchScreenButton(PartyMenuApplicationDP *application, u8 slot, u8 anim);
u8 PartyMenu_TryHandleDirectionPadInput(PartyMenuApplicationDP *application);
u8 sub_0207FBE0(PartyMenuApplicationDP *application, u8 *param1, u8 *param2, u8 param3);
u8 sub_0207FC30(PartyMenuApplicationDP *application, u8 *param1, u8 *param2, const u8 *param3);
void sub_0207FFC8(PartyMenuApplicationDP *application);
u8 GetContextMenuEntriesForPartyMon(PartyMenuApplicationDP *application, u8 *buf);
u8 PartyMenu_TryHandleDirectionPadInput(PartyMenuApplicationDP *application);
u8 PartyMenu_HandleInput(PartyMenuApplicationDP *application);
u8 GetContextMenuEntriesForPartyMon(PartyMenuApplicationDP *application, u8 *menuEntriesBuffer);

extern const u8 Unk_020F1BD4[4][6];

u8 PartyMenu_TryHandleDirectionPadInput(PartyMenuApplicationDP *application)
{
    u8 v0;
    u8 v1;
    u8 v2, v3;

    v1 = GRID_MENU_CURSOR_POSITION_DIRECTION_NONE;

    if (JOY_REPEAT(PAD_KEY_UP)) {
        v1 = GRID_MENU_CURSOR_POSITION_DIRECTION_UP;
    } else if (JOY_REPEAT(PAD_KEY_DOWN)) {
        v1 = GRID_MENU_CURSOR_POSITION_DIRECTION_DOWN;
    } else if (JOY_REPEAT(PAD_KEY_LEFT)) {
        v1 = GRID_MENU_CURSOR_POSITION_DIRECTION_LEFT;
    } else if (JOY_REPEAT(PAD_KEY_RIGHT)) {
        v1 = GRID_MENU_CURSOR_POSITION_DIRECTION_RIGHT;
    }

    if (v1 == GRID_MENU_CURSOR_POSITION_DIRECTION_NONE) {
        return FALSE;
    }

    v0 = application->currPartySlot;

    if (v0 == 6) {
        if (v1 == GRID_MENU_CURSOR_POSITION_DIRECTION_UP) {
            v0 = sub_0207FC30(application, &v2, &v3, Unk_020F1BD4[2 + (application->prevPartySlot & 1)]);
        } else {
            v0 = sub_0207FBE0(application, &v2, &v3, v1);
        }
    } else if (v0 == 7) {
        if (application->partyMenu->mode != PARTY_MENU_MODE_SELECT_CONFIRM
            && application->partyMenu->mode != PARTY_MENU_MODE_BATTLE_TOWER
            && v1 == 0) {
            v0 = sub_0207FC30(application, &v2, &v3, Unk_020F1BD4[2 + (application->prevPartySlot & 1)]);
        } else if (v1 == 1) {
            v0 = sub_0207FC30(application, &v2, &v3, Unk_020F1BD4[(application->prevPartySlot & 1)]);
        } else {
            v0 = sub_0207FBE0(application, &v2, &v3, v1);
        }
    } else {
        v0 = sub_0207FBE0(application, &v2, &v3, v1);
    }

    if ((v0 != application->currPartySlot) && (v0 != 0xff)) {
        if ((v0 == 6) || (v0 == 7)) {
            Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], FALSE);
        } else {
            Sprite_SetAnim(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], PartyMenu_GetMemberPanelAnim(application->partyMenu->type, v0));
            Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], TRUE);
            Sprite_SetPositionXY(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], v2, v3);
        }

        {
            u8 v4 = application->currPartySlot;
            application->currPartySlot = v0;

            InitAnimAndPaletteForSlot(application, v4, FALSE);
            InitAnimAndPaletteForSlot(application, application->currPartySlot, TRUE);
            Sound_PlayEffect(SE_CONFIRM_sseq_3);

            if (v4 < 6) {
                DrawMemberTouchScreenButton(application, v4, 0);
                Bg_ScheduleTilemapTransfer(application->bgConfig, 4);
            }

            if ((v4 != 6) && (v4 != 7)) {
                application->prevPartySlot = v4;
            }
        }

        return TRUE;
    }

    return FALSE;
}

u8 PartyMenu_HandleInput(PartyMenuApplicationDP *application);

u8 GetContextMenuEntriesForPartyMon(PartyMenuApplicationDP *application, u8 *menuEntriesBuffer);
