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


void *UndergroundVendors_InitVendorOptionsMenu(UndergroundMenu *menu);

void ListMenuCopyToVram(ListMenu *menu); // D/P only (Platinum dropped it)

void UndergroundVendors_PrintItemDescriptionAndBuyPrice(ListMenu *listMenu, u32 index, u8 onInit)
{
    UndergroundMenu *menu = (UndergroundMenu *)ListMenu_GetAttribute(listMenu, LIST_MENU_PARENT);

    if (onInit) {
        ListMenuCopyToVram(listMenu);
    }

    Window_FillTilemap(&menu->secondaryWindow, 15);
    MessageLoader_GetString(UndergroundTextPrinter_GetMessageLoader(UndergroundMan_GetMiscTextPrinter()), UndergroundNPCs_Text_RequiredSphere + menu->isSelling, menu->string);
    Text_AddPrinterWithParams(&menu->secondaryWindow, FONT_SYSTEM, menu->string, 1, 1, TEXT_SPEED_INSTANT, NULL);

    if (index != MENU_CANCEL) {
        StringTemplate_SetUndergroundItemName(menu->template, 2, menu->shopPriceTypes[index]);
        StringTemplate_SetNumber(menu->template, 6, menu->shopPriceSizes[index], 2, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        MessageLoader_GetString(UndergroundTextPrinter_GetMessageLoader(UndergroundMan_GetMiscTextPrinter()), UndergroundNPCs_Text_SphereTemplate, menu->string);
        StringTemplate_Format(menu->template, menu->fmtString, menu->string);
        Text_AddPrinterWithParams(&menu->secondaryWindow, FONT_SYSTEM, menu->fmtString, 1, 17, TEXT_SPEED_INSTANT, NULL);
    }

    // make sure we have the right type of -2
    if (index == MENU_CANCEL) {
        index = MENU_CANCEL;
    }

    if (menu->vendorType == VENDOR_TYPE_TRAPS) {
        UndergroundMenu_PrintTrapDescription(listMenu, index, onInit);
    } else if (menu->vendorType == VENDOR_TYPE_GOODS) {
        UndergroundMenu_PrintGoodDescription(listMenu, index, onInit);
    } else {
        UndergroundMenu_PrintTreasureDescription(listMenu, index, onInit);
    }
}

void UndergroundVendors_PrintItemDescriptionAndSellPrice(ListMenu *listMenu, u32 index, u8 onInit)
{
    MATHRandContext16 rand;
    UndergroundMenu *menu = (UndergroundMenu *)ListMenu_GetAttribute(listMenu, LIST_MENU_PARENT);
    Underground *underground = SaveData_GetUnderground(FieldSystem_GetSaveData(menu->fieldSystem));
    int minSize, maxSize;
    enum SphereType sphereType = SPHERE_NONE, sphereSize;

    Window_FillTilemap(&menu->secondaryWindow, 15);

    if (onInit) {
        ListMenuCopyToVram(listMenu);
    }

    if (index != MENU_CANCEL) {
        if (menu->vendorType == VENDOR_TYPE_TRAPS) {
            const enum Trap trapID = UndergroundMenu_GetTrapAtSlot(index, menu);
            MATH_InitRand16(&rand, Underground_GetRandomSeed(underground) + menu->vendorIndex + trapID);
            sphereType = Trap_GetSpherePriceType(trapID);

            if (sphereType == RANDOM_SPHERE_TYPE) {
                sphereType = MATH_Rand16(&rand, SPHERE_MAX - 1) + 1;
            }

            minSize = Trap_GetSpherePriceMinSize(trapID);
            maxSize = Trap_GetSpherePriceMaxSize(trapID);
            sphereSize = MATH_Rand16(&rand, maxSize - minSize) + minSize;
            sphereSize /= 2;
        } else if (menu->vendorType == VENDOR_TYPE_GOODS) {
            const enum Good goodID = UndergroundMenu_GetGoodAtSlotBag(index, menu);
            MATH_InitRand16(&rand, Underground_GetRandomSeed(underground) + menu->vendorIndex + goodID);
            sphereType = Good_GetSpherePriceType(goodID);

            if (sphereType == RANDOM_SPHERE_TYPE) {
                sphereType = MATH_Rand16(&rand, SPHERE_MAX - 1) + 1;
            }

            minSize = Good_GetSpherePriceMinSize(goodID);
            maxSize = Good_GetSpherePriceMaxSize(goodID);
            sphereSize = MATH_Rand16(&rand, maxSize - minSize) + minSize;
            sphereSize /= 2;
        } else {
            const int treasureID = UndergroundMenu_GetTreasureAtSlot(index, menu);
            MATH_InitRand16(&rand, Underground_GetRandomSeed(underground) + menu->vendorIndex + treasureID);
            sphereType = Treasure_GetSpherePriceType(treasureID);

            if (sphereType == RANDOM_SPHERE_TYPE) {
                sphereType = MATH_Rand16(&rand, SPHERE_MAX - 1) + 1;
            }

            minSize = Treasure_GetSpherePriceMinSize(treasureID);
            maxSize = Treasure_GetSpherePriceMaxSize(treasureID);
            sphereSize = MATH_Rand16(&rand, maxSize - minSize) + minSize;
        }
    }

    MessageLoader_GetString(UndergroundTextPrinter_GetMessageLoader(UndergroundMan_GetMiscTextPrinter()), UndergroundNPCs_Text_RequiredSphere + menu->isSelling, menu->string);
    Text_AddPrinterWithParams(&menu->secondaryWindow, FONT_SYSTEM, menu->string, 1, 1, TEXT_SPEED_INSTANT, NULL);

    if (index != MENU_CANCEL) {
        if (sphereType != SPHERE_NONE) {
            StringTemplate_SetUndergroundItemName(menu->template, 2, sphereType);
            StringTemplate_SetNumber(menu->template, 6, sphereSize, 2, PADDING_MODE_SPACES, CHARSET_MODE_EN);
            MessageLoader_GetString(UndergroundTextPrinter_GetMessageLoader(UndergroundMan_GetMiscTextPrinter()), UndergroundNPCs_Text_SphereTemplate, menu->string);
            StringTemplate_Format(menu->template, menu->fmtString, menu->string);
            Text_AddPrinterWithParams(&menu->secondaryWindow, FONT_SYSTEM, menu->fmtString, 1, 17, TEXT_SPEED_INSTANT, NULL);

            menu->shopPriceTypes[0] = sphereType;
            menu->shopPriceSizes[0] = sphereSize;
        } else {
            menu->shopPriceTypes[0] = sphereType;

            MessageLoader_GetString(UndergroundTextPrinter_GetMessageLoader(UndergroundMan_GetMiscTextPrinter()), UndergroundNPCs_Text_NotForSale, menu->string);
            Text_AddPrinterWithParams(&menu->secondaryWindow, FONT_SYSTEM, menu->string, 1, 17, TEXT_SPEED_INSTANT, NULL);
        }
    }

    if (menu->vendorType == VENDOR_TYPE_TRAPS) {
        UndergroundMenu_PrintTrapDescription(listMenu, index, onInit);
    } else if (menu->vendorType == VENDOR_TYPE_GOODS) {
        UndergroundMenu_PrintGoodDescription(listMenu, index, onInit);
    } else {
        UndergroundMenu_PrintTreasureDescription(listMenu, index, onInit);
    }
}
