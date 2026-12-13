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

void UndergroundVendors_InitTrapsVendorInventory(UndergroundMenu *menu, int vendorIndex);

void UndergroundVendors_InitGoodsVendorInventory(UndergroundMenu *menu, int vendorIndex);

int UndergroundVendors_TryBuyItem(UndergroundMenu *menu, int itemSlot, int sphereSlot);

void *UndergroundVendors_InitVendorOptionsMenu(UndergroundMenu *menu);

void UndergroundVendors_PrintItemDescriptionAndBuyPrice(ListMenu *listMenu, u32 index, u8 onInit);

void UndergroundVendors_PrintItemDescriptionAndSellPrice(ListMenu *listMenu, u32 index, u8 onInit);

int UndergroundVendors_GetItemAtInventorySlot(int slot, void *menu);

void UndergroundVendors_InitBuyMenu(UndergroundMenu *menu);

void UndergroundVendors_EraseCurrentMenu(UndergroundMenu *menu, BOOL unused)
{
    if (Window_IsInUse(&menu->secondaryWindow)) {
        Window_EraseStandardFrame(&menu->secondaryWindow, TRUE);
        Window_Remove(&menu->secondaryWindow);
    }

    UndergroundMenu_EraseCurrentMenu(menu);
}

void UndergroundVendors_PrintConfirmSellPrompt(int slot, UndergroundMenu *menu)
{
    if (menu->vendorType == VENDOR_TYPE_TRAPS) {
        enum Trap trapID = UndergroundMenu_GetTrapAtSlot(slot, menu);
        UndergroundVendors_SetTrapNameForPrinter(2, trapID);
    } else if (menu->vendorType == VENDOR_TYPE_GOODS) {
        enum Good goodID = UndergroundMenu_GetGoodAtSlotBag(slot, menu);
        UndergroundVendors_SetGoodNameForPrinter(2, goodID);
    } else {
        int treasureID = UndergroundMenu_GetTreasureAtSlot(slot, menu);
        UndergroundVendors_SetTreasureNameForPrinter(2, treasureID);
    }

    UndergroundVendors_SetTreasureNameForPrinter(4, menu->shopPriceTypes[0]);
    UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_ConfirmTradePrompt);
}

u32 UndergroundVendors_TrySellItem(UndergroundMenu *menu)
{
    Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(menu->fieldSystem));

    if (UndergroundInventory_TryAddSphere(menu->shopPriceTypes[0], menu->shopPriceSizes[0])) {
        if (menu->vendorType == VENDOR_TYPE_TRAPS) {
            Underground_RemoveTrapAtSlot(underground, menu->shopSelection);
        } else if (menu->vendorType == VENDOR_TYPE_GOODS) {
            Underground_RemoveGoodAtSlotBag(underground, menu->shopSelection);
        } else if (menu->vendorType == VENDOR_TYPE_TREASURES) {
            Underground_RemoveTreasureAtSlot(underground, menu->shopSelection);
        }

        return menu->shopPriceTypes[0];
    }

    return RESULT_BAG_FULL;
}

int UndergroundVendors_ReturnFFFE(void *unused)
{
    return 0xFFFE;
}

void UndergroundVendors_FreeMenu(UndergroundMenu *menu)
{
    String_Free(menu->string);
    String_Free(menu->fmtString);
    StringTemplate_Free(menu->template);
    Heap_Free(menu);
}

void *UndergroundVendors_ReturnNull(int unused0, FieldSystem *unused1, int unused2)
{
    return NULL;
}

int UndergroundVendors_PrintNPCMessage(int bankEntry);

void UndergroundVendors_EraseMessageBoxWindow(void);

void UndergroundVendors_SetTreasureNameForPrinter(int index, int treasureID);

void UndergroundVendors_SetTrapNameForPrinter(int index, enum Trap trapID);

void UndergroundVendors_SetGoodNameForPrinter(int index, enum Good goodID);

void UndergroundVendors_DrawPriceWindow(UndergroundMenu *menu);

void UndergroundMenu_PrintMenuDescription(UndergroundMenu *menu, int bankEntry);

void UndergroundMenu_RemoveDescriptionWindow(UndergroundMenu *menu);

void UndergroundMenu_RemoveDescriptionWindowInstant(UndergroundMenu *menu);

int UndergroundVendors_FindVendorAtCoordinates(int x, int z, int *outIndex);

void UndergroundVendors_ShopMenuTask(SysTask *sysTask, void *data);

void UndergroundVendors_StartShopMenuTask(FieldSystem *fieldSystem);
