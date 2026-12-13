#include "pch/global_pch.h"
#define Bag_CanFitItem Bag_HasSpaceForItem
#define Bag_GetItemQuantity Bag_GetQuantity
#define Font_CalcStringWidth sub_02002E14
#define MessageLoader_GetNewString NewString_ReadMsgData
#define Shop_SetItemNameToIndex ov06_0223E9BC
#define Sound_PlayEffect PlaySE
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_SetNumber BufferIntegerAsString
#define String_Free String_Delete
#define String_Init String_New
#define Text_AddPrinterWithParams AddTextPrinterParameterized
#define Window_DrawStandardFrame DrawFrameAndWindow1
#define Window_EraseMessageBox ClearFrameAndWindow2
#define Window_EraseStandardFrame ClearFrameAndWindow1
#define Window_FillTilemap FillWindowPixelBuffer
#define Window_ScheduleCopyToVRAM ScheduleWindowCopyToVram
#define sub_0208C15C sub_02079AAC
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


void Shop_ShowQtyWithinInventory(ShopMenu *shopMenu)
{
    String *string, *fmtString;
    u16 inventoryQty;

    if (shopMenu->martType == MART_TYPE_NORMAL) {
        inventoryQty = Bag_GetItemQuantity(shopMenu->destInventory, shopMenu->itemId, HEAP_ID_FIELD2);
    } else if (shopMenu->martType == MART_TYPE_SEAL) {
        inventoryQty = SealCase_CountSealOccurrenceAnywhere(shopMenu->destInventory, shopMenu->itemId);
    } else {
        inventoryQty = 0;
    }

    Window_FillTilemap(&shopMenu->windows[SHOP_WINDOW_ITEMS_IN_BAG], 15);
    Window_DrawStandardFrame(&shopMenu->windows[SHOP_WINDOW_ITEMS_IN_BAG], TRUE, 1 + (18 + 12), FIELD_WINDOW_PALETTE_INDEX);

    string = String_Init(24, HEAP_ID_FIELD2);
    fmtString = MessageLoader_GetNewString(shopMenu->msgLoader, 20);

    StringTemplate_SetNumber(shopMenu->strTemplate, 0, inventoryQty, 3, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    StringTemplate_Format(shopMenu->strTemplate, string, fmtString);
    Text_AddPrinterWithParams(&shopMenu->windows[SHOP_WINDOW_ITEMS_IN_BAG], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
    String_Free(fmtString);
    String_Free(string);
    Window_ScheduleCopyToVRAM(&shopMenu->windows[SHOP_WINDOW_ITEMS_IN_BAG]);
}

u8 Shop_SelectPurchaseMenu(ShopMenu *shopMenu)
{
    if (sub_0208C15C(&shopMenu->itemAmount, shopMenu->itemAmountMax) != FALSE) {
        Sound_PlayEffect(SEQ_SE_DP_BAG_004_sseq);
        Shop_ShowQtyTotalItemPurchase(shopMenu, TRUE);
        return SHOP_STATE_SELECT_PURCHASE_MENU;
    }

    if (JOY_NEW(PAD_BUTTON_A)) {
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], FALSE);
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], FALSE);
        Window_EraseStandardFrame(&shopMenu->windows[SHOP_WINDOW_ITEMS_IN_BAG], TRUE);
        Window_EraseStandardFrame(&shopMenu->windows[SHOP_WINDOW_QUANTITY_TOTAL_PRICE], TRUE);
        Window_FillTilemap(&shopMenu->windows[SHOP_WINDOW_MESSAGE], 15);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        return Shop_ShowPurchaseMessage(shopMenu);
    }

    if (JOY_NEW(PAD_BUTTON_B)) {
        Window_EraseStandardFrame(&shopMenu->windows[SHOP_WINDOW_ITEMS_IN_BAG], TRUE);
        Window_EraseStandardFrame(&shopMenu->windows[SHOP_WINDOW_QUANTITY_TOTAL_PRICE], TRUE);
        Window_EraseMessageBox(&shopMenu->windows[SHOP_WINDOW_MESSAGE], FALSE);

        Shop_SetScrollSpritesPositionXY(shopMenu, FALSE);

        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], shopMenu->spriteDrawFlags[SHOP_SPRITE_SCROLL_ARROW_UP]);
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], shopMenu->spriteDrawFlags[SHOP_SPRITE_SCROLL_ARROW_DOWN]);

        Shop_SetCursorSpritePalette(shopMenu, FALSE);

        Window_ScheduleCopyToVRAM(&shopMenu->windows[SHOP_WINDOW_ITEM_DESCRIPTION]);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        return SHOP_STATE_SELECT_BUY_MENU;
    }

    return SHOP_STATE_SELECT_PURCHASE_MENU;
}


