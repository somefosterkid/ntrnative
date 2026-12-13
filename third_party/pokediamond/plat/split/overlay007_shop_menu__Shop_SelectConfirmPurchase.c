#include "pch/global_pch.h"
#define Bag_TryAddItem Bag_AddItem
#define GameRecords_AddToRecordValue GameStats_Add
#define Item_LoadParam GetItemAttr
#define Menu_ProcessInputAndHandleExit sub_020021AC
#define MessageLoader_GetNewString NewString_ReadMsgData
#define Shop_SetItemNameToIndex ov06_0223E9BC
#define Sound_PlayEffect PlaySE
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_SetBagPocketName BufferPocketName
#define StringTemplate_SetBallSealName BufferSealName
#define StringTemplate_SetBallSealNamePlural BufferSealNamePlural
#define StringTemplate_SetItemName BufferItemName
#define StringTemplate_SetItemNamePlural BufferItemNamePlural
#define String_Free String_Delete
#define TrainerInfo_TakeMoney PlayerProfile_SubMoney
#define Window_EraseMessageBox ClearFrameAndWindow2
#define Window_FillTilemap FillWindowPixelBuffer
#define Window_ScheduleCopyToVRAM ScheduleWindowCopyToVram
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

u8 Shop_SelectConfirmPurchase(ShopMenu *shopMenu)
{
    switch (Menu_ProcessInputAndHandleExit(shopMenu->choiceMenu, HEAP_ID_FIELD2)) {
    case 0: {
        String *string;

        if (shopMenu->martType == MART_TYPE_NORMAL) {
            string = MessageLoader_GetNewString(shopMenu->msgLoader, 6);

            if (shopMenu->itemAmount == 1) {
                StringTemplate_SetItemName(shopMenu->strTemplate, 0, shopMenu->itemId);
            } else {
                StringTemplate_SetItemNamePlural(shopMenu->strTemplate, 0, shopMenu->itemId);
            }

            StringTemplate_SetBagPocketName(shopMenu->strTemplate, 1, Item_LoadParam(shopMenu->itemId, ITEM_PARAM_FIELD_POCKET, HEAP_ID_FIELD2));
        } else {
            if (shopMenu->martType == MART_TYPE_DECOR) {
                Shop_SetItemNameToIndex(shopMenu, shopMenu->itemId, 0);
                string = MessageLoader_GetNewString(shopMenu->msgLoader, 11);
            } else {
                if (shopMenu->itemAmount == 1) {
                    StringTemplate_SetBallSealName(shopMenu->strTemplate, 0, CapsuleMenu_GetSealNameIndex(shopMenu->itemId));
                } else {
                    StringTemplate_SetBallSealNamePlural(shopMenu->strTemplate, 0, CapsuleMenu_GetSealNameIndex(shopMenu->itemId));
                }

                string = MessageLoader_GetNewString(shopMenu->msgLoader, 13);
            }
        }

        StringTemplate_Format(shopMenu->strTemplate, shopMenu->string, string);
        String_Free(string);
        Window_FillTilemap(&shopMenu->windows[SHOP_WINDOW_MESSAGE], 15);
        shopMenu->fieldMsgPrinterId = FieldMessage_Print(&shopMenu->windows[SHOP_WINDOW_MESSAGE], shopMenu->string, shopMenu->options, TRUE);
        Sound_PlayEffect(SEQ_SE_DP_REGI_sseq);
        return SHOP_STATE_CONFIRM_PURCHASE;
    }
    case MENU_CANCEL:
        Window_EraseMessageBox(&shopMenu->windows[SHOP_WINDOW_MESSAGE], FALSE);
        Shop_SetScrollSpritesPositionXY(shopMenu, FALSE);
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], shopMenu->spriteDrawFlags[SHOP_SPRITE_SCROLL_ARROW_UP]);
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], shopMenu->spriteDrawFlags[SHOP_SPRITE_SCROLL_ARROW_DOWN]);
        Shop_SetCursorSpritePalette(shopMenu, FALSE);
        Window_ScheduleCopyToVRAM(&shopMenu->windows[SHOP_WINDOW_ITEM_DESCRIPTION]);
        return SHOP_STATE_SELECT_BUY_MENU;
    }

    return SHOP_STATE_SELECT_CONFIRM_PURCHASE;
}

