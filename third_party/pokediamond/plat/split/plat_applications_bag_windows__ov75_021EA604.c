#include "applications/bag/windows.h"

#include <nitro.h>
#include <string.h>

#include "applications/bag/main.h"
#include "applications/bag/sprites.h"

#include "bag.h"
#include "bag_context.h"
#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "game_options.h"
#include "heap.h"
#include "item.h"
#include "menu.h"
#include "message.h"
#include "move_table.h"
#include "narc.h"
#include "poffin.h"
#include "render_text.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "text.h"
#include "trainer_info.h"

#include "res/graphics/bag/bag_graphics.naix"
#include "res/text/bank/bag.h"

#define ITEM_LIST_WINDOW_WIDTH         17
#define ITEM_LIST_WINDOW_HEIGHT        TEXT_LINES_TILES(BAG_UI_NUM_VISIBLE_ITEMS)
#define ITEM_DESCRIPTION_WINDOW_WIDTH  (HW_LCD_WIDTH / TILE_WIDTH_PIXELS)
#define ITEM_DESCRIPTION_WINDOW_HEIGHT TEXT_LINES_TILES(3)
#define MSG_BOX_WINDOW_WIDTH           14
#define MSG_BOX_NARROW_WINDOW_WIDTH    13
#define MSG_BOX_WIDE_WINDOW_WIDTH      27
#define MSG_BOX_WINDOW_HEIGHT          TEXT_LINES_TILES(2)
#define POCKET_SELECTOR_WINDOW_WIDTH   12
#define POCKET_SELECTOR_WINDOW_HEIGHT  2
#define POCKET_NAMES_WINDOW_WIDTH      (12 * 3)
#define POCKET_NAMES_WINDOW_HEIGHT     3
#define YES_NO_WINDOW_WIDTH            7
#define YES_NO_WINDOW_HEIGHT           TEXT_LINES_TILES(2)
#define SELL_WINDOW_WIDTH              12
#define SELL_WINDOW_HEIGHT             TEXT_LINES_TILES(2)
#define MONEY_WINDOW_WIDTH             10
#define MONEY_WINDOW_HEIGHT            TEXT_LINES_TILES(2)
#define POFFIN_COUNT_WINDOW_WIDTH      11
#define POFFIN_COUNT_WINDOW_HEIGHT     TEXT_LINES_TILES(2)

#define BASE_TILE_ITEM_LIST         1
#define BASE_TILE_ITEM_DESCRIPTION  (BASE_TILE_ITEM_LIST + (ITEM_LIST_WINDOW_WIDTH * ITEM_LIST_WINDOW_HEIGHT))
#define BASE_TILE_POCKET_NAMES      (BASE_TILE_ITEM_DESCRIPTION + ITEM_DESCRIPTION_WINDOW_WIDTH * ITEM_DESCRIPTION_WINDOW_HEIGHT)
#define BASE_TILE_MSG_BOX           (BASE_TILE_POCKET_NAMES + POCKET_NAMES_WINDOW_WIDTH * POCKET_NAMES_WINDOW_HEIGHT)
#define BASE_TILE_MSG_BOX_NARROW    BASE_TILE_MSG_BOX
#define BASE_TILE_POCKET_SELECTOR   (BASE_TILE_MSG_BOX + MSG_BOX_WINDOW_WIDTH * MSG_BOX_WINDOW_HEIGHT)
#define BASE_TILE_MSG_BOX_WIDE      (BASE_TILE_POCKET_SELECTOR + POCKET_SELECTOR_WINDOW_WIDTH * POCKET_SELECTOR_WINDOW_HEIGHT)
#define BASE_TILE_YES_NO            (BASE_TILE_MSG_BOX_WIDE + MSG_BOX_WIDE_WINDOW_WIDTH * MSG_BOX_WINDOW_HEIGHT)
#define BASE_TILE_SELL_COUNT_VALUE  (BASE_TILE_YES_NO + YES_NO_WINDOW_WIDTH * YES_NO_WINDOW_HEIGHT)
#define BASE_TILE_ITEM_ACTIONS_MENU BASE_TILE_SELL_COUNT_VALUE
#define BASE_TILE_MONEY             (BASE_TILE_SELL_COUNT_VALUE + SELL_WINDOW_WIDTH * SELL_WINDOW_HEIGHT)
#define BASE_TILE_POFFIN_COUNT      903
#define BASE_TILE_THROW_AWAY_COUNT  903
#define BASE_TILE_BAG_WINDOW_FRAME  (1024 - STANDARD_WINDOW_TILE_COUNT)
#define BASE_TILE_MSG_BOX_FRAME     (BASE_TILE_BAG_WINDOW_FRAME - SCROLLING_MESSAGE_BOX_TILE_COUNT)

#define DIGIT_WIDTH                 6
#define ITEM_COUNT_X_OFFSET         7
#define ITEM_COUNT_NUMBER_START_POS (ITEM_LIST_WINDOW_WIDTH * TILE_WIDTH_PIXELS - 2)
#define ITEM_COUNT_START_POS        (ITEM_COUNT_NUMBER_START_POS - 3 * DIGIT_WIDTH - ITEM_COUNT_X_OFFSET)

void DrawHMIcon(BagController *param0, u32 param1);
BOOL BagUITextPrinterCallback(TextPrinterTemplate *param0, u16 param1);

extern const WindowTemplate sYesNoMenuTemplate;

