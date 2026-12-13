#include "applications/party_menu/windows.h"

#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/pokemon.h"
#include "constants/string.h"
#include "generated/genders.h"
#include "generated/species.h"

#include "applications/party_menu/callbacks.h"
#include "applications/party_menu/context_menu.h"
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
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

void AddPartyMemberWindows(BgConfig *bgConfig, Window *target, const WindowTemplate *source);
void PrintMemberEvoComment(PartyMenuApplication *application, u8 slot, u8 which);
void PrintMemberMoveComment(PartyMenuApplication *application, u8 slot, u8 which);
void PrintMemberContestComment(PartyMenuApplication *application, u8 slot, u8 isEligible);
void PrintMemberSelectionComment(PartyMenuApplication *application, u8 slot, u8 comment);
BOOL TextPrinter_HandleSound(TextPrinterTemplate *printer, u16 param);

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

extern const WindowTemplate sMemberWindowTemplates[];

enum {
    WIN_TEMPLATE_CANCEL_BUTTON = 0,
    WIN_TEMPLATE_CONFIRM_BUTTON,
    WIN_TEMPLATE_SHORT_MESSAGE,
    WIN_TEMPLATE_MEDIUM_MESSAGE,
    WIN_TEMPLATE_LONG_MESSAGE,
    WIN_TEMPLATE_GIVE_ITEM_OR_MAIL,
    WIN_TEMPLATE_TEACH_MOVE,
};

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

extern const WindowTemplate sTextWindows[];

#define WIN_YES_NO_W 7
#define WIN_YES_NO_H 4

extern const WindowTemplate sYesNoChoiceTemplate;

void AddPartyMemberWindows(BgConfig *bgConfig, Window *target, const WindowTemplate *source);

void PartyMenu_AddWindows(PartyMenuApplication *application);

void PartyMenu_RemoveWindows(PartyMenuApplication *application);

void PartyMenu_LoadContextMenuStrings(PartyMenuApplication *application);

void PartyMenu_SetKnownFieldMove(PartyMenuApplication *application, u16 move, u8 menuEntry);

void PartyMenu_DrawContextMenu(PartyMenuApplication *application, const u8 *entries, u8 numEntries);

void PartyMenu_LoadContextMenuPrompt(PartyMenuApplication *application);

static const struct {
    u16 bankEntry;
    u16 unused1;
    u16 unused2;
    u16 unused3;
} sPartySlotNicknameTemplates[MAX_PARTY_SIZE] = {
    { PartyMenu_Text_MemberNickname0, 2, 20, 14 },
    { PartyMenu_Text_MemberNickname1, 3, 21, 15 },
    { PartyMenu_Text_MemberNickname2, 4, 22, 16 },
    { PartyMenu_Text_MemberNickname3, 5, 23, 17 },
    { PartyMenu_Text_MemberNickname4, 6, 24, 18 },
    { PartyMenu_Text_MemberNickname5, 7, 25, 19 }
};

void PartyMenu_PrintMemberHPSlash(PartyMenuApplication *application, u8 slot);

void PartyMenu_SetMemberName(PartyMenuApplication *application, Pokemon *mon, u32 partySlot);

void PartyMenu_PrintMemberName(PartyMenuApplication *application, u8 slot);

void PartyMenu_PrintMemberLevel(PartyMenuApplication *application, u8 slot);

void PartyMenu_PrintMemberCurrentHP(PartyMenuApplication *application, u8 slot);

void PartyMenu_ClearMemberHP(PartyMenuApplication *application, u8 slot);

void PartyMenu_PrintMemberMaxHP(PartyMenuApplication *application, u8 slot);

void PartyMenu_DrawMemberHealthbar(PartyMenuApplication *application, u8 slot);

void PartyMenu_DrawMemberPanelData(PartyMenuApplication *application, u8 slot);

void PartyMenu_LoadMemberWindowTiles(PartyMenuApplication *application, u8 slot);

void PartyMenu_CopyMemberWindowToVRAM(PartyMenuApplication *application, u8 slot);

void PartyMenu_PrintMemberComment_CanUseEvoItem(PartyMenuApplication *application, u8 slot);

void PartyMenu_PrintMemberComment_CanLearnMove(PartyMenuApplication *application, u8 slot);

