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

static void RenderMenuScreen(BattleBag *battleBag);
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

void BattleBagText_InitializeWindows(BattleBag *battleBag);

void BattleBagText_InitializeScreenWindows(BattleBag *battleBag, enum BattleBagScreen screen);

void BattleBagText_ClearScreenWindows(BattleBag *battleBag);

void BattleBagText_ClearWindows(BattleBag *battleBag);

void BattleBagText_ChangeScreen(BattleBag *battleBag, enum BattleBagScreen screen);

void PrintTextToWindow(BattleBag *battleBag, u8 windowIndex, u32 textID, enum Font font, u32 yOffset, TextColor color);

void RenderMenuScreen(BattleBag *battleBag);

void PrintPocketItemNameToWindow(BattleBag *battleBag, u32 itemIndex, u32 slot, u32 windowIndex, enum Font font, TextColor color);

void PrintPocketItemAmountToWindow(BattleBag *battleBag, u32 itemIndex, u32 slot, u32 windowIndex, enum Font font, u32 yOffset, TextColor color);

void PrintPocketItemInfo(BattleBag *battleBag, u32 slot_index)
{
    u32 itemIndex = battleBag->context->pocketCurrentPages[battleBag->currentBattlePocket] * BATTLE_POCKET_ITEMS_PER_PAGE + slot_index;
    u32 first_window_index;

    if (battleBag->useAltPocketMenuWindows == FALSE) {
        first_window_index = BATTLE_BAG_POCKET_MENU_WINDOW_ITEM_SLOT_1_NAME;
    } else {
        first_window_index = BATTLE_BAG_POCKET_MENU_WINDOW_ALT_ITEM_SLOT_1_NAME;
    }

    PrintPocketItemNameToWindow(battleBag, itemIndex, slot_index, first_window_index + slot_index * 2, FONT_SUBSCREEN, TEXT_COLOR(3, 2, 1));
    PrintPocketItemAmountToWindow(battleBag, itemIndex, slot_index, first_window_index + 1 + slot_index * 2, FONT_SYSTEM, 4, TEXT_COLOR(1, 2, 0));
}

void BattleBagText_PrintAllPocketItemInfo(BattleBag *battleBag)
{
    Bg_FillTilemapRect(battleBag->background, BG_LAYER_SUB_1, 0, 0, 0, 32, 19, 17);

    for (u16 i = 0; i < BATTLE_POCKET_ITEMS_PER_PAGE; i++) {
        PrintPocketItemInfo(battleBag, i);
    }

    battleBag->useAltPocketMenuWindows ^= TRUE;
}

void BattleBagText_PrintPocketPageNums(BattleBag *battleBag)
{
    Window_FillTilemap(&battleBag->windows[BATTLE_BAG_POCKET_MENU_WINDOW_PAGE_NUMS], 0);

    Window *window = &battleBag->windows[BATTLE_BAG_POCKET_MENU_WINDOW_PAGE_NUMS];
    String *string = MessageLoader_GetNewString(battleBag->messageLoader, BattleBag_Text_PocketPageDivider);
    u32 width = Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    u32 xOffset = (Window_GetWidth(window) * TILE_WIDTH_PIXELS - width) / 2;

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, xOffset, 4, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleBag->messageLoader, BattleBag_Text_PocketCurrentPage);
    StringTemplate_SetNumber(battleBag->stringTemplate, 0, battleBag->numBattlePocketPages[battleBag->currentBattlePocket] + 1, POCKET_PAGE_NUMBER_DIGITS, 0, CHARSET_MODE_EN);
    StringTemplate_Format(battleBag->stringTemplate, battleBag->string, string);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, battleBag->string, xOffset + width, 4, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);

    string = MessageLoader_GetNewString(battleBag->messageLoader, BattleBag_Text_PocketPageNum);
    StringTemplate_SetNumber(battleBag->stringTemplate, 0, battleBag->context->pocketCurrentPages[battleBag->currentBattlePocket] + 1, POCKET_PAGE_NUMBER_DIGITS, 0, CHARSET_MODE_EN);
    StringTemplate_Format(battleBag->stringTemplate, battleBag->string, string);

    width = Font_CalcStringWidth(FONT_SYSTEM, battleBag->string, 0);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, battleBag->string, xOffset - width, 4, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
    Window_ScheduleCopyToVRAM(window);
}

void PrintPocketName(BattleBag *battleBag)
{
    Window_FillTilemap(&battleBag->windows[BATTLE_BAG_POCKET_MENU_WINDOW_POCKET_NAME], 0);

    switch (battleBag->currentBattlePocket) {
    case ITEM_BATTLE_CATEGORY_RECOVER_HP:
        PrintTextToWindow(battleBag, BATTLE_BAG_POCKET_MENU_WINDOW_POCKET_NAME, BattleBag_Text_PocketNameHPPP, FONT_SYSTEM, 4, TEXT_COLOR(1, 2, 0));
        PrintTextToWindow(battleBag, BATTLE_BAG_POCKET_MENU_WINDOW_POCKET_NAME, BattleBag_Text_PocketNameRestore, FONT_SYSTEM, 20, TEXT_COLOR(1, 2, 0));
        break;
    case ITEM_BATTLE_CATEGORY_RECOVER_STATUS:
        PrintTextToWindow(battleBag, BATTLE_BAG_POCKET_MENU_WINDOW_POCKET_NAME, BattleBag_Text_PocketNameStatus, FONT_SYSTEM, 4, TEXT_COLOR(1, 2, 0));
        PrintTextToWindow(battleBag, BATTLE_BAG_POCKET_MENU_WINDOW_POCKET_NAME, BattleBag_Text_PocketNameHealers, FONT_SYSTEM, 20, TEXT_COLOR(1, 2, 0));
        break;
    case ITEM_BATTLE_CATEGORY_POKE_BALLS:
        PrintTextToWindow(battleBag, BATTLE_BAG_POCKET_MENU_WINDOW_POCKET_NAME, BattleBag_Text_PocketNamePokeBalls, FONT_SYSTEM, 12, TEXT_COLOR(1, 2, 0));
        break;
    case ITEM_BATTLE_CATEGORY_BATTLE_ITEMS:
        PrintTextToWindow(battleBag, BATTLE_BAG_POCKET_MENU_WINDOW_POCKET_NAME, BattleBag_Text_PocketNameBattleItems, FONT_SYSTEM, 12, TEXT_COLOR(1, 2, 0));
        break;
    }
}

void RenderPocketMenuScreen(BattleBag *battleBag)
{
    BattleBagText_PrintAllPocketItemInfo(battleBag);
    PrintPocketName(battleBag);
    BattleBagText_PrintPocketPageNums(battleBag);
}

void PrintUseItemName(BattleBag *battleBag, u32 slot);

void PrintUseItemDesc(BattleBag *battleBag, u32 slot);

void RenderUseItemScreen(BattleBag *battleBag);

void BattleBagText_DisplayMessage(BattleBag *battleBag);

void BattleBagText_PrintToMessageBox(BattleBag *battleBag);