void BagUI_CreateWindows(BagController *controller)
{
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_ITEM_LIST], BG_LAYER_MAIN_2, 14, 0, ITEM_LIST_WINDOW_WIDTH, ITEM_LIST_WINDOW_HEIGHT, 3, BASE_TILE_ITEM_LIST);
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION], BG_LAYER_MAIN_0, 0, 18, ITEM_DESCRIPTION_WINDOW_WIDTH, ITEM_DESCRIPTION_WINDOW_HEIGHT, 3, BASE_TILE_ITEM_DESCRIPTION);
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_POCKET_NAMES], BG_LAYER_MAIN_2, 0, 13, POCKET_NAMES_WINDOW_WIDTH, POCKET_NAMES_WINDOW_HEIGHT, 3, BASE_TILE_POCKET_NAMES);
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_MSG_BOX], BG_LAYER_MAIN_0, 6, 19, MSG_BOX_WINDOW_WIDTH, MSG_BOX_WINDOW_HEIGHT, 11, BASE_TILE_MSG_BOX);
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_MSG_BOX_NARROW], BG_LAYER_MAIN_0, 6, 19, MSG_BOX_NARROW_WINDOW_WIDTH, MSG_BOX_WINDOW_HEIGHT, 11, BASE_TILE_MSG_BOX_NARROW);
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_POCKET_INDICATOR], BG_LAYER_MAIN_0, 0, 11, POCKET_SELECTOR_WINDOW_WIDTH, POCKET_SELECTOR_WINDOW_HEIGHT, 13, BASE_TILE_POCKET_SELECTOR);
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], BG_LAYER_MAIN_0, 2, 19, MSG_BOX_WIDE_WINDOW_WIDTH, MSG_BOX_WINDOW_HEIGHT, 11, BASE_TILE_MSG_BOX_WIDE);
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_SELL_COUNT_VALUE], BG_LAYER_MAIN_0, 19, 13, SELL_WINDOW_WIDTH, SELL_WINDOW_HEIGHT, 3, BASE_TILE_SELL_COUNT_VALUE);
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_MONEY], BG_LAYER_MAIN_0, 1, 1, MONEY_WINDOW_WIDTH, TEXT_LINES_TILES(2), 3, BASE_TILE_MONEY);
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_THROW_AWAY_COUNT], BG_LAYER_MAIN_0, 24, 19, 7, 4, 3, BASE_TILE_THROW_AWAY_COUNT);
    Window_Add(controller->bgConfig, &controller->windows[BAG_UI_WINDOW_POFFIN_COUNT], BG_LAYER_MAIN_0, 1, 12, POFFIN_COUNT_WINDOW_WIDTH, TEXT_LINES_TILES(2), 3, BASE_TILE_POFFIN_COUNT);
}

void BagUI_DeleteWindows(Window windows[NUM_BAG_UI_WINDOWS])
{
    for (u16 i = 0; i < NUM_BAG_UI_WINDOWS; i++) {
        Window_Remove(&windows[i]);
    }
}

void BagUI_LoadPocketNames(BagController *controller);

void BagUI_FreePocketNames(BagController *controller);

void BagUI_ClearPocketNameBox(BagController *controller);

void PrintPocketNameCentered(BagController *controller, String *string, u16 centerY);

void BagUI_PrintPocketNames(BagController *controller);

void *LoadPocketSelectorIcons(BagController *interface, NNSG2dCharacterData **charData);

void BagUI_DrawPocketSelectorIcon(BagController *controller, u8 pocketIndex, u8 focused);

void BagUI_DrawPocketSelectorIcons(BagController *controller);

void BufferPocketSlotItemName(BagController *controller, u32 slotIdx, u32 templateParamIdx);

void BufferPocketSlotItemNamePlural(BagController *controller, u32 slotIdx, u32 templateParamIdx);

void BagUI_PrintItemDescription(BagController *controller, u16 item);

void BagUI_PrintTMHMMoveStats(BagController *controller, u16 item);

void BagUI_LoadItemCountStrings(BagController *controller);

void BagUI_FreeItemCountStrings(BagController *controller);

void BagUI_PrintItemCount(BagController *controller, u16 count, u16 yOffset, u32 color);

void BagUI_PrintTMHMNumber(BagController *controller, BagItem *itemSlot, u32 yOffset);

void BagUI_PrintBerryNumber(BagController *controller, BagItem *itemSlot, u32 yOffset);

void *LoadBagUIItemEntrySprites(BagController *controller, NNSG2dCharacterData **charData);

void DrawHMIcon(BagController *controller, u32 yOffset);

void BagUI_PrintCloseBagEntry(BagController *controller, u32 yOffset);

void BagUI_DrawRegisteredIcon(BagController *controller, u32 yOffset);

void BagUI_LoadItemActionStrings(BagController *controller);

void BagUI_FreeItemActionStrings(BagController *param0);

void BagUI_ShowItemActionsMenu(BagController *controller, u8 *actions, u8 numActions);

void BagUI_CloseItemActionsMenu(BagController *controller);

void BagUI_PrintMovingItemMsg(BagController *controller);

void BagUI_ShowItemTrashWindows(BagController *controller);

void BagUI_PrintItemTrashCount(BagController *controller);

void BagUI_CloseItemTrashWindows(BagController *controller);

void BagUI_PrintConfirmItemTrashMsg(BagController *controller);

u8 BagUI_PrintStrBufferToWideMsgBox(BagController *interface);

BOOL BagUITextPrinterCallback(TextPrinterTemplate *template, u16 param1);

void BagUI_ShowYesNoMenu(BagController *controller);

void BagUI_PrintSellCountAndValue(BagController *controller, u8 skipFrame);

void BagUI_PrintMoney(BagController *controller, u8 skipLabel);

void BagUI_DrawPoffinCountMsgBox(BagController *controller);
