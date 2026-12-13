#include "overlay007/accessory_shop.h"

#include <nitro.h>
#include <string.h>

#include "constants/accessories.h"
#include "constants/field/window.h"

#include "overlay007/shop_menu.h"

#include "bg_window.h"
#include "field_message.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "narc.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "sound_playback.h"
#include "string_list.h"
#include "system.h"
#include "text.h"
#include "unk_020298BC.h"

#include "res/graphics/shop_menu/shop_gra.naix"
#include "res/text/bank/flower_shop.h"

extern const AccessoryShopItem sAccessoryShop_ItemLists[ACCESSORY_SHOP_ITEM_LIST_COUNT];

void AccessoryShop_LoadGraphics(AccessoryShop *shop);
void AccessoryShop_ClearInterface(AccessoryShop *shop);
void AccessoryShop_InitSpriteList(AccessoryShop *shop);
void AccessoryShop_DeleteSpriteList(AccessoryShop *shop);
void AccessoryShop_LoadOptions(AccessoryShop *shop);
void AccessoryShop_ShowMsgBox(AccessoryShopMessageBox *msgbox, BgConfig *bgConfig, enum HeapID heapID, u32 renderDelay);
void AccessoryShop_DeleteMsgBox(AccessoryShopMessageBox *msgbox);
void AccessoryShop_PrintStringToMsgBox(AccessoryShopMessageBox *msgbox, String *string, enum HeapID heapID);
BOOL AccessoryShop_HasMsgBoxFinishedPrinting(AccessoryShopMessageBox *msgbox);
void AccessoryShop_LoadConfirmPurchaseMsg(AccessoryShopMessageBox *msgbox, MessageLoader *msgLoader, enum HeapID heapID, const AccessoryShopItem *items, u32 idx);
void AccessoryShop_LoadSuccessfulPurchaseMsg(AccessoryShopMessageBox *msgbox, MessageLoader *msgLoader, enum HeapID heapID, const AccessoryShopItem *items, u32 idx);
void AccessoryShop_ShowDescBox(AccessoryShopDescBox *descBox, BgConfig *bgConfig, MessageLoader *msgLoader, enum HeapID heapID);
void AccessoryShop_DeleteDescBox(AccessoryShopDescBox *descBox);
void AccessoryShop_UpdateDescBox(AccessoryShopDescBox *descBox, u32 berryId, u32 totalAmount, u32 inBagAmount);
void AccessoryShop_ShowItemList(AccessoryShopItemList *itemList, BgConfig *bgConfig, enum HeapID heapID, const AccessoryShopItem *items, u32 maxItems, MessageLoader *msgLoader, void *param6, AccessoryShopUpdateFunc updateFunc, SpriteList *spriteList);
void AccessoryShop_DeleteItemList(AccessoryShopItemList *itemList);
u32 AccessoryShop_SelectItemListMenu(AccessoryShopItemList *itemList);
void AccessoryShop_UpdateItemListMenu(AccessoryShopItemList *itemList);
void AccessoryShop_HideScrollArrows(AccessoryShopItemList *itemList);
void AccessoryShop_LoadScrollArrowGfx(SpriteResourcesHeader *scrollArrowResource, AccessoryShopItemList *itemList, enum HeapID heapID);
void AccessoryShop_UnloadScrollArrowGfx(AccessoryShopItemList *itemList);
void AccessoryShop_UpdateScrollArrowsVisibility(AccessoryShopItemList *itemList);
void AccessoryShop_ShowYesNoChoice(AccessoryShopYesNoChoice *yesNoChoice, BgConfig *bgConfig, enum HeapID heapID);
void AccessoryShop_DeleteYesNoChoice(AccessoryShopYesNoChoice *yesNoChoice);
u32 AccessoryShop_SelectYesNoChoice(AccessoryShopYesNoChoice *yesNoChoice);
void AccessoryShop_SetDataPointers(AccessoryShopDataPtrs *dataPtr, AccessoryShopDescBox *descBox, const AccessoryShopItem *items, Bag *bag, enum HeapID heapID, BgConfig *bgConfig);
void AccessoryShop_Update(void *ptr, u32 cursorPos);
BOOL AccessoryShop_HasAllAccessories(const FashionCase *fashionCase, const AccessoryShopItem *items, u32 maxItems);
BOOL AccessoryShop_HasEnoughBerries(Bag *bag, const AccessoryShopItem *items, u32 idx, enum HeapID heapID);
BOOL ov7_0224CCE4(const FashionCase *fashionCase, const AccessoryShopItem *items, u32 idx);
void AccessoryShop_DoPurchase(FashionCase *fashionCase, Bag *bag, const AccessoryShopItem *items, u32 idx, enum HeapID heapID);

