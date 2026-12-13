#include "pch/global_pch.h"
#define Bg_ClearTilemap BgClearTilemapBufferAndCommit
#define Camera_Move Camera_OffsetLookAtPosAndTarget
#define Font_CalcStringWidth sub_02002E14
#define Item_LoadDescription GetItemDescIntoString
#define ListMenu_Free DestroyListMenu
#define ListMenu_GetAttribute ListMenuGetTemplateField
#define ListMenu_GetListAndCursorPos ListMenuGetScrollAndRow
#define ListMenu_New ListMenuInit
#define MessageLoader_Free DestroyMsgData
#define MessageLoader_GetNewString NewString_ReadMsgData
#define MessageLoader_Init NewMsgDataFromNarc
#define Shop_GetItemPrice ov06_0223EA08
#define Shop_SetItemNameToIndex ov06_0223E9BC
#define Sound_PlayEffect PlaySE
#define StringList_AddFromMessageBank ListMenuItems_AppendFromMsgData
#define StringList_AddFromString ListMenuItems_AddItem
#define StringList_Free ListMenuItems_Delete
#define StringList_New ListMenuItems_New
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_SetNumber BufferIntegerAsString
#define String_Free String_Delete
#define String_Init String_New
#define Text_AddPrinterWithParams AddTextPrinterParameterized
#define Text_AddPrinterWithParamsAndColor AddTextPrinterParameterized2
#define TrainerInfo_Money PlayerProfile_GetMoney
#define Window_ClearAndCopyToVRAM ClearWindowTilemapAndCopyToVram
#define Window_DrawMessageBoxWithScrollCursor DrawFrameAndWindow2
#define Window_DrawStandardFrame DrawFrameAndWindow1
#define Window_FillRectWithColor FillWindowPixelRect
#define Window_FillTilemap FillWindowPixelBuffer
#define Window_ScheduleCopyToVRAM ScheduleWindowCopyToVram
#define sShop_ItemListMenuTemplate ov06_0224F38C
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

u8 Shop_MoveCamera(ShopMenu *shopMenu)
{
    if (shopMenu->cameraPosCurr != shopMenu->cameraPosDest) {
        VecFx32 targetPosDelta = { 8 * FX32_ONE, 0, 0 };

        Camera_Move(&targetPosDelta, shopMenu->camera);
        shopMenu->cameraPosCurr++;
        return SHOP_STATE_MOVE_CAMERA;
    }

    shopMenu->cameraPosCurr = 0;

    Shop_DrawSprites(shopMenu);
    Shop_LoadGraphics(shopMenu);
    Shop_SetBgPriorities(shopMenu);
    Shop_InitItemsList(shopMenu);
    Shop_PrintCurrentMoney(shopMenu, FALSE);

    return SHOP_STATE_SELECT_BUY_MENU;
}


u32 Shop_GetItemId(ShopMenu *shopMenu, u16 itemId)
{
    if (shopMenu->martType == MART_TYPE_DECOR) {
        return itemId;
    } else if (shopMenu->martType == MART_TYPE_SEAL) {
        return CapsuleMenu_GetSealNameIndex(itemId);
    }

    return itemId;
}

void Shop_InitItemsList(ShopMenu *shopMenu)
{
    MessageLoader *itemNames;
    String *string;
    ListMenuTemplate listTemplate;
    u32 i;

    if (shopMenu->martType == MART_TYPE_NORMAL) {
        itemNames = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_ITEM_NAMES, HEAP_ID_FIELD2);
    } else if (shopMenu->martType == MART_TYPE_DECOR) {
        itemNames = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_GOODS, HEAP_ID_FIELD2);
    } else {
        itemNames = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_BALL_SEAL_NAMES, HEAP_ID_FIELD2);
    }

    shopMenu->itemsList = StringList_New(shopMenu->itemsCount + 1, HEAP_ID_FIELD2);

    for (i = 0; i < shopMenu->itemsCount; i++) {
        string = MessageLoader_GetNewString(itemNames, Shop_GetItemId(shopMenu, shopMenu->itemsPtr[i]));
        StringList_AddFromString(shopMenu->itemsList, string, shopMenu->itemsPtr[i]);
        String_Free(string);
    }

    StringList_AddFromMessageBank(shopMenu->itemsList, shopMenu->msgLoader, DP_SHOP_MSG_CANCEL, MENU_CANCEL);
    MessageLoader_Free(itemNames);

    listTemplate = sShop_ItemListMenuTemplate;
    listTemplate.choices = shopMenu->itemsList;
    listTemplate.window = &shopMenu->windows[SHOP_WINDOW_ITEM_LIST];
    listTemplate.count = shopMenu->itemsCount + 1;
    listTemplate.parent = (void *)shopMenu;

    shopMenu->listMenu = ListMenu_New(&listTemplate, 0, 0, HEAP_ID_FIELD2);
}

