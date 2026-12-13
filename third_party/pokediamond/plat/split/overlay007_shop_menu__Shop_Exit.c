#include "pch/global_pch.h"
#define Bg_FillTilemapRect FillBgTilemapRect
#define Camera_Alloc Camera_New
#define Camera_SetAsActive Camera_SetStaticPtr
#define JournalEntry_CreateEventBusinessAtMart sub_02029084
#define MapHeader_GetMapLabelTextID MapHeader_GetMapSec
#define MessageLoader_Free DestroyMsgData
#define StringTemplate_Free MessageFormat_Delete
#define String_Free String_Delete
#define Window_AddFromTemplate AddWindow
#define Window_EraseMessageBox ClearFrameAndWindow2
#define Window_Remove RemoveWindow
#define sShop_DefaultWindowTemplates ov06_0224F3AC
#define sShop_NormalItemDescWindowTemplate ov06_0224F350
#include "pch/global_pch.h"
#include "field/field_system_decl.h"
#include "overlay005/sprite_resource_manager.h"
#include "bg_window.h"
#include "camera.h"
#include "field_task.h"
#include "font_special_chars.h"
#include "game_options.h"
#include "game_records.h"
#include "journal.h"
#include "list_menu.h"
#include "menu.h"
#include "message.h"
#include "savedata.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "trainer_info.h"
#include "vars_flags.h"
#include <nitro.h>
#include <string.h>
#include "constants/field/window.h"
#include "constants/heap.h"
#include "constants/items.h"
#include "constants/map_object.h"
#include "generated/game_records.h"
#include "applications/capsule_menu/main.h"
#include "field/field_system.h"
#include "overlay005/fieldmap.h"
#include "overlay005/sprite_resource_manager.h"
#include "bag.h"
#include "bag_context.h"
#include "ball_seal_info.h"
#include "battle_tower_save.h"
#include "bg_window.h"
#include "camera.h"
#include "field_message.h"
#include "field_task.h"
#include "font.h"
#include "font_special_chars.h"
#include "game_options.h"
#include "game_records.h"
#include "goods.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "items.h"
#include "journal.h"
#include "list_menu.h"
#include "map_header.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "player_avatar.h"
#include "render_window.h"
#include "save_player.h"
#include "screen_fade.h"
#include "shop_misc.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_system.h"
#include "sprite_transfer.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "system_vars.h"
#include "text.h"
#include "trainer_info.h"
#include "tv_segment.h"
#include "underground.h"
#include "unk_0203D1B8.h"
#include "unk_0208C098.h"
#include "vars_flags.h"
#include "res/graphics/shop_menu/shop_gra.naix"
#include "res/graphics/sprite_templates/shop_menu.h"
#include "res/text/bank/location_names.h"
#include "res/text/bank/underground_goods.h"
#include "res/text/bank/unk_0543.h"
#define UNDERGROUND_GOOD_DESCRIPTIONS_START UndergroundGoods_Text_CloseDescription



#include "overlay007/shop_menu.h" /* D/P ShopMenu: plat/build_dp/overlay007/shop_menu.h */

void Shop_Start(FieldTask *task, FieldSystem *fieldSystem, u16 *shopItems, u8 martType, BOOL incBuyCount);
BOOL FieldTask_InitShop(FieldTask *task);



/* D/P: the shop struct lost Platinum's saveData and unk_2B4 (FontSpecialChars) members; text banks/messages are D/P's */
enum {
    DP_TEXT_BANK_BALL_SEAL_NAMES = 10,
    DP_TEXT_BANK_ITEM_NAMES = 344,
    DP_TEXT_BANK_BALL_SEAL_DESCRIPTIONS = 487,
    DP_TEXT_BANK_UNDERGROUND_GOODS = 567,
};
#define DP_UNDERGROUND_GOOD_DESCRIPTIONS_START 138
enum {
    DP_SHOP_MSG_NOT_ENOUGH_MONEY = 3,
    DP_SHOP_MSG_HOW_MANY = 4,
    DP_SHOP_MSG_CANCEL = 8,
    DP_SHOP_MSG_PRICE = 9,
    DP_SHOP_MSG_YOUR_MONEY = 18,
    DP_SHOP_MSG_MONEY_AMOUNT = 19,
};

