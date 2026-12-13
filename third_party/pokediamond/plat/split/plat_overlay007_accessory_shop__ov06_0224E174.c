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

void AccessoryShop_Free(AccessoryShop *shop);

BOOL AccessoryShop_Main(AccessoryShop *shop);

void AccessoryShop_LoadOptions(AccessoryShop *shop);

void AccessoryShop_LoadGraphics(AccessoryShop *shop);

void AccessoryShop_ClearInterface(AccessoryShop *shop);

void AccessoryShop_InitSpriteList(AccessoryShop *shop);

void AccessoryShop_DeleteSpriteList(AccessoryShop *shop);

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

void AccessoryShop_DeleteItemList(AccessoryShopItemList *itemList)
{
    int i;

    if (itemList->active == FALSE) {
        return;
    }

    for (i = 0; i < ACCESSORY_SHOP_SPRITE_COUNT; i++) {
        Sprite_Delete(itemList->sprites[i]);
    }

    AccessoryShop_UnloadScrollArrowGfx(itemList);

    for (i = 0; i < itemList->maxListItems; i++) {
        String_Free(itemList->string[i]);
    }

    ListMenu_Free(itemList->listMenu, NULL, NULL);
    Window_ClearAndCopyToVRAM(itemList->window);
    Window_Remove(itemList->window);
    Windows_Delete(itemList->window, 1);

    itemList->active = TRUE; // a mistake?
}

u32 AccessoryShop_SelectItemListMenu(AccessoryShopItemList *itemList)
{
    u16 cursorPos;
    u32 input = ListMenu_ProcessInput(itemList->listMenu);

    if (input == MENU_NOTHING_CHOSEN) {
        ListMenu_CalcTrueCursorPos(itemList->listMenu, &cursorPos);

        if (itemList->cursorPos != cursorPos) {
            itemList->cursorPos = cursorPos;
            itemList->updateFunc(itemList->unk_130, itemList->cursorPos);

            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            AccessoryShop_UpdateScrollArrowsVisibility(itemList);
        }
    } else if (input != MENU_CANCEL) {
        if (itemList->cursorPos == (itemList->maxListItems - 1)) {
            input = MENU_CANCEL;
        }
    }

    return input;
}

void AccessoryShop_UpdateItemListMenu(AccessoryShopItemList *itemList)
{
    itemList->updateFunc(itemList->unk_130, itemList->cursorPos);

    Window_DrawStandardFrame(itemList->window, FALSE, (1 + (18 + 12)), FIELD_WINDOW_PALETTE_INDEX);
    AccessoryShop_UpdateScrollArrowsVisibility(itemList);
}

void AccessoryShop_HideScrollArrows(AccessoryShopItemList *itemList)
{
    Sprite_SetDrawFlag(itemList->sprites[ACCESSORY_SHOP_SPRITE_SCROLL_TOP_ARROW], FALSE);
    Sprite_SetDrawFlag(itemList->sprites[ACCESSORY_SHOP_SPRITE_SCROLL_BOTTOM_ARROW], FALSE);
}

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
