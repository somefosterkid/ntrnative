#include "pch/global_pch.h"
#define FieldTask_GetEnv TaskManager_GetEnvironment
#define FieldTask_GetFieldSystem TaskManager_GetFieldSystem
#define Shop_MoveCameraBack ov06_0223EA38
#define SpriteList_Update sub_0201FDEC
#define Sprite_UpdateAnim sub_020201E4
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

BOOL FieldTask_InitShop(FieldTask *task)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(task);
    ShopMenu *shopMenu = FieldTask_GetEnv(task);

    switch (shopMenu->state) {
    case SHOP_STATE_SHOW_CONTEXT_MENU:
        Shop_ShowContextMenu(shopMenu);
        shopMenu->state = SHOP_STATE_SELECT_CONTEXT_MENU;
        break;
    case SHOP_STATE_SELECT_CONTEXT_MENU:
        shopMenu->state = Shop_SelectContextMenu(shopMenu);
        break;
    case SHOP_STATE_INIT_CAMERA:
        Shop_InitCamera(fieldSystem, shopMenu);
        shopMenu->state = SHOP_STATE_MOVE_CAMERA;
        break;
    case SHOP_STATE_MOVE_CAMERA:
        shopMenu->state = Shop_MoveCamera(shopMenu);
        break;
    case SHOP_STATE_SELECT_BUY_MENU:
        shopMenu->state = Shop_SelectBuyMenu(shopMenu);
        break;
    case SHOP_STATE_SHOW_PURCHASE_MENU:
        shopMenu->state = Shop_ShowPurchaseMenu(shopMenu);
        break;
    case SHOP_STATE_SELECT_PURCHASE_MENU:
        shopMenu->state = Shop_SelectPurchaseMenu(shopMenu);
        break;
    case SHOP_STATE_SHOW_CONFIRM_PURCHASE:
        shopMenu->state = Shop_ShowConfirmPurchase(shopMenu);
        break;
    case SHOP_STATE_SELECT_CONFIRM_PURCHASE:
        shopMenu->state = Shop_SelectConfirmPurchase(shopMenu);
        break;
    case SHOP_STATE_CONFIRM_PURCHASE:
        shopMenu->state = Shop_ConfirmItemPurchase(shopMenu);
        break;
    case SHOP_STATE_FINISH_PURCHASE:
        shopMenu->state = Shop_FinishPurchase(shopMenu);
        break;
    case SHOP_STATE_FINISH_FREE_PREMIER:
        shopMenu->state = Shop_FinishFreePremierBall(shopMenu);
        break;
    case SHOP_STATE_MOVE_CAMERA_BACK:
        shopMenu->state = Shop_MoveCameraBack(fieldSystem, shopMenu);
        break;
    case SHOP_STATE_REINIT_CONTEXT_MENU:
        shopMenu->state = Shop_ReinitContextMenu(shopMenu);
        break;
    case SHOP_STATE_START_SCREEN_TRANSITION:
        Shop_StartScreenFade(fieldSystem, shopMenu);
        break;
    case SHOP_STATE_WAIT_SCREEN_TRANSITION:
        Shop_FinishScreenTransition(task);
        break;
    case SHOP_STATE_REINIT_FIELD_MAP:
    case SHOP_STATE_REINIT_SHOP:
        break;
    case SHOP_STATE_REINIT_MERCHANT_MESSAGE:
        shopMenu->state = Shop_ReinitMerchantMessage(fieldSystem, shopMenu);
        break;
    case SHOP_STATE_SHOW_EXIT_MESSAGE:
        Shop_PrintExit(fieldSystem, shopMenu);
        shopMenu->state = SHOP_STATE_EXIT;
        break;
    case SHOP_STATE_EXIT:
        return Shop_Exit(fieldSystem, shopMenu);
    }

    if ((shopMenu->state >= SHOP_STATE_SELECT_BUY_MENU) && (shopMenu->state <= SHOP_STATE_FINISH_FREE_PREMIER)) {
        Sprite_UpdateAnim(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], FX32_ONE);
        Sprite_UpdateAnim(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], FX32_ONE);
        SpriteList_Update(shopMenu->spriteManager.spriteList);
    }

    return FALSE;
}

