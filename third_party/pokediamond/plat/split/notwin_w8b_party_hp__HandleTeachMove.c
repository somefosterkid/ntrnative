#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"

#include <nitro.h>
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/pokemon_data_params.h"
#include "struct_defs/pokemon.h"
#include "applications/party_menu/defs.h"
#include "bg_window.h"
#include "heap.h"
#include "journal.h"
#include "field/field_system.h"
#include "menu.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_template.h"
#include "sprite.h"
#include "system.h"
#include "text.h"
#include "res/text/bank/party_menu.h"

#define PRINT_MESSAGE_PRELOADED -1
enum PartyMenuInput {
    PARTY_MENU_INPUT_CONFIRM,
    PARTY_MENU_INPUT_DIRECTION_PAD,
    PARTY_MENU_INPUT_TOUCH_SCREEN,
    PARTY_MENU_INPUT_CANCEL,
    PARTY_MENU_INPUT_4,
    PARTY_MENU_INPUT_NONE
};

void PartyMenu_ResetCursor(PartyMenuApplicationDP *application);
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, int messageIndex, BOOL doAsync);
void PartyMenu_PrintShortMessage(PartyMenuApplicationDP *application, int messageIndex, BOOL doAsync);
u8 PartyMenu_HandleNavigationAndTouchScreen(PartyMenuApplicationDP *application);
void PartyMenu_ClearMemberHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintMemberCurrentHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberHealthbar(PartyMenuApplicationDP *application, u8 slot);
int PartyMenuCB_TeachMove(PartyMenuApplicationDP *application);
u8 CheckCanUseHPTransferFieldMove(PartyMenuApplicationDP *application);
BOOL PartyMenu_HPTransferUpdateHP(PartyMenuApplicationDP *application, u8 slot, s8 hpAmount);
int PartyMenu_UseHPTransferFieldMove(PartyMenuApplicationDP *application);
u8 HandleSpecialInput(PartyMenuApplicationDP *application);

enum FieldMoveTransferHPTarget {
    HP_TRANSFER_VALID_TARGET,
    HP_TRANSFER_INVALID_TARGET,
    HP_TRANSFER_EGG_TARGET
};

int PartyMenu_UseHPTransferFieldMove(PartyMenuApplicationDP *application);

u8 CheckCanUseHPTransferFieldMove(PartyMenuApplicationDP *application);

BOOL PartyMenu_HPTransferUpdateHP(PartyMenuApplicationDP *application, u8 slot, s8 hpAmount);

u8 HandleSpecialInput(PartyMenuApplicationDP *application);

int HandleTeachMove(PartyMenuApplicationDP *application)
{
    u8 input = HandleSpecialInput(application);

    if (input == PARTY_MENU_INPUT_CONFIRM || input == PARTY_MENU_INPUT_TOUCH_SCREEN) {
        Sprite_SetExplicitPalette2(application->sprites[PARTY_MENU_SPRITE_CURSOR_NORMAL], 1);

        if (application->partyMembers[application->currPartySlot].isEgg != TRUE) {
            return PartyMenuCB_TeachMove(application);
        } else {
            PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, TRUE);
            application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
            application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_BEFORE_FADE_DP;
            MessageLoader_GetString(application->messageLoader, PartyMenu_Text_ItWontHaveAnyEffect, application->tmpString);
            return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
        }
    } else if (input == PARTY_MENU_INPUT_CANCEL) {
        application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
        return PARTY_MENU_STATE_FADE_OUT_DP;
    }

    return PARTY_MENU_STATE_TEACH_MOVE_DP;
}
