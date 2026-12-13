#include "pch/global_pch.h"
#define Party_GetCurrentCount Party_GetCount
#define Party_GetPokemonBySlotIndex Party_GetMonByIndex
#define Pokemon_GetGender GetMonGender
#define Pokemon_GetValue GetMonData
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
#include "constants/dp_mon_data.h"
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

u8 PartyMenu_LoadMember(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_SetMemberName(PartyMenuApplicationDP *application, Pokemon *mon, u32 slot);
void PartyMenu_PrintButtonText(PartyMenuApplicationDP *application, u8 flags);
PartyMenuApplicationDP *NewPartyMenuApplication(ApplicationManager *appMan);
void SetupRequestedMode(PartyMenuApplicationDP *application);
void CheckCancellableMode(PartyMenuApplicationDP *application);
void CheckContestEligibility(PartyMenuApplicationDP *application, Pokemon *mon, u8 slot);
u32 CountEarnedRibbonsForContestType(Pokemon *mon, u8 contestType);
PartyMenuApplicationDP *NewPartyMenuApplication(ApplicationManager *appMan);
void CheckCancellableMode(PartyMenuApplicationDP *application);
void SetupRequestedMode(PartyMenuApplicationDP *application);
void CheckContestEligibility(PartyMenuApplicationDP *application, Pokemon *mon, u8 slot);
u32 CountEarnedRibbonsForContestType(Pokemon *mon, u8 contestType);

extern const GridMenuCursorPosition sCursorPosTable_Basic[];
extern const GridMenuCursorPosition sCursorPosTable_MultiBattle[];
extern const GridMenuCursorPosition sCursorPosTable_SelectOrder[];
extern const GridMenuCursorPosition sCursorPosTable_SelectEgg[];

PartyMenuApplicationDP *NewPartyMenuApplication(ApplicationManager *appMan);

void CheckCancellableMode(PartyMenuApplicationDP *application);

void SetupRequestedMode(PartyMenuApplicationDP *application);

u8 PartyMenu_LoadMember(PartyMenuApplicationDP *application, u8 slot)
{
    application->partyMembers[slot].isPresent = FALSE;
    if (Party_GetCurrentCount(application->partyMenu->party) <= slot) {
        return FALSE;
    }

    Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, slot);
    u16 species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
    if (species == SPECIES_NONE) {
        return FALSE;
    }

    PartyMenu_SetMemberName(application, mon, slot);

    application->partyMembers[slot].species = species;
    application->partyMembers[slot].curHP = Pokemon_GetValue(mon, DP_MON_DATA_HP, NULL);
    application->partyMembers[slot].maxHP = Pokemon_GetValue(mon, DP_MON_DATA_MAX_HP, NULL);
    application->partyMembers[slot].level = Pokemon_GetValue(mon, DP_MON_DATA_LEVEL, NULL);
    application->partyMembers[slot].heldItem = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
    application->partyMembers[slot].ballSeal = Pokemon_GetValue(mon, DP_MON_DATA_BALL_CAPSULE_ID, NULL);
    application->partyMembers[slot].isEgg = Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL);
    application->partyMembers[slot].form = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);

    if (Pokemon_GetValue(mon, DP_MON_DATA_NO_PRINT_GENDER, NULL) == TRUE) {
        application->partyMembers[slot].hideGenderMarker = FALSE;
    } else {
        application->partyMembers[slot].hideGenderMarker = TRUE;
    }

    application->partyMembers[slot].gender = Pokemon_GetGender(mon);
    application->partyMembers[slot].isPresent = TRUE;
    application->partyMembers[slot].statusIcon = (u8)PokemonSummaryScreen_StatusIconAnimIdx(mon);

    CheckContestEligibility(application, mon, slot);
    return TRUE;
}

void CheckContestEligibility(PartyMenuApplicationDP *application, Pokemon *mon, u8 slot);

u32 CountEarnedRibbonsForContestType(Pokemon *mon, u8 contestType);