u8 Shop_GetCameraPosDest(FieldSystem *fieldSystem);
u8 Shop_Exit(FieldSystem *fieldSystem, ShopMenu *shopMenu);
void Shop_ShowContextMenu(ShopMenu *shopMenu);
void Shop_InitStringUtil(ShopMenu *shopMenu);
void Shop_InitContextMenu(ShopMenu *shopMenu);
u8 Shop_SelectContextMenu(ShopMenu *shopMenu);
void Shop_CloseContextMenu(ShopMenu *shopMenu);
void Shop_InitCamera(FieldSystem *fieldSystem, ShopMenu *shopMenu);
void Shop_LoadWindows(ShopMenu *shopMenu);
void Shop_LoadGraphics(ShopMenu *shopMenu);
u8 Shop_MoveCamera(ShopMenu *shopMenu);
u8 Shop_SelectBuyMenu(ShopMenu *shopMenu);
u8 Shop_MoveCameraBack(FieldSystem *fieldSystem, ShopMenu *shopMenu);
void Shop_InitItemsList(ShopMenu *shopMenu);
void Shop_MenuCursorCallback(ListMenu *menu, u32 index, u8 onInit);
void Shop_MenuPrintCallback(ListMenu *menu, u32 index, u8 yOffset);
void Shop_PrintCurrentMoney(ShopMenu *shopMenu, u8 clearCurrMoney);
u8 Shop_ShowPurchaseMenu(ShopMenu *shopMenu);
u8 Shop_SelectPurchaseMenu(ShopMenu *shopMenu);
void Shop_ShowQtyTotalItemPurchase(ShopMenu *shopMenu, u8 dontDrawFrame);
void Shop_ShowQtyWithinInventory(ShopMenu *shopMenu);
u8 Shop_FinishPurchase(ShopMenu *shopMenu);
u8 Shop_FinishFreePremierBall(ShopMenu *shopMenu);
u8 Shop_ShowConfirmPurchase(ShopMenu *shopMenu);
u8 Shop_SelectConfirmPurchase(ShopMenu *shopMenu);
u8 Shop_ConfirmItemPurchase(ShopMenu *shopMenu);
u8 Shop_ReinitContextMenu(ShopMenu *shopMenu);
void Shop_PrintExit(FieldSystem *fieldSystem, ShopMenu *shopMenu);
void Shop_StartScreenFade(FieldSystem *fieldSystem, ShopMenu *shopMenu);
void Shop_FinishScreenTransition(FieldTask *task);
u8 Shop_ReinitMerchantMessage(FieldSystem *fieldSystem, ShopMenu *shopMenu);
void Shop_DrawSprites(ShopMenu *shopMenu);
void Shop_DestroySprites(ShopMenu *shopMenu);
void Shop_SetScrollSpritesPositionXY(ShopMenu *shopMenu, u8 isBuyingItem);
void Shop_ChangeItemIconGfx(ShopMenu *shopMenu, u16 itemId);
void Shop_SetCursorSpritePalette(ShopMenu *shopMenu, u8 selected);
u8 Shop_ShowPurchaseMessage(ShopMenu *shopMenu);
void Shop_SetItemNameToIndex(ShopMenu *shopMenu, u16 itemId, u16 idx);
u32 Shop_GetItemPrice(ShopMenu *shopMenu, u16 itemId);
u16 Shop_GetItemBPPrice(ShopMenu *shopMenu, u16 itemId);
u32 Shop_GetCurrentMoney(ShopMenu *shopMenu);
void Shop_TakeMoney(ShopMenu *shopMenu, u32 amount);

extern const ListMenuTemplate sShop_ItemListMenuTemplate;

/* D/P map ids (constants/maps.h, map_sections.h) */
#define DP_MAPSEC_VEILSTONE_STORE 101
#define DP_MAP_ETERNA_HERB_SHOP 81
#define DP_MAP_CELESTIC_SHOP 446
extern const WindowTemplate sShop_DefaultWindowTemplates[];
extern const WindowTemplate sShop_NormalItemDescWindowTemplate;