u8 Shop_ShowPurchaseMessage(ShopMenu *shopMenu)
{
    String *string;
    BOOL canFitItem;

    if (shopMenu->martType == MART_TYPE_NORMAL) {
        canFitItem = Bag_CanFitItem(shopMenu->destInventory, shopMenu->itemId, shopMenu->itemAmount, HEAP_ID_FIELD2);
    } else if (shopMenu->martType == MART_TYPE_DECOR) {
        if (Underground_GetGoodsCountPC(shopMenu->destInventory) == MAX_GOODS_PC_SLOTS) {
            canFitItem = FALSE;
        } else {
            canFitItem = TRUE;
        }
    } else {
        canFitItem = SealCase_CheckSealCount(shopMenu->destInventory, shopMenu->itemId, shopMenu->itemAmount);
    }

    if (canFitItem == FALSE) {
        shopMenu->itemAmount = 0;

        if (shopMenu->martType == MART_TYPE_NORMAL) {
            string = MessageLoader_GetNewString(shopMenu->msgLoader, 7);
        } else if (shopMenu->martType == MART_TYPE_DECOR) {
            string = MessageLoader_GetNewString(shopMenu->msgLoader, 12);
        } else {
            string = MessageLoader_GetNewString(shopMenu->msgLoader, 14);
        }

        StringTemplate_Format(shopMenu->strTemplate, shopMenu->string, string);
        String_Free(string);

        shopMenu->fieldMsgPrinterId = FieldMessage_Print(&shopMenu->windows[SHOP_WINDOW_MESSAGE], shopMenu->string, shopMenu->options, TRUE);
        return SHOP_STATE_FINISH_PURCHASE;
    }

    Shop_SetItemNameToIndex(shopMenu, shopMenu->itemId, 0);
    StringTemplate_SetNumber(shopMenu->strTemplate, 1, shopMenu->itemAmount, 2, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetNumber(shopMenu->strTemplate, 2, shopMenu->itemPrice * shopMenu->itemAmount, 6, PADDING_MODE_NONE, CHARSET_MODE_EN);
    string = MessageLoader_GetNewString(shopMenu->msgLoader, 5);
    StringTemplate_Format(shopMenu->strTemplate, shopMenu->string, string);
    String_Free(string);
    shopMenu->fieldMsgPrinterId = FieldMessage_Print(&shopMenu->windows[SHOP_WINDOW_MESSAGE], shopMenu->string, shopMenu->options, TRUE);
    return SHOP_STATE_SHOW_CONFIRM_PURCHASE;
}

void Shop_ShowQtyTotalItemPurchase(ShopMenu *shopMenu, u8 dontDrawFrame)
{
    String *string, *fmtString;
    u32 stringWidth;

    Window_FillTilemap(&shopMenu->windows[SHOP_WINDOW_QUANTITY_TOTAL_PRICE], 15);

    if (dontDrawFrame == FALSE) {
        Window_DrawStandardFrame(&shopMenu->windows[SHOP_WINDOW_QUANTITY_TOTAL_PRICE], TRUE, 1 + (18 + 12), FIELD_WINDOW_PALETTE_INDEX);
    }

    string = String_Init(24, HEAP_ID_FIELD2);
    fmtString = MessageLoader_GetNewString(shopMenu->msgLoader, 21);
    StringTemplate_SetNumber(shopMenu->strTemplate, 0, shopMenu->itemAmount, 2, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    StringTemplate_Format(shopMenu->strTemplate, string, fmtString);
    Text_AddPrinterWithParams(&shopMenu->windows[SHOP_WINDOW_QUANTITY_TOTAL_PRICE], FONT_SYSTEM, string, 0, 8, TEXT_SPEED_NO_TRANSFER, NULL);
    String_Free(fmtString);

    fmtString = MessageLoader_GetNewString(shopMenu->msgLoader, 22);
    StringTemplate_SetNumber(shopMenu->strTemplate, 0, shopMenu->itemPrice * shopMenu->itemAmount, 6, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    StringTemplate_Format(shopMenu->strTemplate, string, fmtString);
    stringWidth = Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    Text_AddPrinterWithParams(&shopMenu->windows[SHOP_WINDOW_QUANTITY_TOTAL_PRICE], FONT_SYSTEM, string, (12 * 8) - stringWidth, 8, TEXT_SPEED_NO_TRANSFER, NULL);
    String_Free(fmtString);
    String_Free(string);
    Window_ScheduleCopyToVRAM(&shopMenu->windows[SHOP_WINDOW_QUANTITY_TOTAL_PRICE]);
}

