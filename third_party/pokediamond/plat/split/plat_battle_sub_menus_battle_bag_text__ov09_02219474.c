#include "battle_sub_menus/battle_bag_text.h"

#include "constants/graphics.h"

#include "battle/battle_system.h"
#include "battle_sub_menus/battle_bag.h"

#include "bg_window.h"
#include "font.h"
#include "item.h"
#include "message.h"
#include "render_text.h"
#include "render_window.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

#include "res/text/bank/battle_bag.h"

#define BATTLE_BAG_MENU_WINDOW_NUM               5
#define BATTLE_BAG_MENU_POCKET_SCREEN_WINDOW_NUM 26
#define BATTLE_BAG_USE_ITEM_SCREEN_WINDOW_NUM    4

#define ITEM_AMOUNT_DIGITS        3
#define POCKET_PAGE_NUMBER_DIGITS 2

void RenderMenuScreen(BattleBag *battleBag);
void RenderPocketMenuScreen(BattleBag *battleBag);
void RenderUseItemScreen(BattleBag *battleBag);

extern const WindowTemplate sMessageBoxWindowTemplate;

extern const WindowTemplate sMenuScreenWindowTemplates[];

extern const WindowTemplate sPocketMenuScreenWindowTemplates[];

extern const WindowTemplate useItemScreenWindowTemplates[];

static const struct {
    u32 name;
    u32 amount;
} sPocketSlotTextIDs[] = {
    { .name = BattleBag_Text_PocketSlot1ItemName, .amount = BattleBag_Text_PocketSlot1ItemAmount },
    { .name = BattleBag_Text_PocketSlot2ItemName, .amount = BattleBag_Text_PocketSlot2ItemAmount },
    { .name = BattleBag_Text_PocketSlot3ItemName, .amount = BattleBag_Text_PocketSlot3ItemAmount },
    { .name = BattleBag_Text_PocketSlot4ItemName, .amount = BattleBag_Text_PocketSlot4ItemAmount },
    { .name = BattleBag_Text_PocketSlot5ItemName, .amount = BattleBag_Text_PocketSlot5ItemAmount },
    { .name = BattleBag_Text_PocketSlot6ItemName, .amount = BattleBag_Text_PocketSlot6ItemAmount }
};

void BattleBagText_InitializeWindows(BattleBag *battleBag)
{
    Window_AddFromTemplate(battleBag->background, &battleBag->messageBoxWindow, &sMessageBoxWindowTemplate);
    BattleBagText_InitializeScreenWindows(battleBag, battleBag->currentScreen);
}

void BattleBagText_InitializeScreenWindows(BattleBag *battleBag, enum BattleBagScreen screen)
{
    const WindowTemplate *windowTemplates;

    switch (screen) {
    case BATTLE_BAG_SCREEN_MENU:
        windowTemplates = sMenuScreenWindowTemplates;
        battleBag->numWindows = BATTLE_BAG_MENU_WINDOW_NUM;
        break;
    case BATTLE_BAG_SCREEN_POCKET_MENU:
        windowTemplates = sPocketMenuScreenWindowTemplates;
        battleBag->numWindows = BATTLE_BAG_MENU_POCKET_SCREEN_WINDOW_NUM;
        break;
    case BATTLE_BAG_SCREEN_USE_ITEM:
        windowTemplates = useItemScreenWindowTemplates;
        battleBag->numWindows = BATTLE_BAG_USE_ITEM_SCREEN_WINDOW_NUM;
        break;
    }

    battleBag->windows = Window_New(battleBag->context->heapID, battleBag->numWindows);

    for (u8 i = 0; i < battleBag->numWindows; i++) {
        Window_AddFromTemplate(battleBag->background, &battleBag->windows[i], &windowTemplates[i]);
    }
}

void BattleBagText_ClearScreenWindows(BattleBag *battleBag)
{
    Windows_Delete(battleBag->windows, battleBag->numWindows);
}

void BattleBagText_ClearWindows(BattleBag *battleBag)
{
    Windows_Delete(battleBag->windows, battleBag->numWindows);
    Window_Remove(&battleBag->messageBoxWindow);
}