u8 Shop_Exit(FieldSystem *fieldSystem, ShopMenu *shopMenu)
{
    if (FieldMessage_FinishedPrinting(shopMenu->fieldMsgPrinterId) == FALSE) {
        return FALSE;
    }

    if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
        void *journalEntryLocationEvent;

        Window_EraseMessageBox(&shopMenu->windows[SHOP_WINDOW_ITEM_DESCRIPTION], FALSE);
        Window_Remove(&shopMenu->windows[SHOP_WINDOW_ITEM_DESCRIPTION]);
        MessageLoader_Free(shopMenu->msgLoader);
        StringTemplate_Free(shopMenu->strTemplate);
        String_Free(shopMenu->string);

        if (shopMenu->martType == MART_TYPE_NORMAL && MapHeader_GetMapLabelTextID(fieldSystem->location->mapHeaderID) != DP_MAPSEC_VEILSTONE_STORE
            && fieldSystem->location->mapHeaderID != DP_MAP_ETERNA_HERB_SHOP
            && fieldSystem->location->mapHeaderID != DP_MAP_CELESTIC_SHOP) {
            if (shopMenu->itemPurchaseCount != 0 && shopMenu->itemSoldCount != 0) {
                journalEntryLocationEvent = JournalEntry_CreateEventBusinessAtMart(HEAP_ID_FIELD2);
                JournalEntry_SaveData(shopMenu->journalEntry, journalEntryLocationEvent, JOURNAL_LOCATION);
            } else if (shopMenu->itemPurchaseCount > 1) {
                journalEntryLocationEvent = JournalEntry_CreateEventLotsOfShopping(HEAP_ID_FIELD2);
                JournalEntry_SaveData(shopMenu->journalEntry, journalEntryLocationEvent, JOURNAL_LOCATION);
            } else if (shopMenu->itemSoldCount > 1) {
                journalEntryLocationEvent = JournalEntry_CreateEventSoldALot(HEAP_ID_FIELD2);
                JournalEntry_SaveData(shopMenu->journalEntry, journalEntryLocationEvent, JOURNAL_LOCATION);
            } else if (shopMenu->itemPurchaseCount != 0) {
                journalEntryLocationEvent = JournalEntry_CreateEventShoppedAtMart(HEAP_ID_FIELD2);
                JournalEntry_SaveData(shopMenu->journalEntry, journalEntryLocationEvent, JOURNAL_LOCATION);
            } else if (shopMenu->itemSoldCount != 0) {
                journalEntryLocationEvent = JournalEntry_CreateEventSoldALittle(HEAP_ID_FIELD2);
                JournalEntry_SaveData(shopMenu->journalEntry, journalEntryLocationEvent, JOURNAL_LOCATION);
            }
        }

        Heap_Free(shopMenu->itemsPtr);
        Heap_Free(shopMenu);

        return TRUE;
    }

    return FALSE;
}


void Shop_InitCamera(FieldSystem *fieldSystem, ShopMenu *shopMenu)
{
    Bg_FillTilemapRect(shopMenu->bgConfig, BG_LAYER_MAIN_3, 0, 0, 18, 32, 6, 0);

    Shop_CloseContextMenu(shopMenu);
    Shop_LoadWindows(shopMenu);

    shopMenu->camera = Camera_Alloc(HEAP_ID_FIELD2);

    Camera_Copy(fieldSystem->camera, shopMenu->camera);
    Camera_SetAsActive(shopMenu->camera);

    shopMenu->cameraPosCurr = 0;
}


void Shop_LoadWindows(ShopMenu *shopMenu)
{
    for (u32 i = 0; i < SHOP_WINDOW_MAX; i++) {
        if ((shopMenu->martType != MART_TYPE_NORMAL) && (i == SHOP_WINDOW_ITEM_DESCRIPTION)) {
            Window_AddFromTemplate(shopMenu->bgConfig, &shopMenu->windows[i], &sShop_NormalItemDescWindowTemplate);
        } else {
            Window_AddFromTemplate(shopMenu->bgConfig, &shopMenu->windows[i], &sShop_DefaultWindowTemplates[i]);
        }
    }
}

