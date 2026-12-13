#include "pch/global_pch.h"
#include "underground/decoration_menu.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"

#include "field/field_system.h"
#include "underground/item_list_menu.h"
#include "underground/manager.h"
#include "underground/text_printer.h"

#include "bg_window.h"
#include "heap.h"
#include "list_menu.h"
#include "message.h"
#include "render_window.h"
#include "scroll_prompts.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "text.h"
#include "underground.h"

#include "res/text/bank/underground_base_decoration.h"
#include "res/text/bank/underground_goods.h"

#define DP_BASE_TILE_MESSAGE_WINDOW (BASE_TILE_STANDARD_WINDOW_FRAME - 64 - MESSAGE_WINDOW_TILE_COUNT) // 0x32D; Platinum: BASE_TILE_MESSAGE_WINDOW (0x237)
#define DP_TEXT_BANK_UNDERGROUND_BASE_DECORATION 578 // Platinum: 637
#define DP_TEXT_BANK_UNDERGROUND_GOODS 567 // Platinum: 626


#define UNDERGROUND_GOOD_DESCRIPTIONS_START UndergroundGoods_Text_CloseDescription

enum DecorationMenuState {
    DECORATION_MENU_STATE_INIT = 0,
    DECORATION_MENU_STATE_MAIN,
    DECORATION_MENU_STATE_OPTION_SELECTED,
};

enum DecorationGoodsMenuState {
    DECORATION_GOODS_MENU_STATE_INIT = 0,
    DECORATION_GOODS_MENU_STATE_MAIN,
    DECORATION_GOODS_MENU_STATE_OPTION_SELECTED,
};

void DecorationMenu_InitMenu(DecorationMenu *menu);
void DecorationMenu_HandleInput(DecorationMenu *menu);
void DecorationMenu_Clear(DecorationMenu *menu);
void DecorationGoodsMenu_InitMenu(DecorationGoodsMenu *menu);
void DecorationGoodsMenu_HandleInput(DecorationGoodsMenu *menu);
void DecorationGoodsMenu_Clear(DecorationGoodsMenu *menu);
void DecorationGoodsMenu_UpdateScrollPrompts(ScrollPrompts *scrollPrompts, u16 listPos, u16 count, u16 maxDisplay);
void DecorationMenu_UpdateCursorPos(DecorationMenu *menu);

extern const ListMenuTemplate sListMenuTemplate;


void DecorationGoodsMenu_ColorPlacedGoods(ListMenu *listMenu, u32 value, u8 unused);
void DecorationGoodsMenu_PrintGoodDescription(ListMenu *listMenu, u32 value, u8 unused);

