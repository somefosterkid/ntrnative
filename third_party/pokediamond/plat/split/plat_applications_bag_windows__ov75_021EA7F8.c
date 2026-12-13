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

void BagUI_CreateWindows(BagController *controller);

void BagUI_DeleteWindows(Window windows[NUM_BAG_UI_WINDOWS]);

void BagUI_LoadPocketNames(BagController *controller);

void BagUI_FreePocketNames(BagController *controller)
{
    for (u16 i = 0; i < POCKET_MAX; i++) {
        String_Free(controller->pocketNames[i]);
    }
}

void BagUI_ClearPocketNameBox(BagController *controller)
{
    for (u16 i = 0; i < 12; i++) {
        Bg_FillTilemapRect(controller->bgConfig, BG_LAYER_MAIN_2, BASE_TILE_POCKET_NAMES + 12 + i, i, 13, 1, 1, 3);
        Bg_FillTilemapRect(controller->bgConfig, BG_LAYER_MAIN_2, BASE_TILE_POCKET_NAMES + POCKET_NAMES_WINDOW_WIDTH + 12 + i, i, 13 + 1, 1, 1, 3);
    }
}

void PrintPocketNameCentered(BagController *controller, String *string, u16 centerY)
{
    u32 stringWidth = Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    Text_AddPrinterWithParamsAndColor(&controller->windows[BAG_UI_WINDOW_POCKET_NAMES], FONT_SYSTEM, string, centerY - stringWidth / 2, 2, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
}

void BagUI_PrintPocketNames(BagController *controller)
{
    Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_POCKET_NAMES], 0);

    BagPocketSelector *pocketSelector = &controller->pocketSelector;
    String *currentPocketName = controller->pocketNames[controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType];
    String *nextPocketName = controller->pocketNames[controller->bagCtx->accessiblePockets[pocketSelector->nextPocket].pocketType];

    u16 curPocketNamePos;
    if (pocketSelector->nextPocketDirection == 0) {
        curPocketNamePos = 96 + 50 + 12 * pocketSelector->animFrame;
        PrintPocketNameCentered(controller, nextPocketName, curPocketNamePos - 96);
    } else {
        curPocketNamePos = 96 + 50 - 12 * pocketSelector->animFrame;
        PrintPocketNameCentered(controller, nextPocketName, curPocketNamePos + 96);
    }

    PrintPocketNameCentered(controller, currentPocketName, curPocketNamePos);
    Window_LoadTiles(&controller->windows[BAG_UI_WINDOW_POCKET_NAMES]);
}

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
