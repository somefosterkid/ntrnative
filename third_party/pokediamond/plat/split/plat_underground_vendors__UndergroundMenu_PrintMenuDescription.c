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


void UndergroundMenu_PrintMenuDescription(UndergroundMenu *menu, int bankEntry)
{
    Window_Add(menu->fieldSystem->bgConfig, &menu->menuDescriptionWindow, BG_LAYER_MAIN_3, 1, 1, 7, 4, 13, 51);
    Window_DrawStandardFrame(&menu->menuDescriptionWindow, TRUE, BASE_TILE_STANDARD_WINDOW_FRAME, 11);

    Window_FillTilemap(&menu->menuDescriptionWindow, 15);
    Window_CopyToVRAM(&menu->menuDescriptionWindow);

    MessageLoader_GetString(UndergroundTextPrinter_GetMessageLoader(UndergroundMan_GetMiscTextPrinter()), bankEntry, menu->string);
    Text_AddPrinterWithParams(&menu->menuDescriptionWindow, FONT_SYSTEM, menu->string, 1, 1, TEXT_SPEED_INSTANT, NULL); // D/P: no Window_ScheduleCopyToVRAM
}
