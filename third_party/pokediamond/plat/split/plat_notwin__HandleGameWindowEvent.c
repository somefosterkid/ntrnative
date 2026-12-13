#include "pch/global_pch.h"
#define CheckDuplicateValues sub_0207174C
#define MessageLoader_GetNewString NewString_ReadMsgData
#define Sound_PlayEffect PlaySE
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_SetNumber BufferIntegerAsString
#define String_Free String_Delete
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

void PartyMenu_ResetCursor(PartyMenuApplicationDP *application);
void PartyMenu_PrepareSwitch(PartyMenuApplicationDP *application);
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);
int HandleGameWindowEvent(PartyMenuApplicationDP *application);
u8 SelectSwitchSlot(PartyMenuApplicationDP *application);
u8 CheckDuplicateValues(PartyMenuApplicationDP *application);
u8 CheckUniqueValues(PartyMenuApplicationDP *application);
u8 CheckEqualityInArray(PartyMenuApplicationDP *application);
u8 SelectSwitchSlot(PartyMenuApplicationDP *application);
int HandleGameWindowEvent(PartyMenuApplicationDP *application);


u8 PartyMenu_HandleNavigationAndTouchScreen(PartyMenuApplicationDP *application);

u8 SelectSwitchSlot(PartyMenuApplicationDP *application);

int HandleGameWindowEvent(PartyMenuApplicationDP *application)
{
    u8 v0;

    for (v0 = 0; v0 < application->partyMenu->minSelectionSlots; v0++) {
        if (application->partyMenu->selectionOrder[v0] == 0) {
            switch (application->partyMenu->maxSelectionSlots) {
            case 2:
                PartyMenu_PrintLongMessage(application, PartyMenu_Text_TwoMonAreNeeded, TRUE);
                break;
            case 3:
                PartyMenu_PrintLongMessage(application, PartyMenu_Text_ThreeMonAreNeeded, TRUE);
                break;
            case 4:
                PartyMenu_PrintLongMessage(application, PartyMenu_Text_FourMonAreNeeded, TRUE);
                break;
            case 5:
                PartyMenu_PrintLongMessage(application, PartyMenu_Text_FiveMonAreNeeded, TRUE);
                break;
            case 6:
                PartyMenu_PrintLongMessage(application, PartyMenu_Text_SixMonAreNeeded, TRUE);
                break;
            default:
                PartyMenu_PrintLongMessage(application, PartyMenu_Text_ChooseAPokemon, TRUE);
                break;
            }

            application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_CHOOSE_MONS_DP;
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
        }
    }

    if (application->partyMenu->battleRegulation != NULL) {
        switch (BattleRegulation_ValidatePartySelection(application->partyMenu->battleRegulation, application->partyMenu->party, application->heightWeight, application->partyMenu->selectionOrder)) {
        case BATTLE_REGULATION_VALIDATION_RESULT_SUCCESS:
            break;

        case BATTLE_REGULATION_VALIDATION_RESULT_TOTAL_LEVEL_EXCEEDED: {
            String *v1;
            int v2;

            v1 = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_TotalPartyLevelOverLimit);
            v2 = BattleRegulation_GetRuleValue(application->partyMenu->battleRegulation, BATTLE_REGULATION_RULE_MAX_TOTAL_LEVEL);

            StringTemplate_SetNumber(application->template, 0, v2, 3, 0, 1);
            StringTemplate_Format(application->template, application->tmpString, v1);
            String_Free(v1);
        }
            PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, TRUE);
            application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_CHOOSE_MONS_DP;
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
        case BATTLE_REGULATION_VALIDATION_RESULT_DUPLICATE_SPECIES:
            PartyMenu_PrintLongMessage(application, PartyMenu_Text_IdenticalMonNotPermitted, TRUE);
            application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_CHOOSE_MONS_DP;
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
        case BATTLE_REGULATION_VALIDATION_RESULT_DUPLICATE_ITEMS:
            PartyMenu_PrintLongMessage(application, PartyMenu_Text_SomeMonHoldingIdenticalItems, TRUE);
            application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_CHOOSE_MONS_DP;
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
        }
    }

    if (application->partyMenu->mode == PARTY_MENU_MODE_BATTLE_TOWER) {
        switch (CheckDuplicateValues(application)) {
        case 0:
            break;
        case 1:
            PartyMenu_PrintLongMessage(application, PartyMenu_Text_IdenticalMonNotPermitted, TRUE);
            application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_CHOOSE_MONS_DP;
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
        case 2:
            PartyMenu_PrintLongMessage(application, PartyMenu_Text_SomeMonHoldingIdenticalItems, TRUE);
            application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_CHOOSE_MONS_DP;
            Sound_PlayEffect(SEQ_SE_DP_CUSTOM06_sseq);
            return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
        }
    }

    application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
    Sound_PlayEffect(SE_CONFIRM_sseq_3);
    return PARTY_MENU_STATE_FADE_OUT_DP;
}
