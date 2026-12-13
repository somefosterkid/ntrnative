#include "pch/global_pch.h"
#define Item_IsMail ItemIdIsMail
#define MessageLoader_GetString ReadMsgDataIntoString
#define Party_GetPokemonBySlotIndex Party_GetMonByIndex
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_SetItemName BufferItemName
#define StringTemplate_SetItemNameWithArticle BufferItemNameWithIndefArticle
#define StringTemplate_SetNickname BufferBoxMonNickname
#define Window_DrawMessageBoxWithScrollCursor DrawFrameAndWindow2
#define Window_FillTilemap FillWindowPixelBuffer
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

void PartyMenu_SetupFormChangeAnim(PartyMenuApplicationDP *application);
void PartyMenu_SetItemUseCallback(PartyMenuApplicationDP *application);
enum PartyMenuState PartyMenuCB_PrintThenWaitABPress(PartyMenuApplicationDP *application);
void PartyMenu_MoveSelection_Display(PartyMenuApplicationDP *application, u8 restore);
void PartyMenu_ResetCursor(PartyMenuApplicationDP *application);
void PartyMenu_PrintMemberCurrentHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_ClearMemberHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberHealthbar(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintShortMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);
void PartyMenu_AddLongMessagePrinter(PartyMenuApplicationDP *application);
void PartyMenu_DrawYesNoChoice(PartyMenuApplicationDP *application);
void PartyMenu_DrawMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, u16 item);
int PartyMenu_UseHPTransferFieldMove(PartyMenuApplicationDP *application);
u8 HandleSpecialInput(PartyMenuApplicationDP *application);
int ApplyItemEffectOnPokemon(PartyMenuApplicationDP *application);
u8 CheckItemUsageValidity(PartyMenuApplicationDP *application);
int ProcessItemApplication(PartyMenuApplicationDP *application);
void UpdatePokemonWithItem(PartyMenuApplicationDP *application, Pokemon *param1);
int PartyMenu_ConfirmItemUpdate(PartyMenuApplicationDP *application);
int PartyMenu_ShowItemSwapConfirmation(PartyMenuApplicationDP *application);
int ProcessPokemonItemSwap(PartyMenuApplicationDP *application);
int ResetWindowOnInput(PartyMenuApplicationDP *application);
u8 CheckCanUseHPTransferFieldMove(PartyMenuApplicationDP *application);
BOOL PartyMenu_HPTransferUpdateHP(PartyMenuApplicationDP *application, u8 param1, s8 param2);
int PartyMenu_UseHPTransferFieldMove(PartyMenuApplicationDP *application);
u8 CheckCanUseHPTransferFieldMove(PartyMenuApplicationDP *application);
BOOL PartyMenu_HPTransferUpdateHP(PartyMenuApplicationDP *application, u8 slot, s8 hpAmount);
u8 HandleSpecialInput(PartyMenuApplicationDP *application);
int ApplyItemEffectOnPokemon(PartyMenuApplicationDP *app);
u8 CheckItemUsageValidity(PartyMenuApplicationDP *application);
int ProcessItemApplication(PartyMenuApplicationDP *application);
void UpdatePokemonWithItem(PartyMenuApplicationDP *application, Pokemon *mon);
void SwapPokemonItem(PartyMenuApplicationDP *application, Pokemon *mon, u32 oldItem, u32 newItem);
int PartyMenu_ConfirmItemUpdate(PartyMenuApplicationDP *application);
int PartyMenu_ShowItemSwapConfirmation(PartyMenuApplicationDP *application);
int ProcessPokemonItemSwap(PartyMenuApplicationDP *application);


int PartyMenu_UseHPTransferFieldMove(PartyMenuApplicationDP *application);

u8 CheckCanUseHPTransferFieldMove(PartyMenuApplicationDP *application);

BOOL PartyMenu_HPTransferUpdateHP(PartyMenuApplicationDP *application, u8 slot, s8 hpAmount);

u8 HandleSpecialInput(PartyMenuApplicationDP *application);

int ApplyItemEffectOnPokemon(PartyMenuApplicationDP *app);

u8 CheckItemUsageValidity(PartyMenuApplicationDP *application);

int ProcessItemApplication(PartyMenuApplicationDP *application)
{
    Pokemon *v0;
    Window *v1;
    int v2; // D/P: no Griseous Orb checks; left unset if CheckItemUsageValidity returns another value

    v0 = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
    v1 = &application->windows[34];

    switch (CheckItemUsageValidity(application)) {
    case 0:
        if (Item_IsMail(application->partyMenu->usedItemID) == TRUE) {
            application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_WRITE_MAIL;
            return PARTY_MENU_STATE_FADE_OUT_DP;
        }

        UpdatePokemonWithItem(application, v0);

        MessageLoader_GetString(application->messageLoader, PartyMenu_Text_MonWasGivenItem, application->tmpFormat);
        StringTemplate_SetNickname(application->template, 0, Pokemon_GetBoxPokemon(v0));
        StringTemplate_SetItemName(application->template, 1, application->partyMenu->usedItemID);
        StringTemplate_Format(application->template, application->tmpString, application->tmpFormat);
        v2 = PARTY_MENU_STATE_CONFIRM_ITEM_UPDATE_DP;
        break;
    case 1:
        MessageLoader_GetString(application->messageLoader, PartyMenu_Text_MonAlreadyHoldingItemsSwitchItems, application->tmpFormat);
        StringTemplate_SetNickname(application->template, 0, Pokemon_GetBoxPokemon(v0));
        StringTemplate_SetItemNameWithArticle(application->template, 1, application->partyMembers[application->currPartySlot].heldItem);
        StringTemplate_Format(application->template, application->tmpString, application->tmpFormat);
        v2 = PARTY_MENU_STATE_SHOW_ITEM_SWAP_CONFIRMATION_DP;
        break;
    case 2:
        MessageLoader_GetString(application->messageLoader, PartyMenu_Text_MustRemoveMail, application->tmpString);
        v2 = PARTY_MENU_STATE_CONFIRM_ITEM_UPDATE_DP;
        break;
    }

    Window_DrawMessageBoxWithScrollCursor(v1, 1, 1 + 9, 15);
    Window_FillTilemap(v1, 15);
    PartyMenu_AddLongMessagePrinter(application);

    return v2;
}

void UpdatePokemonWithItem(PartyMenuApplicationDP *application, Pokemon *mon);

void SwapPokemonItem(PartyMenuApplicationDP *application, Pokemon *mon, u32 oldItem, u32 newItem);

int PartyMenu_ConfirmItemUpdate(PartyMenuApplicationDP *application);

int PartyMenu_ShowItemSwapConfirmation(PartyMenuApplicationDP *application);

int ProcessPokemonItemSwap(PartyMenuApplicationDP *application);