void Shop_MenuCursorCallback(ListMenu *menu, u32 index, u8 onInit)
{
    ShopMenu *shopMenu = (ShopMenu *)ListMenu_GetAttribute(menu, LIST_MENU_PARENT);

    if (onInit != TRUE) {
        Sound_PlayEffect(SEQ_SE_DP_BAG_004_sseq);
    }

    Window_FillTilemap(&shopMenu->windows[SHOP_WINDOW_ITEM_DESCRIPTION], 0);

    if (index != MENU_CANCEL) {
        String *string;

        if (shopMenu->martType == MART_TYPE_NORMAL) {
            string = String_Init(130, HEAP_ID_FIELD2);
            Item_LoadDescription(string, index, HEAP_ID_FIELD2);
        } else if (shopMenu->martType == MART_TYPE_DECOR) {
            MessageLoader *loader;

            loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_UNDERGROUND_GOODS, HEAP_ID_FIELD2);
            string = MessageLoader_GetNewString(loader, DP_UNDERGROUND_GOOD_DESCRIPTIONS_START + index);
            MessageLoader_Free(loader);
        } else {
            MessageLoader *loader;

            loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_BALL_SEAL_DESCRIPTIONS, HEAP_ID_FIELD2);
            string = MessageLoader_GetNewString(loader, CapsuleMenu_GetSealNonAlphabetIndex(index));
            MessageLoader_Free(loader);
        }

        Text_AddPrinterWithParamsAndColor(&shopMenu->windows[SHOP_WINDOW_ITEM_DESCRIPTION], FONT_SYSTEM, string, 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
        String_Free(string);
        Shop_ChangeItemIconGfx(shopMenu, index);
    } else {
        Shop_ChangeItemIconGfx(shopMenu, SHOP_ITEM_END);
    }

    Window_ScheduleCopyToVRAM(&shopMenu->windows[SHOP_WINDOW_ITEM_DESCRIPTION]);

    u32 count;
    u16 listPos, cursorPos;

    ListMenu_GetListAndCursorPos(menu, &listPos, &cursorPos);

    if (listPos == FALSE) {
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], FALSE);
    } else {
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], TRUE);
    }

    count = ListMenu_GetAttribute(menu, LIST_MENU_COUNT);

    if ((count > MAX_ITEM_SHOWN) && (count > listPos + MAX_ITEM_SHOWN)) {
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], TRUE);
    } else {
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], FALSE);
    }
}

void Shop_MenuPrintCallback(ListMenu *menu, u32 index, u8 yOffset)
{
    ShopMenu *shopMenu = (ShopMenu *)ListMenu_GetAttribute(menu, LIST_MENU_PARENT);

    if (index != MENU_CANCEL) {
        String *string, *fmtString;
        u32 price, strWidth;

        price = Shop_GetItemPrice(shopMenu, index);
        string = String_Init(12, HEAP_ID_FIELD2);
        fmtString = MessageLoader_GetNewString(shopMenu->msgLoader, DP_SHOP_MSG_PRICE);

        StringTemplate_SetNumber(shopMenu->strTemplate, 0, price, 4, PADDING_MODE_SPACES, CHARSET_MODE_EN);
        StringTemplate_Format(shopMenu->strTemplate, string, fmtString);

        strWidth = Font_CalcStringWidth(FONT_SYSTEM, string, 0);
        Text_AddPrinterWithParamsAndColor(&shopMenu->windows[SHOP_WINDOW_ITEM_LIST], FONT_SYSTEM, string, (18 * 8) - strWidth, yOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);

        String_Free(fmtString);
        String_Free(string);
    }
}

void Shop_PrintCurrentMoney(ShopMenu *shopMenu, u8 clearCurrMoney)
{
    String *string, *fmtString;
    u32 currMoney, strWidth;

    if (clearCurrMoney == FALSE) {
        Window_FillTilemap(&shopMenu->windows[SHOP_WINDOW_CURRENT_MONEY], 15);
        Window_DrawStandardFrame(&shopMenu->windows[SHOP_WINDOW_CURRENT_MONEY], TRUE, 1 + (18 + 12), FIELD_WINDOW_PALETTE_INDEX);

        fmtString = MessageLoader_GetNewString(shopMenu->msgLoader, DP_SHOP_MSG_YOUR_MONEY);
        Text_AddPrinterWithParams(&shopMenu->windows[SHOP_WINDOW_CURRENT_MONEY], FONT_SYSTEM, fmtString, 0, 0, TEXT_SPEED_NO_TRANSFER, NULL);
        String_Free(fmtString);
    } else {
        Window_FillRectWithColor(&shopMenu->windows[SHOP_WINDOW_CURRENT_MONEY], 15, 0, 16, 10 * 8, 16);
    }

    string = String_Init(16, HEAP_ID_FIELD2);
    fmtString = MessageLoader_GetNewString(shopMenu->msgLoader, DP_SHOP_MSG_MONEY_AMOUNT);
    currMoney = TrainerInfo_Money(shopMenu->trainerInfo);

    StringTemplate_SetNumber(shopMenu->strTemplate, 0, currMoney, 6, PADDING_MODE_SPACES, CHARSET_MODE_EN);
    StringTemplate_Format(shopMenu->strTemplate, string, fmtString);

    strWidth = Font_CalcStringWidth(FONT_SYSTEM, string, 0);
    Text_AddPrinterWithParams(&shopMenu->windows[SHOP_WINDOW_CURRENT_MONEY], FONT_SYSTEM, string, (10 * 8) - strWidth, 16, TEXT_SPEED_NO_TRANSFER, NULL);

    String_Free(fmtString);
    String_Free(string);
    Window_ScheduleCopyToVRAM(&shopMenu->windows[SHOP_WINDOW_CURRENT_MONEY]);
}

