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
void PartyMenu_DrawMemberHeldItem(PartyMenuApplicationDP *application, u8 slot, u16 item);
void PartyMenu_AddLongMessagePrinter(PartyMenuApplicationDP *application);

#define WIN_CONTEXT_WINDOW_BASE_TILE 576

void PartyMenu_DrawLevelUpStatIncreases(PartyMenuApplicationDP *application)
{
    Pokemon *mon = Party_GetPokemonBySlotIndex(application->partyMenu->party, application->currPartySlot);
    u16 stats[STAT_MAX] = {
        Pokemon_GetValue(mon, MON_DATA_MAX_HP, NULL),
        Pokemon_GetValue(mon, MON_DATA_ATK, NULL),
        Pokemon_GetValue(mon, MON_DATA_DEF, NULL),
        Pokemon_GetValue(mon, MON_DATA_SP_ATK, NULL),
        Pokemon_GetValue(mon, MON_DATA_SP_DEF, NULL),
        Pokemon_GetValue(mon, MON_DATA_SPEED, NULL),
    };

    Window_Add(application->bgConfig, &application->menuWindows[0], BG_LAYER_MAIN_0, 1, 1, 14, 12, 0, WIN_CONTEXT_WINDOW_BASE_TILE);
    Window_DrawStandardFrame(&application->menuWindows[0], TRUE, 1, 14);
    Window_FillTilemap(&application->menuWindows[0], 15);

    for (u32 stat = 0; stat < STAT_MAX; stat++) {
        String *string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_LevelUpMaxHP + stat);
        Text_AddPrinterWithParams(&application->menuWindows[0], FONT_SYSTEM, string, 0, MAX_LETTER_HEIGHT * stat, TEXT_SPEED_NO_TRANSFER, NULL);
        String_Free(string);

        string = MessageLoader_GetNewString(application->messageLoader, PartyMenu_Text_LevelUpStatIncrease);
        StringTemplate_SetNumber(application->template, 0, stats[stat] - application->monStats[stat], 2, PADDING_MODE_NONE, CHARSET_MODE_EN);
        StringTemplate_Format(application->template, application->tmpString, string);
        String_Free(string);

        u32 justified = 13 * 8 - Font_CalcStringWidth(FONT_SYSTEM, application->tmpString, 0);
        Text_AddPrinterWithParams(
            &application->menuWindows[0],
            FONT_SYSTEM,
            application->tmpString,
            justified,
            16 * stat,
            TEXT_SPEED_NO_TRANSFER,
            NULL);
        application->monStats[stat] = stats[stat];
    }

    Window_ScheduleCopyToVRAM(&application->menuWindows[0]);
}

void PartyMenu_SelectItemTake(PartyMenuApplicationDP *application, int *partyMenuState);

enum PartyMenuStateDP PartyMenu_StartFieldMoveHPTransfer(PartyMenuApplicationDP *application);