AccessoryShop *AccessoryShop_New(enum HeapID heapID, SaveData *saveData, BgConfig *bgConfig);

void AccessoryShop_Free(AccessoryShop *shop)
{
    MessageLoader_Free(shop->msgLoader);

    AccessoryShop_ClearInterface(shop);
    AccessoryShop_DeleteSpriteList(shop);

    memset(shop, 0, sizeof(AccessoryShop));
    Heap_Free(shop);
}

BOOL AccessoryShop_Main(AccessoryShop *shop)
{
    String *string;
    u32 input;

    switch (shop->state) {
    case ACCESSORY_SHOP_STATE_LOAD_GREET_MSG:
        AccessoryShop_ShowMsgBox(&shop->msgbox, shop->bgConfig, shop->heapID, shop->renderDelay);
        string = MessageLoader_GetNewString(shop->msgLoader, FlowerShop_Text_Greet);
        AccessoryShop_PrintStringToMsgBox(&shop->msgbox, string, shop->heapID);
        String_Free(string);
        shop->state = ACCESSORY_SHOP_STATE_WAIT_AB_INPUT;
        shop->nextState = ACCESSORY_SHOP_STATE_INIT_ITEM_LIST;
        break;
    case ACCESSORY_SHOP_STATE_INIT_ITEM_LIST:
        if (AccessoryShop_HasAllAccessories(shop->fashionCase, sAccessoryShop_ItemLists, ACCESSORY_SHOP_ITEM_LIST_COUNT)) {
            string = MessageLoader_GetNewString(shop->msgLoader, FlowerShop_Text_Thanks);
            AccessoryShop_PrintStringToMsgBox(&shop->msgbox, string, shop->heapID);
            String_Free(string);
            shop->state = ACCESSORY_SHOP_STATE_WAIT_AB_INPUT;
            shop->nextState = ACCESSORY_SHOP_STATE_FREE_INTERFACE;
        } else {
            shop->state = ACCESSORY_SHOP_STATE_INIT_INTERFACE;
        }
        break;
    case ACCESSORY_SHOP_STATE_INIT_INTERFACE:
        AccessoryShop_ShowDescBox(&shop->descBox, shop->bgConfig, shop->msgLoader, shop->heapID);
        AccessoryShop_SetDataPointers(&shop->dataPtr, &shop->descBox, sAccessoryShop_ItemLists, shop->bag, shop->heapID, shop->bgConfig);
        AccessoryShop_ShowItemList(&shop->itemList, shop->bgConfig, shop->heapID, sAccessoryShop_ItemLists, ACCESSORY_SHOP_ITEM_LIST_COUNT, shop->msgLoader, &shop->dataPtr, AccessoryShop_Update, shop->spriteList);
        // fallthrough
    case ACCESSORY_SHOP_STATE_LOAD_BUY_MSG:
        AccessoryShop_UpdateItemListMenu(&shop->itemList);
        string = MessageLoader_GetNewString(shop->msgLoader, FlowerShop_Text_Purchase);
        AccessoryShop_PrintStringToMsgBox(&shop->msgbox, string, shop->heapID);
        String_Free(string);
        shop->state = ACCESSORY_SHOP_STATE_WAIT_MSGBOX;
        shop->nextState = ACCESSORY_SHOP_STATE_SELECT_ITEM_LIST;
        break;
    case ACCESSORY_SHOP_STATE_SELECT_ITEM_LIST:
        input = AccessoryShop_SelectItemListMenu(&shop->itemList);

        if (input != MENU_NOTHING_CHOSEN && input != MENU_CANCEL) {
            Bg_FillTilemapRect(shop->bgConfig, BG_LAYER_MAIN_3, 0, 0, 0, 32, 18, 17);

            AccessoryShop_HideScrollArrows(&shop->itemList);
            AccessoryShop_LoadConfirmPurchaseMsg(&shop->msgbox, shop->msgLoader, shop->heapID, sAccessoryShop_ItemLists, shop->itemList.cursorPos);

            shop->state = ACCESSORY_SHOP_STATE_WAIT_MSGBOX;
            shop->nextState = ACCESSORY_SHOP_STATE_INIT_YES_NO_CHOICE;

            Sound_PlayEffect(SE_CONFIRM_sseq_3);
        } else if (input == MENU_CANCEL) {
            string = MessageLoader_GetNewString(shop->msgLoader, FlowerShop_Text_PleaseComeAgain);
            AccessoryShop_PrintStringToMsgBox(&shop->msgbox, string, shop->heapID);
            String_Free(string);
            shop->state = ACCESSORY_SHOP_STATE_WAIT_AB_INPUT;
            shop->nextState = ACCESSORY_SHOP_STATE_FREE_INTERFACE;
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
        }
        break;
    case ACCESSORY_SHOP_STATE_INIT_YES_NO_CHOICE:
        AccessoryShop_ShowYesNoChoice(&shop->yesNoChoice, shop->bgConfig, shop->heapID);
        shop->state = ACCESSORY_SHOP_STATE_SELECT_YES_NO_CHOICE;
        break;
    case ACCESSORY_SHOP_STATE_SELECT_YES_NO_CHOICE:
        input = AccessoryShop_SelectYesNoChoice(&shop->yesNoChoice);

        if (input == MENU_YES) {
            if (AccessoryShop_HasEnoughBerries(shop->bag, sAccessoryShop_ItemLists, shop->itemList.cursorPos, shop->heapID) == FALSE) {
                string = MessageLoader_GetNewString(shop->msgLoader, FlowerShop_Text_NotEnoughBerries);
                AccessoryShop_PrintStringToMsgBox(&shop->msgbox, string, shop->heapID);
                String_Free(string);
                shop->state = ACCESSORY_SHOP_STATE_WAIT_AB_INPUT;
                shop->nextState = ACCESSORY_SHOP_STATE_LOAD_BUY_MSG;
                AccessoryShop_DeleteYesNoChoice(&shop->yesNoChoice);
                break;
            }

            if (ov7_0224CCE4(shop->fashionCase, sAccessoryShop_ItemLists, shop->itemList.cursorPos) == FALSE) {
                string = MessageLoader_GetNewString(shop->msgLoader, FlowerShop_Text_CantCarryMoreAccessories);
                AccessoryShop_PrintStringToMsgBox(&shop->msgbox, string, shop->heapID);
                String_Free(string);
                AccessoryShop_DeleteYesNoChoice(&shop->yesNoChoice);
                shop->state = ACCESSORY_SHOP_STATE_WAIT_AB_INPUT;
                shop->nextState = ACCESSORY_SHOP_STATE_LOAD_BUY_MSG;
                break;
            }

            string = MessageLoader_GetNewString(shop->msgLoader, FlowerShop_Text_PurchaseSuccess);
            AccessoryShop_PrintStringToMsgBox(&shop->msgbox, string, shop->heapID);
            String_Free(string);
            AccessoryShop_DeleteYesNoChoice(&shop->yesNoChoice);

            shop->state = ACCESSORY_SHOP_STATE_WAIT_AB_INPUT;
            shop->nextState = ACCESSORY_SHOP_STATE_CONFIRM_PURCHASE;
        } else if (input == MENU_CANCEL) {
            AccessoryShop_DeleteYesNoChoice(&shop->yesNoChoice);
            shop->state = ACCESSORY_SHOP_STATE_LOAD_BUY_MSG;
        }
        break;
    case ACCESSORY_SHOP_STATE_CONFIRM_PURCHASE:
        AccessoryShop_DoPurchase(shop->fashionCase, shop->bag, sAccessoryShop_ItemLists, shop->itemList.cursorPos, shop->heapID);
        AccessoryShop_LoadSuccessfulPurchaseMsg(&shop->msgbox, shop->msgLoader, shop->heapID, sAccessoryShop_ItemLists, shop->itemList.cursorPos);

        if (AccessoryShop_HasAllAccessories(shop->fashionCase, sAccessoryShop_ItemLists, ACCESSORY_SHOP_ITEM_LIST_COUNT)) {
            shop->state = ACCESSORY_SHOP_STATE_WAIT_AB_INPUT;
            shop->nextState = ACCESSORY_SHOP_STATE_LOAD_SHOCKED_MSG;
        } else {
            shop->state = ACCESSORY_SHOP_STATE_WAIT_AB_INPUT;
            shop->nextState = ACCESSORY_SHOP_STATE_LOAD_BUY_MSG;
        }
        break;
    case ACCESSORY_SHOP_STATE_LOAD_SHOCKED_MSG:
        string = MessageLoader_GetNewString(shop->msgLoader, FlowerShop_Text_TradedAllAccessories);
        AccessoryShop_PrintStringToMsgBox(&shop->msgbox, string, shop->heapID);
        String_Free(string);
        shop->state = ACCESSORY_SHOP_STATE_WAIT_AB_INPUT;
        shop->nextState = ACCESSORY_SHOP_STATE_LOAD_THANKS_MSG;
        break;
    case ACCESSORY_SHOP_STATE_LOAD_THANKS_MSG:
        string = MessageLoader_GetNewString(shop->msgLoader, FlowerShop_Text_Thanks);
        AccessoryShop_PrintStringToMsgBox(&shop->msgbox, string, shop->heapID);
        String_Free(string);
        shop->state = ACCESSORY_SHOP_STATE_WAIT_AB_INPUT;
        shop->nextState = ACCESSORY_SHOP_STATE_FREE_INTERFACE;
        break;
    case ACCESSORY_SHOP_STATE_WAIT_MSGBOX:
        if (AccessoryShop_HasMsgBoxFinishedPrinting(&shop->msgbox)) {
            shop->state = shop->nextState;
        }
        break;
    case ACCESSORY_SHOP_STATE_WAIT_AB_INPUT:
        if (AccessoryShop_HasMsgBoxFinishedPrinting(&shop->msgbox)) {
            if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
                shop->state = shop->nextState;
            }
        }
        break;
    case ACCESSORY_SHOP_STATE_FREE_INTERFACE:
        AccessoryShop_DeleteMsgBox(&shop->msgbox);
        AccessoryShop_DeleteDescBox(&shop->descBox);
        AccessoryShop_DeleteItemList(&shop->itemList);
        AccessoryShop_DeleteYesNoChoice(&shop->yesNoChoice);
        return TRUE;
    }

    SpriteList_Update(shop->spriteList);

    return FALSE;
}