u8 Shop_SelectBuyMenu(ShopMenu *shopMenu)
{
    u32 input;
    u16 prevPos, currPos;

    ListMenu_GetListAndCursorPos(shopMenu->listMenu, NULL, &prevPos);
    input = ListMenu_ProcessInput(shopMenu->listMenu);
    ListMenu_GetListAndCursorPos(shopMenu->listMenu, NULL, &currPos);

    if (prevPos != currPos) {
        Sprite_SetPositionXY(shopMenu->sprites[SHOP_SPRITE_CURSOR], 176, 24 + currPos * 16);
    }

    switch (input) {
    case MENU_NOTHING_CHOSEN:
        break;
    case MENU_CANCEL:
        ListMenu_Free(shopMenu->listMenu, NULL, NULL);
        StringList_Free(shopMenu->itemsList);
        Shop_DestroyStaticWindows(shopMenu);
        Shop_RestoreBgPriorities(shopMenu);
        Bg_ClearTilemap(shopMenu->bgConfig, BG_LAYER_MAIN_1);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        return SHOP_STATE_MOVE_CAMERA_BACK;
    default: {
        String *string;
        u32 currMoney;

        shopMenu->spriteDrawFlags[SHOP_SPRITE_SCROLL_ARROW_UP] = Sprite_GetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP]);
        shopMenu->spriteDrawFlags[SHOP_SPRITE_SCROLL_ARROW_DOWN] = Sprite_GetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN]);

        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_UP], FALSE);
        Sprite_SetDrawFlag(shopMenu->sprites[SHOP_SPRITE_SCROLL_ARROW_DOWN], FALSE);
        Shop_SetCursorSpritePalette(shopMenu, TRUE);

        Window_FillTilemap(&shopMenu->windows[SHOP_WINDOW_MESSAGE], 15);
        Window_ClearAndCopyToVRAM(&shopMenu->windows[SHOP_WINDOW_ITEM_DESCRIPTION]);
        Window_DrawMessageBoxWithScrollCursor(&shopMenu->windows[SHOP_WINDOW_MESSAGE], FALSE, 1, 10);

        shopMenu->itemId = input;
        shopMenu->itemAmount = 1;
        shopMenu->itemPrice = Shop_GetItemPrice(shopMenu, shopMenu->itemId);
        currMoney = TrainerInfo_Money(shopMenu->trainerInfo);

        if (currMoney < shopMenu->itemPrice) {
            string = MessageLoader_GetNewString(shopMenu->msgLoader, DP_SHOP_MSG_NOT_ENOUGH_MONEY);
            StringTemplate_Format(shopMenu->strTemplate, shopMenu->string, string);
            String_Free(string);
            shopMenu->fieldMsgPrinterId = FieldMessage_Print(&shopMenu->windows[SHOP_WINDOW_MESSAGE], shopMenu->string, shopMenu->options, TRUE);
            return SHOP_STATE_FINISH_PURCHASE;
        }

        if (shopMenu->martType == MART_TYPE_DECOR) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            return Shop_ShowPurchaseMessage(shopMenu);
        }

        shopMenu->itemAmountMax = currMoney / shopMenu->itemPrice;

        if (shopMenu->itemAmountMax > 99) {
            shopMenu->itemAmountMax = 99;
        }

        Shop_SetItemNameToIndex(shopMenu, shopMenu->itemId, 0);

        string = MessageLoader_GetNewString(shopMenu->msgLoader, DP_SHOP_MSG_HOW_MANY);
        StringTemplate_Format(shopMenu->strTemplate, shopMenu->string, string);
        String_Free(string);

        shopMenu->fieldMsgPrinterId = FieldMessage_Print(&shopMenu->windows[SHOP_WINDOW_MESSAGE], shopMenu->string, shopMenu->options, 1);

        Shop_SetScrollSpritesPositionXY(shopMenu, TRUE);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        return SHOP_STATE_SHOW_PURCHASE_MENU;
    }
    }

    return SHOP_STATE_SELECT_BUY_MENU;
}