void PartyMenu_PrintMemberComment_IsContestEligible(PartyMenuApplication *application, u8 slot);

void PartyMenu_PrintMemberNameAndLevel(PartyMenuApplication *application, u8 slot);

void PartyMenu_PrintSelectionEligibility(PartyMenuApplication *application, u8 slot);

u32 CalcCenterXPos(enum Font font, const String *string, u32 winWidth)
{
    u32 width = Font_CalcStringWidth(font, string, 0);
    return (winWidth - width) >> 1;
}

void PartyMenu_PrintButtonText(PartyMenuApplication *application, u8 flags)
{
    u32 x;

    Window_FillTilemap(&application->windows[PARTY_MENU_WIN_CONFIRM_BUTTON], 0);
    Window_FillTilemap(&application->windows[PARTY_MENU_WIN_CANCEL_BUTTON], 0);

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

    if (flags & PARTY_MENU_SHOW_CONFIRM) {
        LoadAndPrintToWindow(PartyMenu_Text_ConfirmButton, PARTY_MENU_WIN_CONFIRM_BUTTON);
    }

    if (flags & PARTY_MENU_SHOW_CANCEL) {
        LoadAndPrintToWindow(PartyMenu_Text_CancelButton, PARTY_MENU_WIN_CANCEL_BUTTON);
    }

#undef LoadAndPrintToWindow
}

void PrintPartyMenuMessage(PartyMenuApplication *application, Window *window, u32 bankEntry, u8 drawBox)
{
    if (drawBox == TRUE) {
        Window_DrawMessageBoxWithScrollCursor(window, TRUE, 1 + STANDARD_WINDOW_TILE_COUNT, 15);
    }

    Window_FillTilemap(window, 15);
    if (bankEntry != PRINT_MESSAGE_PRELOADED) {
        MessageLoader_GetString(application->messageLoader, bankEntry, application->tmpString);
    }

    Text_AddPrinterWithParams(window, FONT_MESSAGE, application->tmpString, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
    Window_ScheduleCopyToVRAM(window);
}

void PartyMenu_PrintShortMessage(PartyMenuApplication *application, u32 bankEntry, u8 drawBox)
{
    PrintPartyMenuMessage(application, &application->windows[PARTY_MENU_WIN_SHORT_MESSAGE], bankEntry, drawBox);
}

void PartyMenu_PrintMediumMessage(PartyMenuApplication *application, u32 bankEntry, u8 drawBox)
{
    PrintPartyMenuMessage(application, &application->windows[PARTY_MENU_WIN_MEDIUM_MESSAGE], bankEntry, drawBox);
}

void PartyMenu_PrintLongMessage(PartyMenuApplication *application, u32 bankEntry, u8 drawBox)
{
    Window *window = &application->windows[PARTY_MENU_WIN_LONG_MESSAGE];
    if (drawBox == TRUE) {
        Window_DrawMessageBoxWithScrollCursor(window, TRUE, 1 + STANDARD_WINDOW_TILE_COUNT, 15);
    }

    Window_FillTilemap(window, 15);
    if (bankEntry != PRINT_MESSAGE_PRELOADED) {
        MessageLoader_GetString(application->messageLoader, bankEntry, application->tmpString);
    }

    PartyMenu_AddLongMessagePrinter(application);
}

void PartyMenu_AddLongMessagePrinter(PartyMenuApplication *application);

BOOL TextPrinter_HandleSound(TextPrinterTemplate *printer, u16 param);

void PartyMenu_DrawYesNoChoice(PartyMenuApplication *application);

void PrintMemberEvoComment(PartyMenuApplication *application, u8 slot, u8 which);

void PrintMemberMoveComment(PartyMenuApplication *application, u8 slot, u8 which);

void PrintMemberContestComment(PartyMenuApplication *application, u8 slot, u8 isEligible);

void PrintMemberSelectionComment(PartyMenuApplication *application, u8 slot, u8 comment);

void PartyMenu_DrawLevelUpStatIncreases(PartyMenuApplication *application);

void PartyMenu_DrawLevelUpNewStatValues(PartyMenuApplication *application);

void PartyMenu_RemoveContextWindow(PartyMenuApplication *application);