void AccessoryShop_LoadOptions(AccessoryShop *shop)
{
    Options *options = SaveData_GetOptions(shop->saveData);

    shop->msgBoxFrame = Options_Frame(options);
    shop->renderDelay = Options_TextFrameDelay(options);
}

void AccessoryShop_LoadGraphics(AccessoryShop *shop)
{
    LoadMessageBoxGraphics(shop->bgConfig, BG_LAYER_MAIN_3, 1, 10, shop->msgBoxFrame, shop->heapID);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(12), shop->heapID);
    LoadStandardWindowGraphics(shop->bgConfig, BG_LAYER_MAIN_3, (1 + (18 + 12)), FIELD_WINDOW_PALETTE_INDEX, 0, shop->heapID);
    Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(FIELD_MESSAGE_PALETTE_INDEX), shop->heapID);
    Bg_ClearTilemap(shop->bgConfig, BG_LAYER_MAIN_3);
}

void AccessoryShop_ClearInterface(AccessoryShop *shop)
{
    Bg_ClearTilemap(shop->bgConfig, BG_LAYER_MAIN_3);
    FieldMessage_LoadTextPalettes(PAL_LOAD_MAIN_BG, TRUE);
}

void AccessoryShop_InitSpriteList(AccessoryShop *shop)
{
    shop->spriteList = SpriteList_InitRendering(2, &shop->g2dRenderer, shop->heapID);
}

