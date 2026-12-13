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

static void UndergroundVendors_DrawPriceWindow(UndergroundMenu *menu);
static void UndergroundVendors_FreeMenu(UndergroundMenu *menu);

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

void UndergroundVendors_StartShopMenuTask(FieldSystem *fieldSystem)
{
    int x = CommPlayer_GetXInFrontOfPlayer(CommSys_CurNetId());
    int z = CommPlayer_GetZInFrontOfPlayer(CommSys_CurNetId());
    int dir = CommPlayer_GetOppositeDir(CommPlayer_Dir(CommSys_CurNetId()));
    const int unused = 6;
    int vendorIndex;
    int vendorType = UndergroundVendors_FindVendorAtCoordinates(x, z, &vendorIndex);

    UndergroundMan_SetStoredPosKey(UNDERGROUND_STORED_POS_KEY_GOODS_VENDOR + vendorType);

    UndergroundMenu *menu = Heap_Alloc(HEAP_ID_FIELD1, sizeof(UndergroundMenu));
    MI_CpuClear8(menu, sizeof(UndergroundMenu));

    menu->fieldSystem = fieldSystem;
    menu->vendorType = vendorType;
    menu->vendorIndex = vendorIndex;
    menu->string = String_Init(50 * 2, HEAP_ID_FIELD1);
    menu->fmtString = String_Init(50 * 2, HEAP_ID_FIELD1);
    menu->template = StringTemplate_Default(HEAP_ID_FIELD1);
    menu->state = SHOP_MENU_STATE_INTRO_MESSAGE;

    Sound_PlayEffect(SE_CONFIRM_sseq_3);
    menu->sysTask = SysTask_Start(UndergroundVendors_ShopMenuTask, menu, 10000);
    UndergroundMan_SetCurrentSysTask(menu, menu->sysTask, UndergroundMenu_ResetBrightnessAndExit);

    int objEventCount = MapHeaderData_GetNumObjectEvents(menu->fieldSystem);
    const ObjectEvent *objEventList = MapHeaderData_GetObjectEvents(menu->fieldSystem);

    for (int i = 0; i < objEventCount; i++) {
        if (objEventList[i].x == x && objEventList[i].z == z) {
            MapObject *mapObj = MapObjMan_LocalMapObjByIndex(menu->fieldSystem->mapObjMan, i);
            MapObject_TryFace(mapObj, dir);
        }
    }
}