void DecorationGoodsMenu_InitMenu(DecorationGoodsMenu *menu)
{
    Underground *underground = SaveData_GetUnderground(menu->fieldSystem->saveData);
    int goodsCount = Underground_GetGoodsCountPC(underground);
    menu->goodsCount = goodsCount;
    int maxDisplay = goodsCount + 1;

    if (maxDisplay > 7) {
        maxDisplay = 7;
    }

    menu->menuOptions = StringList_New(goodsCount + 1, HEAP_ID_FIELD1);

    int primaryWindowTileSize = 168;
    int secondaryWindowTileSize = 32;

    Window_Add(menu->fieldSystem->bgConfig, &menu->primaryWindow, BG_LAYER_MAIN_3, 19, 3, 12, maxDisplay * 2, 13, DP_BASE_TILE_MESSAGE_WINDOW - primaryWindowTileSize);
    Window_Add(menu->fieldSystem->bgConfig, &menu->secondaryWindow, BG_LAYER_MAIN_3, 1, 1, 8, 4, 13, DP_BASE_TILE_MESSAGE_WINDOW - (primaryWindowTileSize + secondaryWindowTileSize));
    Window_DrawStandardFrame(&menu->primaryWindow, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);
    Window_DrawStandardFrame(&menu->secondaryWindow, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);

    MessageLoader *goodsLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_GOODS, HEAP_ID_FIELD1);
    MessageLoader *baseDecorationLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_BASE_DECORATION, HEAP_ID_FIELD1);

    Window_FillTilemap(&menu->secondaryWindow, 15);

    String *goodsSetMessage = MessageLoader_GetNewString(baseDecorationLoader, UndergroundBaseDecoration_Text_GoodsSet);
    String *fmtString = MessageLoader_GetNewString(baseDecorationLoader, UndergroundBaseDecoration_Text_GoodsSetTemplate);
    String *goodsSetNumbers = String_Init(6, HEAP_ID_FIELD1);

    Text_AddPrinterWithParams(&menu->secondaryWindow, FONT_SYSTEM, goodsSetMessage, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
    StringTemplate *strTemplate = StringTemplate_Default(HEAP_ID_FIELD1);

    StringTemplate_SetNumber(strTemplate, 0, menu->currentPlacedGoods, 2, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    StringTemplate_SetNumber(strTemplate, 1, menu->maxPlacedGoods, 2, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    StringTemplate_Format(strTemplate, goodsSetNumbers, fmtString);
    Text_AddPrinterWithParams(&menu->secondaryWindow, FONT_SYSTEM, goodsSetNumbers, 0, 16, TEXT_SPEED_NO_TRANSFER, NULL);

    StringTemplate_Free(strTemplate);
    String_Free(goodsSetMessage);
    String_Free(fmtString);
    String_Free(goodsSetNumbers);

    MessageLoader_Free(baseDecorationLoader);

    int i;
    int option;
    for (i = 0; i < goodsCount; i++) {
        enum Good goodID = Underground_GetGoodAtSlotPC(underground, i);
        BOOL isPlaced = Underground_IsGoodAtSlotPlacedInBase(underground, i);
        option = (i << 1) + (u8)(!isPlaced ? 1 : 0);

        StringList_AddFromMessageBank(menu->menuOptions, goodsLoader, goodID, option);
    }

    option = (i << 1) + 1;

    StringList_AddFromMessageBank(menu->menuOptions, goodsLoader, UndergroundGoods_Text_Exit, option);
    MessageLoader_Free(goodsLoader);

    UndergroundTextPrinter_ChangeMessageLoaderBank(UndergroundMan_GetItemNameTextPrinter(), DP_TEXT_BANK_UNDERGROUND_GOODS, MSG_LOADER_PRELOAD_ENTIRE_BANK);

    ListMenuTemplate listTemplate = sListMenuTemplate;
    listTemplate.printCallback = DecorationGoodsMenu_ColorPlacedGoods;
    listTemplate.count = goodsCount + 1;
    listTemplate.maxDisplay = maxDisplay;
    listTemplate.choices = menu->menuOptions;
    listTemplate.window = &menu->primaryWindow;
    listTemplate.cursorCallback = DecorationGoodsMenu_PrintGoodDescription;
    listTemplate.parent = underground;

    menu->itemListMenu = UndergroundItemListMenu_New(&listTemplate, *menu->startListPos, *menu->startCursorPos, HEAP_ID_FIELD1, Underground_MoveGoodPC, underground, TRUE);

    Window_CopyToVRAM(&menu->primaryWindow);
    Window_CopyToVRAM(&menu->secondaryWindow);

    menu->scrollPrompts = ScrollPrompts_New(HEAP_ID_FIELD1);

    ScrollPrompts_SetPosition(menu->scrollPrompts, 200, 26, 134);
    ScrollPrompts_SetDrawFlag(menu->scrollPrompts, SCROLL_PROMPT_TOP_ARROW, FALSE);
    ScrollPrompts_SetDrawFlag(menu->scrollPrompts, SCROLL_PROMPT_BOTTOM_ARROW, FALSE);

    menu->state = DECORATION_GOODS_MENU_STATE_MAIN;
}