void AccessoryShop_DeleteSpriteList(AccessoryShop *shop)
{
    SpriteList_Delete(shop->spriteList);
}

void AccessoryShop_ShowMsgBox(AccessoryShopMessageBox *msgbox, BgConfig *bgConfig, enum HeapID heapID, u32 renderDelay)
{
    if (msgbox->active == TRUE) {
        return;
    }

    msgbox->renderDelay = renderDelay;
    msgbox->window = Window_New(heapID, 1);

    Window_Add(bgConfig, msgbox->window, BG_LAYER_MAIN_3, 2, 19, 27, 4, 12, ((1 + (18 + 12)) + 9));
    Window_FillTilemap(msgbox->window, 15);
    Window_DrawMessageBoxWithScrollCursor(msgbox->window, FALSE, 1, 10);

    msgbox->active = TRUE;
}

void AccessoryShop_DeleteMsgBox(AccessoryShopMessageBox *msgbox)
{
    if (msgbox->active == FALSE) {
        return;
    }

    Window_ClearAndCopyToVRAM(msgbox->window);
    Window_Remove(msgbox->window);
    Windows_Delete(msgbox->window, 1);

    msgbox->active = FALSE;
}

void AccessoryShop_PrintStringToMsgBox(AccessoryShopMessageBox *msgbox, String *string, enum HeapID heapID)
{
    GF_ASSERT(msgbox->string == NULL);

    Window_FillTilemap(msgbox->window, 15);

    msgbox->string = String_Clone(string, heapID);
    msgbox->printerID = Text_AddPrinterWithParamsAndColor(msgbox->window, FONT_MESSAGE, msgbox->string, 0, 0, msgbox->renderDelay, TEXT_COLOR(1, 2, 15), NULL);

    Window_CopyToVRAM(msgbox->window);
}

