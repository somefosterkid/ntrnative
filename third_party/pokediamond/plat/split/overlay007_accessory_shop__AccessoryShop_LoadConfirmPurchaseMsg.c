#include "pch/global_pch.h"
#define MessageLoader_GetNewString NewString_ReadMsgData
#define StringTemplate_Default MessageFormat_New
#define StringTemplate_Format StringExpandPlaceholders
#define StringTemplate_Free MessageFormat_Delete
#define StringTemplate_SetContestAccessoryName BufferFashionName
#define StringTemplate_SetItemNamePlural BufferItemNamePlural
#define StringTemplate_SetNumber BufferIntegerAsString
#define String_Free String_Delete
#define String_Init String_New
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

void AccessoryShop_LoadConfirmPurchaseMsg(AccessoryShopMessageBox *msgbox, MessageLoader *msgLoader, enum HeapID heapID, const AccessoryShopItem *items, u32 idx)
{
    String *fmtString, *string;
    StringTemplate *strTemplate = StringTemplate_Default(heapID);
    string = String_Init(200, heapID);
    fmtString = MessageLoader_GetNewString(msgLoader, FlowerShop_Text_ConfirmPurchase);

    // D/P: always the plural item name (Platinum added the singular case)
    StringTemplate_SetItemNamePlural(strTemplate, 0, items[idx].itemBerryID + FIRST_BERRY_IDX);

    StringTemplate_SetNumber(strTemplate, 1, items[idx].totalAmount, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetContestAccessoryName(strTemplate, 2, items[idx].accessoryID);
    StringTemplate_Format(strTemplate, string, fmtString);

    AccessoryShop_PrintStringToMsgBox(msgbox, string, heapID);

    StringTemplate_Free(strTemplate);
    String_Free(string);
    String_Free(fmtString);
}

void AccessoryShop_LoadSuccessfulPurchaseMsg(AccessoryShopMessageBox *msgbox, MessageLoader *msgLoader, enum HeapID heapID, const AccessoryShopItem *items, u32 idx)
{
    String *fmtString, *string;
    StringTemplate *strTemplate = StringTemplate_Default(heapID);
    string = String_Init(200, heapID);
    fmtString = MessageLoader_GetNewString(msgLoader, FlowerShop_Text_PurchasePostSuccess);

    // D/P: always the plural item name (Platinum added the singular case)
    StringTemplate_SetItemNamePlural(strTemplate, 0, items[idx].itemBerryID + FIRST_BERRY_IDX);

    StringTemplate_SetNumber(strTemplate, 1, items[idx].totalAmount, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
    StringTemplate_SetContestAccessoryName(strTemplate, 2, items[idx].accessoryID);
    StringTemplate_Format(strTemplate, string, fmtString);

    AccessoryShop_PrintStringToMsgBox(msgbox, string, heapID);

    StringTemplate_Free(strTemplate);
    String_Free(string);
    String_Free(fmtString);
}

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
