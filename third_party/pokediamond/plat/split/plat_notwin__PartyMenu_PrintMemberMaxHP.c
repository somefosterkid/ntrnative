/* m10: D/P party menu functions with no Platinum twin (D/P PartyMenuApplication layout): Platinum text on the D/P struct */
#include "pch/global_pch.h"
#include "../notwin/party_menu_dp.h"

#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/genders.h"
#include "generated/species.h"
#include "applications/party_menu/defs.h"
#include "applications/pokemon_summary_screen/main.h"
#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "game_options.h"
#include "menu.h"
#include "message.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_stats.h"
#include "render_text.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "text.h"
#include "unk_0208C098.h"
#include "res/text/bank/party_menu.h"

#define EVO_COMMENT_ABLE   0
#define EVO_COMMENT_UNABLE 1
#define MOVE_COMMENT_ABLE    0
#define MOVE_COMMENT_UNABLE  1
#define MOVE_COMMENT_LEARNED 2
#define SELECTION_COMMENT_NOT_ENTERED 7
#define SELECTION_COMMENT_BANNED      8
#define WIN_SIZE(__midfix) (WIN_##__midfix##_W * WIN_##__midfix##_H)
#define WIN_NAME_MEMB_W        9
#define WIN_NAME_MEMB_H        2
#define WIN_LEVEL_MEMB_W       6
#define WIN_LEVEL_MEMB_MULTI_W 5
#define WIN_LEVEL_MEMB_H       2
#define WIN_HP_MEMB_W          8
#define WIN_HP_MEMB_H          2
#define WIN_HEALTHBAR_MEMB_W   6
#define WIN_HEALTHBAR_MEMB_H   1
#define WIN_COMMENT_MEMB_W     10
#define WIN_COMMENT_MEMB_H     2
#define WIN_BASE_TILE_START           (1 + STANDARD_WINDOW_TILE_COUNT + SCROLLING_MESSAGE_BOX_TILE_COUNT)
#define WIN_NAME_MEMB0_BASE_TILE      (WIN_BASE_TILE_START)
#define WIN_LEVEL_MEMB0_BASE_TILE     (WIN_NAME_MEMB0_BASE_TILE + WIN_SIZE(NAME_MEMB))
#define WIN_HP_MEMB0_BASE_TILE        (WIN_LEVEL_MEMB0_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_HEALTHBAR_MEMB0_BASE_TILE (WIN_HP_MEMB0_BASE_TILE + WIN_SIZE(HP_MEMB))
#define WIN_COMMENT_MEMB0_BASE_TILE   (WIN_LEVEL_MEMB0_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_NAME_MEMB1_BASE_TILE      (WIN_HEALTHBAR_MEMB0_BASE_TILE + WIN_SIZE(HEALTHBAR_MEMB))
#define WIN_LEVEL_MEMB1_BASE_TILE     (WIN_NAME_MEMB1_BASE_TILE + WIN_SIZE(NAME_MEMB))
#define WIN_HP_MEMB1_BASE_TILE        (WIN_LEVEL_MEMB1_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_HEALTHBAR_MEMB1_BASE_TILE (WIN_HP_MEMB1_BASE_TILE + WIN_SIZE(HP_MEMB))
#define WIN_COMMENT_MEMB1_BASE_TILE   (WIN_LEVEL_MEMB1_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_NAME_MEMB2_BASE_TILE      (WIN_HEALTHBAR_MEMB1_BASE_TILE + WIN_SIZE(HEALTHBAR_MEMB))
#define WIN_LEVEL_MEMB2_BASE_TILE     (WIN_NAME_MEMB2_BASE_TILE + WIN_SIZE(NAME_MEMB))
#define WIN_HP_MEMB2_BASE_TILE        (WIN_LEVEL_MEMB2_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_HEALTHBAR_MEMB2_BASE_TILE (WIN_HP_MEMB2_BASE_TILE + WIN_SIZE(HP_MEMB))
#define WIN_COMMENT_MEMB2_BASE_TILE   (WIN_LEVEL_MEMB2_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_NAME_MEMB3_BASE_TILE      (WIN_HEALTHBAR_MEMB2_BASE_TILE + WIN_SIZE(HEALTHBAR_MEMB))
#define WIN_LEVEL_MEMB3_BASE_TILE     (WIN_NAME_MEMB3_BASE_TILE + WIN_SIZE(NAME_MEMB))
#define WIN_HP_MEMB3_BASE_TILE        (WIN_LEVEL_MEMB3_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_HEALTHBAR_MEMB3_BASE_TILE (WIN_HP_MEMB3_BASE_TILE + WIN_SIZE(HP_MEMB))
#define WIN_COMMENT_MEMB3_BASE_TILE   (WIN_LEVEL_MEMB3_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_NAME_MEMB4_BASE_TILE      (WIN_HEALTHBAR_MEMB3_BASE_TILE + WIN_SIZE(HEALTHBAR_MEMB))
#define WIN_LEVEL_MEMB4_BASE_TILE     (WIN_NAME_MEMB4_BASE_TILE + WIN_SIZE(NAME_MEMB))
#define WIN_HP_MEMB4_BASE_TILE        (WIN_LEVEL_MEMB4_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_HEALTHBAR_MEMB4_BASE_TILE (WIN_HP_MEMB4_BASE_TILE + WIN_SIZE(HP_MEMB))
#define WIN_COMMENT_MEMB4_BASE_TILE   (WIN_LEVEL_MEMB4_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_NAME_MEMB5_BASE_TILE      (WIN_HEALTHBAR_MEMB4_BASE_TILE + WIN_SIZE(HEALTHBAR_MEMB))
#define WIN_LEVEL_MEMB5_BASE_TILE     (WIN_NAME_MEMB5_BASE_TILE + WIN_SIZE(NAME_MEMB))
#define WIN_HP_MEMB5_BASE_TILE        (WIN_LEVEL_MEMB5_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_HEALTHBAR_MEMB5_BASE_TILE (WIN_HP_MEMB5_BASE_TILE + WIN_SIZE(HP_MEMB))
#define WIN_COMMENT_MEMB5_BASE_TILE   (WIN_LEVEL_MEMB5_BASE_TILE + WIN_SIZE(LEVEL_MEMB))
#define WIN_CANCEL_BUTTON_W     5
#define WIN_CANCEL_BUTTON_H     2
#define WIN_CONFIRM_BUTTON_W    7
#define WIN_CONFIRM_BUTTON_H    2
#define WIN_SHORT_MESSAGE_W     20
#define WIN_SHORT_MESSAGE_H     2
#define WIN_MEDIUM_MESSAGE_W    13
#define WIN_MEDIUM_MESSAGE_H    4
#define WIN_LONG_MESSAGE_W      27
#define WIN_LONG_MESSAGE_H      4
#define WIN_GIVE_ITEM_OR_MAIL_W 12
#define WIN_GIVE_ITEM_OR_MAIL_H 6
#define WIN_TEACH_MOVE_W        12
#define WIN_TEACH_MOVE_H        8
#define WIN_CANCEL_BUTTON_BASE_TILE  (WIN_HEALTHBAR_MEMB5_BASE_TILE + WIN_SIZE(HEALTHBAR_MEMB))
#define WIN_CONFIRM_BUTTON_BASE_TILE (WIN_CANCEL_BUTTON_BASE_TILE + WIN_SIZE(CANCEL_BUTTON))
#define WIN_SHORT_MESSAGE_BASE_TILE  (WIN_CONFIRM_BUTTON_BASE_TILE + WIN_SIZE(CONFIRM_BUTTON))
#define WIN_MEDIUM_MESSAGE_BASE_TILE (WIN_SHORT_MESSAGE_BASE_TILE + WIN_SIZE(SHORT_MESSAGE))
#define WIN_LONG_MESSAGE_BASE_TILE   (WIN_MEDIUM_MESSAGE_BASE_TILE + WIN_SIZE(MEDIUM_MESSAGE))
#define WIN_CONTEXT_WINDOW_BASE_TILE (WIN_LONG_MESSAGE_BASE_TILE + WIN_SIZE(LONG_MESSAGE))
#define WIN_YES_NO_W 7
#define WIN_YES_NO_H 4
#define appBgConfig application->bgConfig
#define appWindows  application->windows
#define LoadMenuString(__bankEntry, __arrEntry) MessageLoader_GetString(application->messageLoader, __bankEntry, application->menuStrings[__arrEntry])
#define LoadAndPrintToWindow(__bankEntry, __window)                                                        \
    do {                                                                                                   \
        MessageLoader_GetString(application->messageLoader, __bankEntry, application->tmpFormat);          \
        x = CalcCenterXPos(FONT_SYSTEM, application->tmpFormat, application->windows[__window].width * 8); \
        Text_AddPrinterWithParamsAndColor(                                                                 \
            &application->windows[__window],                                                               \
            FONT_SYSTEM,                                                                                   \
            application->tmpFormat,                                                                        \
            x,                                                                                             \
            0,                                                                                             \
            TEXT_SPEED_NO_TRANSFER,                                                                        \
            TEXT_COLOR(15, 14, 0),                                                                         \
            NULL);                                                                                         \
        Window_ScheduleCopyToVRAM(&application->windows[__window]);                                        \
    } while (0)