BOOL AccessoryShop_HasMsgBoxFinishedPrinting(AccessoryShopMessageBox *msgbox)
{
    if (Text_IsPrinterActive(msgbox->printerID) == FALSE) {
        if (msgbox->string != NULL) {
            String_Free(msgbox->string);
            msgbox->string = NULL;
        }

        return TRUE;
    }

    return FALSE;
}

void AccessoryShop_LoadConfirmPurchaseMsg(AccessoryShopMessageBox *msgbox, MessageLoader *msgLoader, enum HeapID heapID, const AccessoryShopItem *items, u32 idx);

void AccessoryShop_LoadSuccessfulPurchaseMsg(AccessoryShopMessageBox *msgbox, MessageLoader *msgLoader, enum HeapID heapID, const AccessoryShopItem *items, u32 idx);

void AccessoryShop_ShowDescBox(AccessoryShopDescBox *descBox, BgConfig *bgConfig, MessageLoader *msgLoader, enum HeapID heapID);

void AccessoryShop_DeleteDescBox(AccessoryShopDescBox *descBox);

void AccessoryShop_UpdateDescBox(AccessoryShopDescBox *descBox, u32 berryId, u32 totalAmount, u32 inBagAmount);

void AccessoryShop_ShowItemList(AccessoryShopItemList *itemList, BgConfig *bgConfig, enum HeapID heapID, const AccessoryShopItem *items, u32 maxItems, MessageLoader *msgLoader, void *param6, AccessoryShopUpdateFunc updateFunc, SpriteList *spriteList);

void AccessoryShop_DeleteItemList(AccessoryShopItemList *itemList);

u32 AccessoryShop_SelectItemListMenu(AccessoryShopItemList *itemList);

void AccessoryShop_UpdateItemListMenu(AccessoryShopItemList *itemList);

void AccessoryShop_HideScrollArrows(AccessoryShopItemList *itemList);

void AccessoryShop_LoadScrollArrowGfx(SpriteResourcesHeader *scrollArrowResource, AccessoryShopItemList *itemList, enum HeapID heapID);

void AccessoryShop_UnloadScrollArrowGfx(AccessoryShopItemList *itemList);

void AccessoryShop_UpdateScrollArrowsVisibility(AccessoryShopItemList *itemList);

void AccessoryShop_SetDataPointers(AccessoryShopDataPtrs *dataPtr, AccessoryShopDescBox *descBox, const AccessoryShopItem *items, Bag *bag, enum HeapID heapID, BgConfig *bgConfig);

void AccessoryShop_Update(void *ptr, u32 cursorPos);

void AccessoryShop_ShowYesNoChoice(AccessoryShopYesNoChoice *yesNoChoice, BgConfig *bgConfig, enum HeapID heapID);

void AccessoryShop_DeleteYesNoChoice(AccessoryShopYesNoChoice *yesNoChoice);

u32 AccessoryShop_SelectYesNoChoice(AccessoryShopYesNoChoice *yesNoChoice);

BOOL AccessoryShop_HasAllAccessories(const FashionCase *fashionCase, const AccessoryShopItem *items, u32 maxItems);

BOOL AccessoryShop_HasEnoughBerries(Bag *bag, const AccessoryShopItem *items, u32 idx, enum HeapID heapID);

BOOL ov7_0224CCE4(const FashionCase *fashionCase, const AccessoryShopItem *items, u32 idx);

void AccessoryShop_DoPurchase(FashionCase *fashionCase, Bag *bag, const AccessoryShopItem *items, u32 idx, enum HeapID heapID);
