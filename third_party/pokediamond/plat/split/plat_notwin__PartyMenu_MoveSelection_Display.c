/* m10: D/P party menu functions with no Platinum twin (D/P PartyMenuApplication layout): Platinum text on the D/P struct */
#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"
#include "narc.h"

#include <nitro.h>
#include <string.h>
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "generated/items.h"
#include "applications/mail.h"
#include "applications/party_menu/defs.h"
#include "field/field_system.h"
#include "bag.h"
#include "bg_window.h"
#include "field_move_tasks.h"
#include "font.h"
#include "heap.h"
#include "menu.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "res/text/bank/party_menu.h"

void ListMenuItems_Delete(StringList *list);

#define MEMBER_PANEL_WIDTH  16
#define MEMBER_PANEL_HEIGHT 6
#define ScrollOut0(layer, buffer) Bg_CopyToTilemapRect(application->bgConfig, layer, x, y, MEMBER_PANEL_WIDTH - orderSwitch->scrollTicker, MEMBER_PANEL_HEIGHT, &buffer[slot], orderSwitch->scrollTicker, 0, MEMBER_PANEL_WIDTH, MEMBER_PANEL_HEIGHT);
#define ScrollOut1(layer, buffer) Bg_CopyToTilemapRect(application->bgConfig, layer, x + orderSwitch->scrollTicker, y, MEMBER_PANEL_WIDTH - orderSwitch->scrollTicker, MEMBER_PANEL_HEIGHT, &buffer[slot], 0, 0, MEMBER_PANEL_WIDTH, MEMBER_PANEL_HEIGHT);
#define SPRITE_DX 8
#define SwapSlotFields(field)                                                                                            \
    do {                                                                                                                 \
        s16 tmp = application->partyMembers[orderSwitch->slots[0]].field;                                                \
        application->partyMembers[orderSwitch->slots[0]].field = application->partyMembers[orderSwitch->slots[1]].field; \
        application->partyMembers[orderSwitch->slots[1]].field = tmp;                                                    \
    } while (0)
enum {
    ACTION_SWITCH = 0,
    ACTION_SUMMARY,
    ACTION_ITEM,
    ACTION_ITEM_GIVE,
    ACTION_ITEM_TAKE,
    ACTION_MAIL,
    ACTION_MAIL_READ,
    ACTION_MAIL_TAKE,
    ACTION_BALL_SEAL,
    ACTION_CANCEL,
    ACTION_CANCEL_2,
    ACTION_CHOOSE,
    ACTION_ELIGIBILITY,
    ACTION_CLEANUP,
    ACTION_SET_CAPSULE,
    ACTION_CLEANUP_2,
    ACTION_CUT,
    ACTION_FLY,
    ACTION_SURF,
    ACTION_STRENGTH,
    ACTION_DEFOG,
    ACTION_ROCK_SMASH,
    ACTION_WATERFALL,
    ACTION_ROCK_CLIMB,
    ACTION_FLASH,
    ACTION_TELEPORT,
    ACTION_DIG,
    ACTION_SWEET_SCENT,
    ACTION_CHATTER,
    ACTION_MILK_DRINK,
    ACTION_SOFTBOILED,
    ACTION_CANCEL_3,

    ACTION_MAX,
};
enum {
    SWITCHSTATE_SCROLL_OUT_SOUND = 0,
    SWITCHSTATE_SCROLL_OUT,
    SWITCHSTATE_SCROLL_IN_SOUND,
    SWITCHSTATE_SCROLL_IN,
    SWITCHSTATE_CLEANUP,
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

void PartyMenu_PrintMediumMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);
void PartyMenu_PrintShortMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);
void PartyMenu_PrintLongMessage(PartyMenuApplicationDP *application, u32 bankEntry, u8 drawBox);
void PartyMenu_ClearContextWindow(PartyMenuApplicationDP *application);
void PartyMenu_UpdateSlotPalette(PartyMenuApplicationDP *application, u8 slot);
u8 PartyMenu_GetMemberPanelAnim(u8 menuType, u8 slot);
u8 BufferLearnedMoveInSlot(PartyMenuApplicationDP *application, u8 moveSlot);
u16 GetCurrentMapLabel(PartyMenuApplicationDP *application);
void BufferUsedItemMessage(PartyMenuApplicationDP *application, u16 itemID, u32 offset);