enum {
    WIN_TEMPLATE_NAME_MEMB0 = 0,
    WIN_TEMPLATE_LEVEL_MEMB0,
    WIN_TEMPLATE_HP_MEMB0,
    WIN_TEMPLATE_HEALTHBAR_MEMB0,
    WIN_TEMPLATE_COMMENT_MEMB0,
    WIN_TEMPLATE_NAME_MEMB1,
    WIN_TEMPLATE_LEVEL_MEMB1,
    WIN_TEMPLATE_HP_MEMB1,
    WIN_TEMPLATE_HEALTHBAR_MEMB1,
    WIN_TEMPLATE_COMMENT_MEMB1,
    WIN_TEMPLATE_NAME_MEMB2,
    WIN_TEMPLATE_LEVEL_MEMB2,
    WIN_TEMPLATE_HP_MEMB2,
    WIN_TEMPLATE_HEALTHBAR_MEMB2,
    WIN_TEMPLATE_COMMENT_MEMB2,
    WIN_TEMPLATE_NAME_MEMB3,
    WIN_TEMPLATE_LEVEL_MEMB3,
    WIN_TEMPLATE_HP_MEMB3,
    WIN_TEMPLATE_HEALTHBAR_MEMB3,
    WIN_TEMPLATE_COMMENT_MEMB3,
    WIN_TEMPLATE_NAME_MEMB4,
    WIN_TEMPLATE_LEVEL_MEMB4,
    WIN_TEMPLATE_HP_MEMB4,
    WIN_TEMPLATE_HEALTHBAR_MEMB4,
    WIN_TEMPLATE_COMMENT_MEMB4,
    WIN_TEMPLATE_NAME_MEMB5,
    WIN_TEMPLATE_LEVEL_MEMB5,
    WIN_TEMPLATE_HP_MEMB5,
    WIN_TEMPLATE_HEALTHBAR_MEMB5,
    WIN_TEMPLATE_COMMENT_MEMB5,
    WIN_TEMPLATE_NAME_MEMB1_MULTI,
    WIN_TEMPLATE_LEVEL_MEMB1_MULTI,
    WIN_TEMPLATE_HP_MEMB1_MULTI,
    WIN_TEMPLATE_HEALTHBAR_MEMB1_MULTI,
    WIN_TEMPLATE_COMMENT_MEMB1_MULTI,
    WIN_TEMPLATE_NAME_MEMB3_MULTI,
    WIN_TEMPLATE_LEVEL_MEMB3_MULTI,
    WIN_TEMPLATE_HP_MEMB3_MULTI,
    WIN_TEMPLATE_HEALTHBAR_MEMB3_MULTI,
    WIN_TEMPLATE_COMMENT_MEMB3_MULTI,
    WIN_TEMPLATE_NAME_MEMB5_MULTI,
    WIN_TEMPLATE_LEVEL_MEMB5_MULTI,
    WIN_TEMPLATE_HP_MEMB5_MULTI,
    WIN_TEMPLATE_HEALTHBAR_MEMB5_MULTI,
    WIN_TEMPLATE_COMMENT_MEMB5_MULTI,
};
enum {
    WIN_TEMPLATE_CANCEL_BUTTON = 0,
    WIN_TEMPLATE_CONFIRM_BUTTON,
    WIN_TEMPLATE_SHORT_MESSAGE,
    WIN_TEMPLATE_MEDIUM_MESSAGE,
    WIN_TEMPLATE_LONG_MESSAGE,
    WIN_TEMPLATE_GIVE_ITEM_OR_MAIL,
    WIN_TEMPLATE_TEACH_MOVE,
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

void PartyMenu_PrintMemberName(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintMemberLevel(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintMemberCurrentHP(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberHealthbar(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_DrawMemberPanelData(PartyMenuApplicationDP *application, u8 slot);
void PartyMenu_PrintMemberMaxHP(PartyMenuApplicationDP *application, u8 slot);

void PartyMenu_PrintMemberMaxHP(PartyMenuApplicationDP *application, u8 slot)
{
    Window *window = &application->windows[PARTY_MENU_WIN_HP_MEMB0 + slot * PARTY_MENU_WIN_NUM_PER_MEMBER];
    FontSpecialChars_DrawPartyScreenHPText(
        application->specialChars,
        application->partyMembers[slot].maxHP,
        3,
        PADDING_MODE_NONE,
        window,
        36,
        2);
    Window_ScheduleCopyToVRAM(window);
}

void PartyMenu_DrawMemberHealthbar(PartyMenuApplicationDP *application, u8 slot)
{
    Window *window = &application->windows[PARTY_MENU_WIN_HEALTHBAR_MEMB0 + slot * PARTY_MENU_WIN_NUM_PER_MEMBER];
    switch (HealthBar_Color(application->partyMembers[slot].curHP, application->partyMembers[slot].maxHP, 48)) {
    case BARCOLOR_EMPTY:
        Window_ScheduleCopyToVRAM(window);
        return;

    case BARCOLOR_MAX:
    case BARCOLOR_GREEN:
        Bg_LoadPalette(BG_LAYER_MAIN_1, &application->colors[PLTT_DEST(0) + 9], 2 * sizeof(u16), (PLTT_DEST(window->palette) + 9) * sizeof(u16));
        break;

    case BARCOLOR_YELLOW:
        Bg_LoadPalette(BG_LAYER_MAIN_1, &application->colors[PLTT_DEST(1) + 9], 2 * sizeof(u16), (PLTT_DEST(window->palette) + 9) * sizeof(u16));
        break;

    case BARCOLOR_RED:
        Bg_LoadPalette(BG_LAYER_MAIN_1, &application->colors[PLTT_DEST(2) + 9], 2 * sizeof(u16), (PLTT_DEST(window->palette) + 9) * sizeof(u16));
        break;
    }

    u8 fillCount = App_PixelCount(application->partyMembers[slot].curHP, application->partyMembers[slot].maxHP, 48);
    Window_FillRectWithColor(window, 10, 0, 2, fillCount, 1);
    Window_FillRectWithColor(window, 9, 0, 3, fillCount, 2);
    Window_FillRectWithColor(window, 10, 0, 5, fillCount, 1);
    Window_ScheduleCopyToVRAM(window);
}

void PartyMenu_DrawMemberPanelData(PartyMenuApplicationDP *application, u8 slot)
{
    Window_FillTilemap(&application->windows[PARTY_MENU_WIN_NAME_MEMB0 + slot * PARTY_MENU_WIN_NUM_PER_MEMBER], 0);
    Window_FillTilemap(&application->windows[PARTY_MENU_WIN_LEVEL_MEMB0 + slot * PARTY_MENU_WIN_NUM_PER_MEMBER], 0);
    Window_FillTilemap(&application->windows[PARTY_MENU_WIN_HP_MEMB0 + slot * PARTY_MENU_WIN_NUM_PER_MEMBER], 0);
    Window_FillTilemap(&application->windows[PARTY_MENU_WIN_HEALTHBAR_MEMB0 + slot * PARTY_MENU_WIN_NUM_PER_MEMBER], 0);
    PartyMenu_PrintMemberName(application, slot);

    if (application->partyMembers[slot].isEgg == TRUE) {
        Window_ScheduleCopyToVRAM(&application->windows[PARTY_MENU_WIN_NAME_MEMB0 + slot * PARTY_MENU_WIN_NUM_PER_MEMBER]);
        Window_ScheduleCopyToVRAM(&application->windows[PARTY_MENU_WIN_LEVEL_MEMB0 + slot * PARTY_MENU_WIN_NUM_PER_MEMBER]);
        Window_ScheduleCopyToVRAM(&application->windows[PARTY_MENU_WIN_HP_MEMB0 + slot * PARTY_MENU_WIN_NUM_PER_MEMBER]);
        Window_ScheduleCopyToVRAM(&application->windows[PARTY_MENU_WIN_HEALTHBAR_MEMB0 + slot * PARTY_MENU_WIN_NUM_PER_MEMBER]);
        return;
    }

    PartyMenu_PrintMemberHPSlash(application, slot);
    PartyMenu_PrintMemberLevel(application, slot);
    PartyMenu_PrintMemberCurrentHP(application, slot);
    PartyMenu_PrintMemberMaxHP(application, slot);
    PartyMenu_DrawMemberHealthbar(application, slot);
}
