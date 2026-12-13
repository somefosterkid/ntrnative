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
    SHOP_MENU_STATE_INIT_PAY_MENU,
    SHOP_MENU_STATE_PAY_MENU,
    SHOP_MENU_STATE_BUY_SUCCESS,
    SHOP_MENU_STATE_END_TRANSACTION,
    SHOP_MENU_STATE_10_UNUSED,
    SHOP_MENU_STATE_INIT_SELL_MENU,
    SHOP_MENU_STATE_SELL_MENU,
    SHOP_MENU_STATE_INIT_CONFIRM_SELL_MENU,
    SHOP_MENU_STATE_CONFIRM_SELL,
    SHOP_MENU_STATE_SELL_SUCCESS,
    SHOP_MENU_STATE_EXIT_MESSAGE,
    SHOP_MENU_STATE_EXIT_AFTER_TEXT,
    SHOP_MENU_STATE_BUY_PRINT_PROMPT, // D/P: the pick-sphere prompt is its own state
    SHOP_MENU_STATE_BUY_WAIT_FOR_TEXT,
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


void UndergroundVendors_PrintItemDescriptionAndSellPrice(ListMenu *listMenu, u32 index, u8 onInit);

void UndergroundVendors_ShopMenuTask(SysTask *sysTask, void *data)
{
    UndergroundMenu *menu = data;
    u32 input;
    u16 listPos, cursorPos, prevPos;

    switch (menu->state) {
    case SHOP_MENU_STATE_INTRO_MESSAGE:
        if (menu->vendorType == VENDOR_TYPE_TREASURES) {
            UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_IllTradeSpheresForTreasures);
        } else {
            UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_IllTradeYouSomething);
        }

        menu->state = SHOP_MENU_STATE_WAIT_FOR_TEXT;
        break;
    case SHOP_MENU_STATE_WAIT_FOR_TEXT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetMiscTextPrinter())) {
            menu->state = SHOP_MENU_STATE_INIT_OPTIONS_MENU;
        }
        break;
    case SHOP_MENU_STATE_INIT_OPTIONS_MENU:
        UndergroundVendors_InitVendorOptionsMenu(menu);
        menu->state = SHOP_MENU_STATE_OPTIONS_MENU;
        break;
    case SHOP_MENU_STATE_OPTIONS_MENU:
        input = ListMenu_ProcessInput(menu->listMenu);
        ListMenu_GetListAndCursorPos(menu->listMenu, &listPos, &cursorPos);
        UndergroundMan_StoreCursorAndListPos(UNDERGROUND_MENU_KEY_VENDOR_OPTIONS, cursorPos, listPos);

        prevPos = menu->listMenuPos;
        ListMenu_CalcTrueCursorPos(menu->listMenu, &menu->listMenuPos);

        if (prevPos != menu->listMenuPos) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
        }

        switch (input) {
        case MENU_CANCEL:
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            UndergroundVendors_EraseCurrentMenu(menu, FALSE);
            menu->state = SHOP_MENU_STATE_EXIT_MESSAGE;
            break;
        case MENU_NOTHING_CHOSEN:
            break;
        default:
            if (menu->vendorType == VENDOR_TYPE_TREASURES) {
                menu->isSelling = TRUE;
                menu->state = SHOP_MENU_STATE_INIT_SELL_MENU;
            } else {
                menu->isSelling = input;

                if (input == 0) {
                    Sound_PlayEffect(SE_CONFIRM_sseq_3);
                    menu->state = SHOP_MENU_STATE_INIT_BUY_MENU;
                } else {
                    Sound_PlayEffect(SE_CONFIRM_sseq_3);
                    menu->state = SHOP_MENU_STATE_INIT_SELL_MENU;
                }
            }
            break;
        }
        break;
    case SHOP_MENU_STATE_INIT_BUY_MENU:
        UndergroundVendors_DrawPriceWindow(menu);
        UndergroundVendors_InitBuyMenu(menu);
        menu->state = SHOP_MENU_STATE_BUY_MENU;
        break;
    case SHOP_MENU_STATE_BUY_MENU:
        input = ListMenu_ProcessInput(menu->listMenu);
        ListMenu_GetListAndCursorPos(menu->listMenu, &listPos, &cursorPos);
        UndergroundMan_StoreCursorAndListPos(UNDERGROUND_MENU_KEY_BUY_GOODS + menu->vendorType, cursorPos, listPos);

        prevPos = menu->listMenuPos;
        ListMenu_CalcTrueCursorPos(menu->listMenu, &menu->listMenuPos);

        if (prevPos != menu->listMenuPos) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
        }

        // make sure we have the right type of -2
        if (input == MENU_CANCEL) {
            input = MENU_CANCEL;
        }

        if (input != MENU_NOTHING_CHOSEN) {
            UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetItemNameTextPrinter());
        }

        switch (input) {
        case MENU_CANCEL:
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            UndergroundVendors_EraseCurrentMenu(menu, TRUE);
            menu->state = SHOP_MENU_STATE_INIT_OPTIONS_MENU;
            break;
        case MENU_NOTHING_CHOSEN:
            break;
        default:
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            menu->state = SHOP_MENU_STATE_BUY_PRINT_PROMPT;
            menu->shopSelection = input;
            break;
        }
        break;
    case SHOP_MENU_STATE_BUY_PRINT_PROMPT:
        if (menu->vendorType == VENDOR_TYPE_TRAPS) {
            UndergroundVendors_SetTrapNameForPrinter(2, menu->shopInventory[menu->shopSelection]);
        } else if (menu->vendorType == VENDOR_TYPE_GOODS) {
            UndergroundVendors_SetGoodNameForPrinter(2, menu->shopInventory[menu->shopSelection]);
        }

        UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_PickSpherePrompt);
        menu->state = SHOP_MENU_STATE_BUY_WAIT_FOR_TEXT;
        break;
    case SHOP_MENU_STATE_BUY_WAIT_FOR_TEXT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetMiscTextPrinter())) {
            menu->state = SHOP_MENU_STATE_INIT_PAY_MENU;
        }
        break;
    case SHOP_MENU_STATE_INIT_PAY_MENU:
        menu->listMenuCursorPos = UndergroundMan_GetStoredCursorPos(UNDERGROUND_MENU_KEY_PAY_WITH_SPHERES);
        menu->listMenuListPos = UndergroundMan_GetStoredListPos(UNDERGROUND_MENU_KEY_PAY_WITH_SPHERES);

        UndergroundMenu_OpenPayWithSpheresMenu(menu);
        UndergroundMenu_PrintMenuDescription(menu, UndergroundNPCs_Text_SpheresOnHand);
        menu->state = SHOP_MENU_STATE_PAY_MENU;
        break;
    case SHOP_MENU_STATE_PAY_MENU:
        input = UndergroundItemListMenu_ProcessInput(menu->itemListMenu);
        ListMenu_GetListAndCursorPos(menu->itemListMenu->listMenu, &listPos, &cursorPos);
        UndergroundMan_StoreCursorAndListPos(UNDERGROUND_MENU_KEY_PAY_WITH_SPHERES, cursorPos, listPos);

        if (input != MENU_NOTHING_CHOSEN) {
            UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetItemNameTextPrinter());
        }

        switch (input) {
        case MENU_NOTHING_CHOSEN:
            break;
        case MENU_CANCEL:
            UndergroundMenu_RemoveDescriptionWindow(menu);
            menu->state = SHOP_MENU_STATE_INIT_BUY_MENU;
            break;
        default:
            int result = UndergroundVendors_TryBuyItem(menu, menu->shopSelection, input);
            UndergroundVendors_EraseCurrentMenu(menu, TRUE);
            UndergroundMenu_RemoveDescriptionWindow(menu);

            if (result == RESULT_BAG_FULL) {
                UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_YouDontHaveRoom);
                menu->state = SHOP_MENU_STATE_END_TRANSACTION;
            } else if (result == RESULT_WRONG_SPHERE_TYPE) {
                UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_WrongKindOfSphere);
                menu->state = SHOP_MENU_STATE_END_TRANSACTION;
            } else if (result == RESULT_SPHERE_TOO_SMALL) {
                UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_SphereTooSmall);
                menu->state = SHOP_MENU_STATE_END_TRANSACTION;
            } else {
                menu->shopSelection = result;
                UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_LetsDoThisTrade);
                menu->state = SHOP_MENU_STATE_BUY_SUCCESS;
            }
            break;
        }
        break;
    case SHOP_MENU_STATE_10_UNUSED:
        UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_YouDontHaveRoom);
        menu->state = SHOP_MENU_STATE_END_TRANSACTION;
        break;
    case SHOP_MENU_STATE_BUY_SUCCESS:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetMiscTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                if (menu->vendorType == VENDOR_TYPE_TRAPS) {
                    UndergroundVendors_SetTrapNameForPrinter(2, menu->shopSelection);
                } else if (menu->vendorType == VENDOR_TYPE_GOODS) {
                    UndergroundVendors_SetGoodNameForPrinter(2, menu->shopSelection);
                }

                UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_ItemWasObtained);
                Sound_PlayEffect(SEQ_SE_DP_PIRORIRO2_sseq);

                menu->state = SHOP_MENU_STATE_END_TRANSACTION;
            }
        }
        break;
    case SHOP_MENU_STATE_END_TRANSACTION:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetMiscTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_DoYouNeedAnythingElse);
                menu->state = SHOP_MENU_STATE_INIT_OPTIONS_MENU;
            }
        }
        break;
    case SHOP_MENU_STATE_INIT_SELL_MENU:
        UndergroundVendors_DrawPriceWindow(menu);

        menu->listMenuCursorPos = UndergroundMan_GetStoredCursorPos(UNDERGROUND_MENU_KEY_SELL_GOODS + menu->vendorType);
        menu->listMenuListPos = UndergroundMan_GetStoredListPos(UNDERGROUND_MENU_KEY_SELL_GOODS + menu->vendorType);
        menu->cursorCallback = UndergroundVendors_PrintItemDescriptionAndSellPrice;

        if (menu->vendorType == VENDOR_TYPE_TRAPS) {
            UndergroundMenu_OpenSellTrapsMenu(menu);
            UndergroundMenu_PrintMenuDescription(menu, UndergroundNPCs_Text_TrapsOnHand);
        } else if (menu->vendorType == VENDOR_TYPE_GOODS) {
            UndergroundMenu_OpenSellGoodsMenu(menu);
            UndergroundMenu_PrintMenuDescription(menu, UndergroundNPCs_Text_GoodsOnHand);
        } else {
            UndergroundMenu_OpenSellTreasuresMenu(menu);
            UndergroundMenu_PrintMenuDescription(menu, UndergroundNPCs_Text_TreasuresOnHand);
        }

        menu->state = SHOP_MENU_STATE_SELL_MENU;
        break;
    case SHOP_MENU_STATE_SELL_MENU:
        input = UndergroundItemListMenu_ProcessInput(menu->itemListMenu);
        ListMenu_GetListAndCursorPos(menu->itemListMenu->listMenu, &listPos, &cursorPos);
        UndergroundMan_StoreCursorAndListPos(UNDERGROUND_MENU_KEY_SELL_GOODS + menu->vendorType, cursorPos, listPos);

        switch (input) {
        case MENU_CANCEL:
            UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetItemNameTextPrinter());
            UndergroundVendors_EraseCurrentMenu(menu, TRUE);
            UndergroundMenu_RemoveDescriptionWindow(menu);
            menu->state = SHOP_MENU_STATE_INIT_OPTIONS_MENU;
            break;
        case MENU_NOTHING_CHOSEN:
            break;
        default:
            if (menu->shopPriceTypes[0] != SPHERE_NONE) {
                UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundMan_GetItemNameTextPrinter());
                menu->shopSelection = input;
                UndergroundVendors_EraseCurrentMenu(menu, TRUE);
                UndergroundMenu_RemoveDescriptionWindow(menu);
                UndergroundVendors_PrintConfirmSellPrompt(input, menu);
                menu->state = SHOP_MENU_STATE_INIT_CONFIRM_SELL_MENU;
            }
            break;
        }
        break;
    case SHOP_MENU_STATE_INIT_CONFIRM_SELL_MENU:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetMiscTextPrinter())) {
            menu->yesNoMenu = Menu_MakeYesNoChoice(menu->fieldSystem->bgConfig, &sYesNoWindowTemplate, BASE_TILE_STANDARD_WINDOW_FRAME, 11, HEAP_ID_FIELD1);
            menu->state = SHOP_MENU_STATE_CONFIRM_SELL;
        }
        break;
    case SHOP_MENU_STATE_CONFIRM_SELL:
        input = Menu_ProcessInputAndHandleExit(menu->yesNoMenu, HEAP_ID_FIELD1);

        if (input == MENU_NOTHING_CHOSEN) {
            return;
        } else if (input == MENU_YES) {
            int result = UndergroundVendors_TrySellItem(menu);

            if (result == RESULT_BAG_FULL) {
                UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_YouDontHaveRoom);
                menu->state = SHOP_MENU_STATE_END_TRANSACTION;
            } else {
                UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_AllRightLetsTrade);
                menu->state = SHOP_MENU_STATE_SELL_SUCCESS;
            }
        } else {
            menu->state = SHOP_MENU_STATE_EXIT_MESSAGE;
        }

        menu->yesNoMenu = NULL;
        break;
    case SHOP_MENU_STATE_SELL_SUCCESS:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetMiscTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A)) {
                UndergroundTextPrinter_SetTwoDigitNumber(UndergroundMan_GetMiscTextPrinter(), menu->shopPriceSizes[0]);
                UndergroundVendors_SetTreasureNameForPrinter(2, menu->shopPriceTypes[0]);
                UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_YouObtainedSphere);

                Sound_PlayEffect(SEQ_SE_DP_PIRORIRO2_sseq);

                menu->state = SHOP_MENU_STATE_END_TRANSACTION;
            }
        }
        break;
    case SHOP_MENU_STATE_EXIT_MESSAGE:
        UndergroundVendors_PrintNPCMessage(UndergroundNPCs_Text_BeSeeingYouThen);
        menu->state = SHOP_MENU_STATE_EXIT_AFTER_TEXT;
        break;
    case SHOP_MENU_STATE_EXIT_AFTER_TEXT:
        if (!UndergroundTextPrinter_IsPrinterActive(UndergroundMan_GetMiscTextPrinter())) {
            if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
                UndergroundVendors_EraseMessageBoxWindow();
                UndergroundVendors_FreeMenu(menu);
                UndergroundMan_ClearCurrentSysTaskInfo();
                SysTask_Done(sysTask);
                CommPlayerMan_ResumeFieldSystem();
            }
        }
        break;
    default:
        break;
    }
}