void BattleBagText_ChangeScreen(BattleBag *battleBag, enum BattleBagScreen screen)
{
    switch (screen) {
    case BATTLE_BAG_SCREEN_MENU:
        RenderMenuScreen(battleBag);
        break;
    case BATTLE_BAG_SCREEN_POCKET_MENU:
        RenderPocketMenuScreen(battleBag);
        break;
    case BATTLE_BAG_SCREEN_USE_ITEM:
        RenderUseItemScreen(battleBag);
        break;
    }
}

void PrintTextToWindow(BattleBag *battleBag, u8 windowIndex, u32 textID, enum Font font, u32 yOffset, TextColor color)
{
    Window *window = &battleBag->windows[windowIndex];
    String *string = MessageLoader_GetNewString(battleBag->messageLoader, textID);
    u32 stringWidth = Font_CalcStringWidth(font, string, 0);
    u32 xOffset = (Window_GetWidth(window) * TILE_WIDTH_PIXELS - stringWidth) / 2;

    Text_AddPrinterWithParamsAndColor(window, font, string, xOffset, yOffset, TEXT_SPEED_NO_TRANSFER, color, NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void RenderMenuScreen(BattleBag *battleBag)
{
    for (u32 i = 0; i < BATTLE_POCKET_MAX; i++) {
        Window_FillTilemap(&battleBag->windows[i], 0);
    }

    PrintTextToWindow(battleBag, BATTLE_BAG_MENU_WINDOW_HP_PP_RESTORE, BattleBag_Text_MenuTitleHPPP, FONT_SUBSCREEN, 8, TEXT_COLOR(3, 2, 1));
    PrintTextToWindow(battleBag, BATTLE_BAG_MENU_WINDOW_HP_PP_RESTORE, BattleBag_Text_MenuTitleRestore, FONT_SUBSCREEN, 24, TEXT_COLOR(3, 2, 1));
    PrintTextToWindow(battleBag, BATTLE_BAG_MENU_WINDOW_STATUS_HEALERS, BattleBag_Text_MenuTitleStatus, FONT_SUBSCREEN, 8, TEXT_COLOR(3, 2, 1));
    PrintTextToWindow(battleBag, BATTLE_BAG_MENU_WINDOW_STATUS_HEALERS, BattleBag_Text_MenuTitleHealers, FONT_SUBSCREEN, 24, TEXT_COLOR(3, 2, 1));
    PrintTextToWindow(battleBag, BATTLE_BAG_MENU_WINDOW_POKE_BALLS, BattleBag_Text_MenuTitlePokeBalls, FONT_SUBSCREEN, 8, TEXT_COLOR(3, 2, 1));
    PrintTextToWindow(battleBag, BATTLE_BAG_MENU_WINDOW_BATTLE_ITEMS, BattleBag_Text_MenuTitleBattleItems, FONT_SUBSCREEN, 8, TEXT_COLOR(3, 2, 1));

    if (battleBag->context->lastUsedItem != ITEM_NONE) {
        String *string = MessageLoader_GetNewString(battleBag->messageLoader, BattleBag_Text_ItemUsedLast);

        Text_AddPrinterWithParamsAndColor(&battleBag->windows[BATTLE_BAG_MENU_WINDOW_LAST_USED_ITEM], FONT_SUBSCREEN, string, 0, 6, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(3, 2, 1), NULL);
        String_Free(string);
        Window_ScheduleCopyToVRAM(&battleBag->windows[BATTLE_BAG_MENU_WINDOW_LAST_USED_ITEM]);
    }
}

void PrintPocketItemNameToWindow(BattleBag *battleBag, u32 itemIndex, u32 slot, u32 windowIndex, enum Font font, TextColor color);

void PrintPocketItemAmountToWindow(BattleBag *battleBag, u32 itemIndex, u32 slot, u32 windowIndex, enum Font font, u32 yOffset, TextColor color);

void PrintPocketItemInfo(BattleBag *battleBag, u32 slot_index);

void BattleBagText_PrintAllPocketItemInfo(BattleBag *battleBag);

void BattleBagText_PrintPocketPageNums(BattleBag *battleBag);

void PrintPocketName(BattleBag *battleBag);

void RenderPocketMenuScreen(BattleBag *battleBag);

void PrintUseItemName(BattleBag *battleBag, u32 slot);

void PrintUseItemDesc(BattleBag *battleBag, u32 slot);

void RenderUseItemScreen(BattleBag *battleBag);

void BattleBagText_DisplayMessage(BattleBag *battleBag);

void BattleBagText_PrintToMessageBox(BattleBag *battleBag);
