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

extern const struct {
    u32 name;
    u32 amount;
} sPocketSlotTextIDs[6];

void BattleBagText_InitializeWindows(BattleBag *battleBag);

void BattleBagText_InitializeScreenWindows(BattleBag *battleBag, enum BattleBagScreen screen);

void BattleBagText_ClearScreenWindows(BattleBag *battleBag);

void BattleBagText_ClearWindows(BattleBag *battleBag);

void BattleBagText_ChangeScreen(BattleBag *battleBag, enum BattleBagScreen screen);

void PrintTextToWindow(BattleBag *battleBag, u8 windowIndex, u32 textID, enum Font font, u32 yOffset, TextColor color);

void RenderMenuScreen(BattleBag *battleBag);

void PrintPocketItemNameToWindow(BattleBag *battleBag, u32 itemIndex, u32 slot, u32 windowIndex, enum Font font, TextColor color)
{
    Window *window = &battleBag->windows[windowIndex];

    Window_FillTilemap(window, 0);

    if (battleBag->items[battleBag->currentBattlePocket][itemIndex].item != ITEM_NONE) {
        String *string = MessageLoader_GetNewString(battleBag->messageLoader, sPocketSlotTextIDs[slot].name);
        u32 width;
        u32 xOffset;

        StringTemplate_SetItemName(battleBag->stringTemplate, 0, battleBag->items[battleBag->currentBattlePocket][itemIndex].item);
        StringTemplate_Format(battleBag->stringTemplate, battleBag->string, string);

        width = Font_CalcStringWidth(font, battleBag->string, 0);
        xOffset = (Window_GetWidth(window) * TILE_WIDTH_PIXELS - width) / 2;

        Text_AddPrinterWithParamsAndColor(window, font, battleBag->string, xOffset, 8, TEXT_SPEED_NO_TRANSFER, color, NULL);
        String_Free(string);
    }

    Window_ScheduleCopyToVRAM(window);
}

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
