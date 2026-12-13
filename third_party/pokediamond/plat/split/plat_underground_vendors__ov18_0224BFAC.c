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

void UndergroundVendors_InitTrapsVendorInventory(UndergroundMenu *menu, int vendorIndex)
{
    Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(menu->fieldSystem));

    MATHRandContext16 rand;
    MATH_InitRand16(&rand, Underground_GetRandomSeed(underground) + vendorIndex);

    int trapID; // doesn't match if declared as enum Trap

    for (int i = 0; i < SHOP_INVENTORY_SIZE; i++) {
        if (i == 0) {
            trapID = TRAP_DIGGER_DRILL;
        } else {
            trapID = MATH_Rand16(&rand, TRAP_MAX - 1) + 1;
        }

        for (int j = 0; j < i; j++) {
            if (menu->shopInventory[j] == trapID) {
                trapID = TRAP_NONE;
            }
        }

        if (trapID == TRAP_NONE) {
            i--;
            continue;
        }

        int maxSize; // needs to be declared before below variable to match
        int minSize = Trap_GetSpherePriceMinSize(trapID);
        maxSize = Trap_GetSpherePriceMaxSize(trapID);

        if (minSize == 0 && maxSize == 0) {
            i--;
            continue;
        }

        menu->shopInventory[i] = trapID;
        menu->shopPriceTypes[i] = Trap_GetSpherePriceType(trapID);

        if (menu->shopPriceTypes[i] == RANDOM_SPHERE_TYPE) {
            menu->shopPriceTypes[i] = MATH_Rand16(&rand, SPHERE_MAX - 1) + 1;
        }

        menu->shopPriceSizes[i] = MATH_Rand16(&rand, maxSize - minSize) + minSize;
    }
}

void UndergroundVendors_InitGoodsVendorInventory(UndergroundMenu *menu, int vendorIndex)
{
    MATHRandContext16 rand;
    int maxSize, minSize;
    SaveData *saveData = FieldSystem_GetSaveData(menu->fieldSystem);
    Underground *underground = SaveData_GetUnderground(saveData);
    BOOL natDexObtained = Pokedex_IsNationalDexObtained(SaveData_GetPokedex(saveData));

    MATH_InitRand16(&rand, Underground_GetRandomSeed(underground) + vendorIndex);

    for (int i = 0; i < SHOP_INVENTORY_SIZE; i++) {
        enum Good goodID = MATH_Rand16(&rand, UG_GOOD_MAX - 1) + 1;

        for (int j = 0; j < i; j++) {
            if (menu->shopInventory[j] == goodID) {
                goodID = UG_GOOD_NONE;
            }
        }

        if (goodID == UG_GOOD_NONE) {
            i--;
            continue;
        }

        menu->shopInventory[i] = goodID;
        menu->shopPriceTypes[i] = Good_GetSpherePriceType(goodID);

        if (!natDexObtained && Good_IsNatDexRequired(goodID) == TRUE) {
            i--;
            continue;
        }

        if (menu->shopPriceTypes[i] == SPHERE_NONE) {
            i--;
            continue;
        } else if (menu->shopPriceTypes[i] == RANDOM_SPHERE_TYPE) {
            menu->shopPriceTypes[i] = MATH_Rand16(&rand, SPHERE_MAX - 1) + 1;
        }

        minSize = Good_GetSpherePriceMinSize(goodID);
        maxSize = Good_GetSpherePriceMaxSize(goodID);

        menu->shopPriceSizes[i] = MATH_Rand16(&rand, maxSize - minSize) + minSize;
    }
}

int UndergroundVendors_TryBuyItem(UndergroundMenu *menu, int itemSlot, int sphereSlot)
{
    BOOL itemAdded = FALSE;
    Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(menu->fieldSystem));

    if (menu->shopPriceTypes[itemSlot] != UndergroundMenu_GetSphereTypeAtSlot(sphereSlot, menu)) {
        return RESULT_WRONG_SPHERE_TYPE;
    }

    if (menu->shopPriceSizes[itemSlot] > UndergroundMenu_GetSphereSizeAtSlot(sphereSlot, menu)) {
        return RESULT_SPHERE_TOO_SMALL;
    }

    if (menu->vendorType == VENDOR_TYPE_TRAPS) {
        itemAdded = Underground_TryAddTrap(underground, menu->shopInventory[itemSlot]);
    } else if (menu->vendorType == VENDOR_TYPE_GOODS) {
        itemAdded = Underground_TryAddGoodBag(underground, menu->shopInventory[itemSlot]);
    } else if (menu->vendorType == VENDOR_TYPE_TREASURES) {
        itemAdded = Underground_TryAddTreasure(underground, menu->shopInventory[itemSlot]);
    }

    if (itemAdded) {
        Underground_RemoveSphereAtSlot(underground, sphereSlot);
    } else {
        return RESULT_BAG_FULL;
    }

    return menu->shopInventory[itemSlot];
}

void *UndergroundVendors_InitVendorOptionsMenu(UndergroundMenu *menu);

void UndergroundVendors_PrintItemDescriptionAndBuyPrice(ListMenu *listMenu, u32 index, u8 onInit);

void UndergroundVendors_PrintItemDescriptionAndSellPrice(ListMenu *listMenu, u32 index, u8 onInit);

int UndergroundVendors_GetItemAtInventorySlot(int slot, void *menu);

void UndergroundVendors_InitBuyMenu(UndergroundMenu *menu);

void UndergroundVendors_EraseCurrentMenu(UndergroundMenu *menu, BOOL unused);

void UndergroundVendors_PrintConfirmSellPrompt(int slot, UndergroundMenu *menu);

u32 UndergroundVendors_TrySellItem(UndergroundMenu *menu);

int UndergroundVendors_ReturnFFFE(void *unused);

void UndergroundVendors_FreeMenu(UndergroundMenu *menu);

void *UndergroundVendors_ReturnNull(int unused0, FieldSystem *unused1, int unused2);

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