void PartyMenu_MoveSelection_Display(PartyMenuApplicationDP *application, u8 restore)
{
    if (restore == FALSE) {
        PartyMenu_PrintMediumMessage(application, PartyMenu_Text_BoostPPOfWhichMove, TRUE);
    } else {
        PartyMenu_PrintMediumMessage(application, PartyMenu_Text_RestoreWhichMove, TRUE);
    }

    application->contextMenuChoices = StringList_New(LEARNED_MOVES_MAX, HEAP_ID_PARTY_MENU);

    u8 moveCount = BufferLearnedMoveInSlot(application, 0);
    moveCount += BufferLearnedMoveInSlot(application, 1);
    moveCount += BufferLearnedMoveInSlot(application, 2);
    moveCount += BufferLearnedMoveInSlot(application, 3);

    MenuTemplate menuTemplate;
    menuTemplate.choices = application->contextMenuChoices;
    menuTemplate.window = &application->windows[PARTY_MENU_WIN_MOVE_LIST];
    menuTemplate.fontID = FONT_SYSTEM;
    menuTemplate.xSize = 1;
    menuTemplate.ySize = 4;
    menuTemplate.lineSpacing = 0;
    menuTemplate.suppressCursor = FALSE;

    if (moveCount == LEARNED_MOVES_MAX) {
        menuTemplate.loopAround = TRUE;
    } else {
        menuTemplate.loopAround = FALSE;
    }

    Window_DrawStandardFrame(&application->windows[PARTY_MENU_WIN_MOVE_LIST], TRUE, 1, 14);
    application->contextMenu = Menu_NewAndCopyToVRAM(&menuTemplate, 8, 0, 0, HEAP_ID_PARTY_MENU, PAD_BUTTON_B);
}

int PartyMenu_MoveSelection_HandleInput(PartyMenuApplicationDP *application)
{
    u32 menuAction = Menu_ProcessInput(application->contextMenu);

    switch (menuAction) {
    case MENU_NOTHING_CHOSEN:
        break;

    case MENU_CANCEL:
        Window_EraseMessageBox(&application->windows[PARTY_MENU_WIN_MEDIUM_MESSAGE], TRUE);
        Window_EraseStandardFrame(&application->windows[PARTY_MENU_WIN_MOVE_LIST], TRUE);
        Menu_Free(application->contextMenu, NULL);
        ListMenuItems_Delete(application->contextMenuChoices);
        PartyMenu_PrintShortMessage(application, PartyMenu_Text_UseOnWhichMon, TRUE);
        return PARTY_MENU_STATE_USE_ITEM_DP;

    default:
        Window_EraseMessageBox(&application->windows[PARTY_MENU_WIN_MEDIUM_MESSAGE], TRUE);
        Window_EraseStandardFrame(&application->windows[PARTY_MENU_WIN_MOVE_LIST], TRUE);
        Menu_Free(application->contextMenu, NULL);
        ListMenuItems_Delete(application->contextMenuChoices);

        if (Party_ApplyItemEffectsToMember(application->partyMenu->party, application->partyMenu->usedItemID, application->currPartySlot, (u8)menuAction, GetCurrentMapLabel(application), HEAP_ID_PARTY_MENU) == TRUE) {
            Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
            BufferUsedItemMessage(application, application->partyMenu->usedItemID, Pokemon_GetValue(mon, MON_DATA_MOVE1 + menuAction, NULL));
            Bag_TryRemoveItem(application->partyMenu->bag, application->partyMenu->usedItemID, 1, HEAP_ID_PARTY_MENU);
            Sound_PlayEffect(SEQ_SE_DP_KAIFUKU_sseq);
        } else {
            MessageLoader_GetString(application->messageLoader, PartyMenu_Text_ItWontHaveAnyEffect, application->tmpString);
        }

        PartyMenu_PrintLongMessage(application, PRINT_MESSAGE_PRELOADED, TRUE);

        application->partyMenu->menuSelectionResult = PARTY_MENU_EXIT_CODE_DONE;
        application->stateAfterMessage = PARTY_MENU_STATE_WAIT_AB_PRESS_BEFORE_FADE_DP;

        return PARTY_MENU_STATE_SHOW_MESSAGE_THEN_NEXT_STATE_DP;
    }

    return PARTY_MENU_STATE_WAIT_MOVE_LIST_SELECTION_DP;
}
