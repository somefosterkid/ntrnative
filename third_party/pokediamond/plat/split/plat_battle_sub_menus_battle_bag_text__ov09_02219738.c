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
static void RenderPocketMenuScreen(BattleBag *battleBag);
static void RenderUseItemScreen(BattleBag *battleBag);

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

void PrintPocketItemAmountToWindow(BattleBag *battleBag, u32 itemIndex, u32 slot, u32 windowIndex, enum Font font, u32 yOffset, TextColor color)
{
    Window *window = &battleBag->windows[windowIndex];

    Window_FillTilemap(window, 0);

    if (battleBag->items[battleBag->currentBattlePocket][itemIndex].quantity != ITEM_NONE) {
        String *string = MessageLoader_GetNewString(battleBag->messageLoader, sPocketSlotTextIDs[slot].amount);

        StringTemplate_SetNumber(battleBag->stringTemplate, 0, battleBag->items[battleBag->currentBattlePocket][itemIndex].quantity, ITEM_AMOUNT_DIGITS, 0, CHARSET_MODE_EN);
        StringTemplate_Format(battleBag->stringTemplate, battleBag->string, string);
        Text_AddPrinterWithParamsAndColor(window, font, battleBag->string, 0, yOffset, TEXT_SPEED_NO_TRANSFER, color, NULL);
        String_Free(string);
    }

    Window_ScheduleCopyToVRAM(window);
}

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
