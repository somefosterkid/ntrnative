#include "pch/global_pch.h"
#include "underground/vendors.h"

#include <nitro.h>
#include <string.h>

#include "constants/field_base_tiles.h"
#include "generated/goods.h"
#include "generated/sphere_types.h"
#include "generated/traps.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "underground/item_list_menu.h"
#include "underground/manager.h"
#include "underground/menus.h"
#include "underground/text_printer.h"
#include "underground/trap_prices.h"
#include "underground/treasure_prices.h"

#include "bg_window.h"
#include "comm_player_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "field_system.h"
#include "goods.h"
#include "heap.h"
#include "list_menu.h"
#include "map_header_data.h"
#include "map_object.h"
#include "menu.h"
#include "message.h"
#include "pokedex.h"
#include "render_window.h"
#include "savedata.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "underground.h"

#include "res/text/bank/underground_npcs.h"

#define DP_BASE_TILE_MESSAGE_WINDOW (BASE_TILE_STANDARD_WINDOW_FRAME - 64 - MESSAGE_WINDOW_TILE_COUNT) // 0x32D; Platinum: BASE_TILE_MESSAGE_WINDOW (0x237)
#define DP_TEXT_BANK_UNDERGROUND_GOODS 567 // Platinum: 626
#define DP_TEXT_BANK_UNDERGROUND_ITEMS 569 // Platinum: 628
#define DP_TEXT_BANK_UNDERGROUND_TRAPS 571 // Platinum: 630


#define TRAP_VENDOR_OPTIONS_START UndergroundNPCs_Text_GetTrap
#define GOOD_VENDOR_OPTIONS_START UndergroundNPCs_Text_GetGoods

#define RESULT_SPHERE_TOO_SMALL  0xFFFB
#define RESULT_BAG_FULL          0xFFFC
#define RESULT_WRONG_SPHERE_TYPE 0xFFFD

enum VendorType {
    VENDOR_TYPE_GOODS = 0,
    VENDOR_TYPE_TRAPS,
    VENDOR_TYPE_TREASURES,
};

enum ShopMenuState {
    SHOP_MENU_STATE_INTRO_MESSAGE = 0,
    SHOP_MENU_STATE_WAIT_FOR_TEXT,
    SHOP_MENU_STATE_INIT_OPTIONS_MENU,
    SHOP_MENU_STATE_OPTIONS_MENU,
    SHOP_MENU_STATE_INIT_BUY_MENU,
    SHOP_MENU_STATE_BUY_MENU,
    SHOP_MENU_STATE_BUY_WAIT_FOR_TEXT,
    SHOP_MENU_STATE_INIT_PAY_MENU,
    SHOP_MENU_STATE_PAY_MENU,
    SHOP_MENU_STATE_BUY_SUCCESS,
    SHOP_MENU_STATE_END_TRANSACTION,
    SHOP_MENU_STATE_11_UNUSED,
    SHOP_MENU_STATE_INIT_SELL_MENU,
    SHOP_MENU_STATE_SELL_MENU,
    SHOP_MENU_STATE_INIT_CONFIRM_SELL_MENU,
    SHOP_MENU_STATE_CONFIRM_SELL,
    SHOP_MENU_STATE_SELL_SUCCESS,
    SHOP_MENU_STATE_EXIT_MESSAGE,
    SHOP_MENU_STATE_EXIT_AFTER_TEXT,
};

typedef struct UndergroundVendor {
    u16 vendorType;
    u16 x;
    u16 z;
} UndergroundVendor;

void UndergroundVendors_DrawPriceWindow(UndergroundMenu *menu);
void UndergroundVendors_FreeMenu(UndergroundMenu *menu);

extern UndergroundVendor sUndergroundVendors[20];

extern const WindowTemplate sYesNoWindowTemplate;


int UndergroundVendors_GetItemAtInventorySlot(int slot, void *menu);
void UndergroundVendors_PrintItemDescriptionAndBuyPrice(ListMenu *listMenu, u32 index, u8 onInit);

void UndergroundVendors_InitBuyMenu(UndergroundMenu *menu)
{
    const int optionCount = SHOP_INVENTORY_SIZE + 1;

    UndergroundMenu_EraseCurrentMenu(menu);
    menu->menuOptions = StringList_New(optionCount, HEAP_ID_FIELD1);

    Window_Add(menu->fieldSystem->bgConfig, &menu->primaryWindow, BG_LAYER_MAIN_3, 19, 3, 12, optionCount * 2, 13, 769); // D/P base tile; Platinum: BASE_TILE_MESSAGE_WINDOW - 12 * 6 - 12 * 12
    Window_DrawStandardFrame(&menu->primaryWindow, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);

    MessageLoader *loader;

    if (menu->vendorType == VENDOR_TYPE_TRAPS) {
        loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_TRAPS, HEAP_ID_FIELD1);
        UndergroundTextPrinter_ChangeMessageLoaderBank(UndergroundMan_GetItemNameTextPrinter(), DP_TEXT_BANK_UNDERGROUND_TRAPS, MSG_LOADER_PRELOAD_ENTIRE_BANK);
    } else if (menu->vendorType == VENDOR_TYPE_GOODS) {
        loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_GOODS, HEAP_ID_FIELD1);
        UndergroundTextPrinter_ChangeMessageLoaderBank(UndergroundMan_GetItemNameTextPrinter(), DP_TEXT_BANK_UNDERGROUND_GOODS, MSG_LOADER_PRELOAD_ENTIRE_BANK);
    } else {
        loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_ITEMS, HEAP_ID_FIELD1);
        UndergroundTextPrinter_ChangeMessageLoaderBank(UndergroundMan_GetItemNameTextPrinter(), DP_TEXT_BANK_UNDERGROUND_ITEMS, MSG_LOADER_PRELOAD_ENTIRE_BANK);
    }

    for (int i = 0; i < optionCount - 1; i++) {
        StringList_AddFromMessageBank(menu->menuOptions, loader, menu->shopInventory[i], i);
    }

    StringList_AddFromMessageBank(menu->menuOptions, loader, 0, MENU_CANCEL);
    MessageLoader_Free(loader);

    ListMenuTemplate template;
    MI_CpuCopy8(UndergroundTextPrinter_GetListMenuTemplate(), &template, sizeof(ListMenuTemplate));

    template.choices = menu->menuOptions;
    template.window = &menu->primaryWindow;
    template.count = optionCount;
    template.maxDisplay = optionCount;
    template.cursorCallback = UndergroundVendors_PrintItemDescriptionAndBuyPrice;
    template.parent = menu;

    menu->getItem = UndergroundVendors_GetItemAtInventorySlot;
    menu->listMenuListPos = UndergroundMan_GetStoredListPos(UNDERGROUND_MENU_KEY_BUY_GOODS + menu->vendorType);
    menu->listMenuCursorPos = UndergroundMan_GetStoredCursorPos(UNDERGROUND_MENU_KEY_BUY_GOODS + menu->vendorType);
    menu->listMenuPos = menu->listMenuCursorPos;

    UndergroundMenu_MoveListCursorPosInBounds(menu, template.maxDisplay, template.count);
    menu->listMenu = ListMenu_New(&template, menu->listMenuListPos, menu->listMenuCursorPos, HEAP_ID_FIELD1);
    Window_CopyToVRAM(&menu->primaryWindow);
}