u8 Shop_ConfirmItemPurchase(ShopMenu *shopMenu)
{
    if (FieldMessage_FinishedPrinting(shopMenu->fieldMsgPrinterId) == FALSE) {
        return SHOP_STATE_CONFIRM_PURCHASE;
    }

    if (shopMenu->martType == MART_TYPE_NORMAL) {
        Bag_TryAddItem(shopMenu->destInventory, shopMenu->itemId, shopMenu->itemAmount, HEAP_ID_FIELD2);
    } else if (shopMenu->martType == MART_TYPE_DECOR) {
        Underground_TryAddGoodPC(shopMenu->destInventory, shopMenu->itemId);
    } else {
        GiveOrTakeSeal(shopMenu->destInventory, shopMenu->itemId, shopMenu->itemAmount);
    }

    TrainerInfo_TakeMoney(shopMenu->trainerInfo, shopMenu->itemPrice * shopMenu->itemAmount);

    GameRecords_AddToRecordValue(shopMenu->records, RECORD_MONEY_SPENT, shopMenu->itemPrice * shopMenu->itemAmount);

    Shop_PrintCurrentMoney(shopMenu, TRUE);

    if (shopMenu->itemAmount > 1) {
        shopMenu->itemPurchaseCount = 2;
    } else {
        if (shopMenu->itemPurchaseCount != 255) {
            shopMenu->itemPurchaseCount++;
        }
    }

    return SHOP_STATE_FINISH_PURCHASE;
}

u8 Shop_FinishPurchase(ShopMenu *shopMenu)
{
    if (FieldMessage_FinishedPrinting(shopMenu->fieldMsgPrinterId) == FALSE) {
        return SHOP_STATE_FINISH_PURCHASE;
    }

    if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
        if (shopMenu->incBuyCount == TRUE) {
            SystemVars_IncrementDepartmentStoreBuyCount(shopMenu->varsFlags);
        }

        if ((shopMenu->martType == MART_TYPE_NORMAL) && (shopMenu->itemId == ITEM_POKE_BALL) && (shopMenu->itemAmount >= 10)) {
            if (Bag_TryAddItem(shopMenu->destInventory, ITEM_PREMIER_BALL, 1, HEAP_ID_FIELD2) == TRUE) {
                String *string = MessageLoader_GetNewString(shopMenu->msgLoader, 10);

                StringTemplate_Format(shopMenu->strTemplate, shopMenu->string, string);
                String_Free(string);
                Window_FillTilemap(&shopMenu->windows[SHOP_WINDOW_MESSAGE], 15);

                shopMenu->fieldMsgPrinterId = FieldMessage_Print(&shopMenu->windows[SHOP_WINDOW_MESSAGE], shopMenu->string, shopMenu->options, TRUE);


                return SHOP_STATE_FINISH_FREE_PREMIER;
            }
        }

        Window_EraseMessageBox(&shopMenu->windows[SHOP_WINDOW_MESSAGE], FALSE);
        Shop_SetScrollSpritesPositionXY(shopMenu, FALSE);
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], shopMenu->spriteDrawFlags[SHOP_SPRITE_SCROLL_ARROW_UP]);
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], shopMenu->spriteDrawFlags[SHOP_SPRITE_SCROLL_ARROW_DOWN]);
        Shop_SetCursorSpritePalette(shopMenu, FALSE);
        Window_ScheduleCopyToVRAM(&shopMenu->windows[SHOP_WINDOW_ITEM_DESCRIPTION]);

        return SHOP_STATE_SELECT_BUY_MENU;
    }

    return SHOP_STATE_FINISH_PURCHASE;
}

u8 Shop_FinishFreePremierBall(ShopMenu *shopMenu)
{
    if (FieldMessage_FinishedPrinting(shopMenu->fieldMsgPrinterId) == FALSE) {
        return SHOP_STATE_FINISH_FREE_PREMIER;
    }

    if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
        Window_EraseMessageBox(&shopMenu->windows[SHOP_WINDOW_MESSAGE], 0);
        Shop_SetScrollSpritesPositionXY(shopMenu, FALSE);
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], shopMenu->spriteDrawFlags[SHOP_SPRITE_SCROLL_ARROW_UP]);
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], shopMenu->spriteDrawFlags[SHOP_SPRITE_SCROLL_ARROW_DOWN]);
        Shop_SetCursorSpritePalette(shopMenu, FALSE);
        Window_ScheduleCopyToVRAM(&shopMenu->windows[SHOP_WINDOW_ITEM_DESCRIPTION]);

        return SHOP_STATE_SELECT_BUY_MENU;
    }

    return SHOP_STATE_FINISH_FREE_PREMIER;
}

