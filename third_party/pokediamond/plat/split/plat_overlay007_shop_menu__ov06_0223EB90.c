#include "overlay007/shop_menu.h"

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
static u8 Shop_MoveCameraBack(FieldSystem *fieldSystem, ShopMenu *shopMenu);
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
static void Shop_SetItemNameToIndex(ShopMenu *shopMenu, u16 itemId, u16 idx);
static u32 Shop_GetItemPrice(ShopMenu *shopMenu, u16 itemId);
static u16 Shop_GetItemBPPrice(ShopMenu *shopMenu, u16 itemId);
static u32 Shop_GetCurrentMoney(ShopMenu *shopMenu);
static void Shop_TakeMoney(ShopMenu *shopMenu, u32 amount);

extern const WindowTemplate sShop_DefaultWindowTemplates[];

extern const WindowTemplate sShop_NormalItemDescWindowTemplate;

extern const WindowTemplate sShop_YesNoChoiceWindowTemplate;

extern const u8 sShop_BagPockets[9];

extern const WindowTemplate sShop_FrontierCurrMoneyWindowTemplate;

void Shop_SetItemsForSale(ShopMenu *shopMenu, u16 *itemsPtr);

ShopMenu *Shop_Alloc(void);

void Shop_Start(FieldTask *task, FieldSystem *fieldSystem, u16 *shopItems, u8 martType, BOOL incBuyCount);

u8 Shop_GetCameraPosDest(FieldSystem *fieldSystem);

BOOL FieldTask_InitShop(FieldTask *task);

void Shop_ShowContextMenu(ShopMenu *shopMenu);

void Shop_InitStringUtil(ShopMenu *shopMenu);

void Shop_InitContextMenu(ShopMenu *shopMenu);

u8 Shop_SelectContextMenu(ShopMenu *shopMenu);

void Shop_CloseContextMenu(ShopMenu *shopMenu);

u8 Shop_Exit(FieldSystem *fieldSystem, ShopMenu *shopMenu);

void Shop_InitCamera(FieldSystem *fieldSystem, ShopMenu *shopMenu);

void Shop_LoadWindows(ShopMenu *shopMenu);

void Shop_DestroyStaticWindows(ShopMenu *shopMenu);

void Shop_LoadGraphics(ShopMenu *shopMenu);

void Shop_SetBgPriorities(ShopMenu *shopMenu);

void Shop_RestoreBgPriorities(ShopMenu *shopMenu);

u8 Shop_MoveCamera(ShopMenu *shopMenu);

extern const ListMenuTemplate sShop_ItemListMenuTemplate;

u32 Shop_GetItemId(ShopMenu *shopMenu, u16 itemId);

void Shop_InitItemsList(ShopMenu *shopMenu);

void Shop_MenuCursorCallback(ListMenu *menu, u32 index, u8 onInit);

void Shop_MenuPrintCallback(ListMenu *menu, u32 index, u8 yOffset);

void Shop_PrintCurrentMoney(ShopMenu *shopMenu, u8 clearCurrMoney);

u8 Shop_SelectBuyMenu(ShopMenu *shopMenu);

u8 Shop_ShowPurchaseMenu(ShopMenu *shopMenu);

void Shop_ShowQtyWithinInventory(ShopMenu *shopMenu);

u8 Shop_SelectPurchaseMenu(ShopMenu *shopMenu);

u8 Shop_ShowPurchaseMessage(ShopMenu *shopMenu);

void Shop_ShowQtyTotalItemPurchase(ShopMenu *shopMenu, u8 dontDrawFrame);

u8 Shop_ShowConfirmPurchase(ShopMenu *shopMenu);

u8 Shop_SelectConfirmPurchase(ShopMenu *shopMenu);

u8 Shop_ConfirmItemPurchase(ShopMenu *shopMenu);

u8 Shop_FinishPurchase(ShopMenu *shopMenu);

u8 Shop_FinishFreePremierBall(ShopMenu *shopMenu);

// idx is "unused" as it is always provided as 0
void Shop_SetItemNameToIndex(ShopMenu *shopMenu, u16 itemId, u16 idx);

u32 Shop_GetItemPrice(ShopMenu *shopMenu, u16 itemId);

u16 Shop_GetItemBPPrice(ShopMenu *shopMenu, u16 itemId);

u32 Shop_GetCurrentMoney(ShopMenu *shopMenu);

void Shop_TakeMoney(ShopMenu *shopMenu, u32 amount);

u8 Shop_MoveCameraBack(FieldSystem *fieldSystem, ShopMenu *shopMenu);

u8 Shop_ReinitContextMenu(ShopMenu *shopMenu);

void Shop_PrintExit(FieldSystem *fieldSystem, ShopMenu *shopMenu);

extern const SpriteResourceDataPaths sShop_SpriteResourcePaths;

extern const SpriteTemplateFromResourceHeader sShop_SpriteTemplates[];

void Shop_DrawSprites(ShopMenu *shopMenu)
{
    SpriteResourceManager_Init(&shopMenu->spriteManager, &sShop_SpriteResourcePaths, SHOP_SPRITE_MAX, HEAP_ID_FIELD2);

    for (u32 i = 0; i < SHOP_SPRITE_MAX; i++) {
        shopMenu->sprites[i] = SpriteResourceManager_CreateSprite(&shopMenu->spriteManager, &sShop_SpriteTemplates[i]);
    }

    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);
}

void Shop_DestroySprites(ShopMenu *shopMenu)
{
    for (u32 i = 0; i < SHOP_SPRITE_MAX; i++) {
        Sprite_Delete(shopMenu->sprites[i]);
    }

    SpriteResourceManager_Free(&shopMenu->spriteManager);
}

void Shop_SetScrollSpritesPositionXY(ShopMenu *shopMenu, u8 isBuyingItem)
{
    if (isBuyingItem == FALSE) {
        Sprite_SetPositionXY(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], 177, 8);
        Sprite_SetPositionXY(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], 177, 132);
    } else {
        Sprite_SetPositionXY(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], 162, 108);
        Sprite_SetPositionXY(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], 162, 132);
    }
}

void Shop_ChangeItemIconGfx(ShopMenu *shopMenu, u16 itemId);

void Shop_SetCursorSpritePalette(ShopMenu *shopMenu, u8 selected);

void Shop_StartScreenFade(FieldSystem *fieldSystem, ShopMenu *shopMenu);

void Shop_FinishScreenTransition(FieldTask *task);

u8 Shop_ReinitMerchantMessage(FieldSystem *fieldSystem, ShopMenu *shopMenu);
