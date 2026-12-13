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


void DecorationMenu_PrintOptionDescription(ListMenu *unused, u32 index, u8 unused2);

void DecorationMenu_InitMenu(DecorationMenu *menu)
{
    ListMenuTemplate template;
    int optionCountMinusOne = 3;
    int maxDisplay = 4;

    menu->menuOptions = StringList_New(optionCountMinusOne + 1, HEAP_ID_FIELD1);

    int primaryWindowTileSize = 12 * maxDisplay * 2;
    int secondaryWindowTileSize = 14;

    Window_Add(menu->fieldSystem->bgConfig, &menu->primaryWindow, BG_LAYER_MAIN_3, 19, 3, 12, maxDisplay * 2, 13, DP_BASE_TILE_MESSAGE_WINDOW - primaryWindowTileSize);
    Window_Add(menu->fieldSystem->bgConfig, &menu->secondaryWindow, BG_LAYER_MAIN_3, 1, 1, 7, 2, 13, DP_BASE_TILE_MESSAGE_WINDOW - (primaryWindowTileSize + secondaryWindowTileSize));

    Window_DrawStandardFrame(&menu->primaryWindow, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);
    Window_DrawStandardFrame(&menu->secondaryWindow, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);

    const int optionBankEntries[4] = {
        UndergroundBaseDecoration_Text_Decorate,
        UndergroundBaseDecoration_Text_PutAway,
        UndergroundBaseDecoration_Text_MoveGoods,
        UndergroundBaseDecoration_Text_Cancel,
    };

    MessageLoader *loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_BASE_DECORATION, HEAP_ID_FIELD1);

    Window_FillTilemap(&menu->secondaryWindow, 15);
    String *string = MessageLoader_GetNewString(loader, UndergroundBaseDecoration_Text_Decor);
    Text_AddPrinterWithParams(&menu->secondaryWindow, FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
    String_Free(string);

    for (int i = 0; i < optionCountMinusOne + 1; i++) {
        StringList_AddFromMessageBank(menu->menuOptions, loader, optionBankEntries[i], i);
    }

    MessageLoader_Free(loader);

    template = sListMenuTemplate;
    template.count = optionCountMinusOne + 1;
    template.maxDisplay = maxDisplay;
    template.choices = menu->menuOptions;
    template.window = &menu->primaryWindow;
    template.cursorCallback = DecorationMenu_PrintOptionDescription;

    menu->listMenu = ListMenu_New(&template, *menu->startListPos, *menu->startCursorPos, HEAP_ID_FIELD1);
    Window_CopyToVRAM(&menu->primaryWindow);
    Window_CopyToVRAM(&menu->secondaryWindow);
    menu->state = DECORATION_MENU_STATE_MAIN;
}
