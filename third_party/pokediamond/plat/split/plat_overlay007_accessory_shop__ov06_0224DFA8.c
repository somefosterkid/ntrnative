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

static void AccessoryShop_LoadGraphics(AccessoryShop *shop);
static void AccessoryShop_ClearInterface(AccessoryShop *shop);
static void AccessoryShop_InitSpriteList(AccessoryShop *shop);
static void AccessoryShop_DeleteSpriteList(AccessoryShop *shop);
static void AccessoryShop_LoadOptions(AccessoryShop *shop);
static void AccessoryShop_ShowMsgBox(AccessoryShopMessageBox *msgbox, BgConfig *bgConfig, enum HeapID heapID, u32 renderDelay);
static void AccessoryShop_DeleteMsgBox(AccessoryShopMessageBox *msgbox);
static void AccessoryShop_PrintStringToMsgBox(AccessoryShopMessageBox *msgbox, String *string, enum HeapID heapID);
static BOOL AccessoryShop_HasMsgBoxFinishedPrinting(AccessoryShopMessageBox *msgbox);
static void AccessoryShop_LoadConfirmPurchaseMsg(AccessoryShopMessageBox *msgbox, MessageLoader *msgLoader, enum HeapID heapID, const AccessoryShopItem *items, u32 idx);
static void AccessoryShop_LoadSuccessfulPurchaseMsg(AccessoryShopMessageBox *msgbox, MessageLoader *msgLoader, enum HeapID heapID, const AccessoryShopItem *items, u32 idx);
static void AccessoryShop_ShowDescBox(AccessoryShopDescBox *descBox, BgConfig *bgConfig, MessageLoader *msgLoader, enum HeapID heapID);
static void AccessoryShop_DeleteDescBox(AccessoryShopDescBox *descBox);
static void AccessoryShop_UpdateDescBox(AccessoryShopDescBox *descBox, u32 berryId, u32 totalAmount, u32 inBagAmount);
void AccessoryShop_ShowItemList(AccessoryShopItemList *itemList, BgConfig *bgConfig, enum HeapID heapID, const AccessoryShopItem *items, u32 maxItems, MessageLoader *msgLoader, void *param6, AccessoryShopUpdateFunc updateFunc, SpriteList *spriteList);
static void AccessoryShop_DeleteItemList(AccessoryShopItemList *itemList);
static u32 AccessoryShop_SelectItemListMenu(AccessoryShopItemList *itemList);
static void AccessoryShop_UpdateItemListMenu(AccessoryShopItemList *itemList);
static void AccessoryShop_HideScrollArrows(AccessoryShopItemList *itemList);
void AccessoryShop_LoadScrollArrowGfx(SpriteResourcesHeader *scrollArrowResource, AccessoryShopItemList *itemList, enum HeapID heapID);
static void AccessoryShop_UnloadScrollArrowGfx(AccessoryShopItemList *itemList);
static void AccessoryShop_UpdateScrollArrowsVisibility(AccessoryShopItemList *itemList);
static void AccessoryShop_ShowYesNoChoice(AccessoryShopYesNoChoice *yesNoChoice, BgConfig *bgConfig, enum HeapID heapID);
static void AccessoryShop_DeleteYesNoChoice(AccessoryShopYesNoChoice *yesNoChoice);
static u32 AccessoryShop_SelectYesNoChoice(AccessoryShopYesNoChoice *yesNoChoice);
static void AccessoryShop_SetDataPointers(AccessoryShopDataPtrs *dataPtr, AccessoryShopDescBox *descBox, const AccessoryShopItem *items, Bag *bag, enum HeapID heapID, BgConfig *bgConfig);
static void AccessoryShop_Update(void *ptr, u32 cursorPos);
static BOOL AccessoryShop_HasAllAccessories(const FashionCase *fashionCase, const AccessoryShopItem *items, u32 maxItems);
static BOOL AccessoryShop_HasEnoughBerries(Bag *bag, const AccessoryShopItem *items, u32 idx, enum HeapID heapID);
static BOOL ov7_0224CCE4(const FashionCase *fashionCase, const AccessoryShopItem *items, u32 idx);
static void AccessoryShop_DoPurchase(FashionCase *fashionCase, Bag *bag, const AccessoryShopItem *items, u32 idx, enum HeapID heapID);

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

void AccessoryShop_ShowItemList(AccessoryShopItemList *itemList, BgConfig *bgConfig, enum HeapID heapID, const AccessoryShopItem *items, u32 maxItems, MessageLoader *msgLoader, void *param6, AccessoryShopUpdateFunc updateFunc, SpriteList *spriteList)
{
    int i;
    String *fmtString;
    SpriteResourcesHeader scrollArrowResource;
    SpriteListTemplate scrollArrowCellParams;
    static const u8 scrollArrowsYPos[ACCESSORY_SHOP_SPRITE_COUNT] = {
        8, 136
    };
    static ListMenuTemplate listTemplate = {
        .choices = NULL,
        .cursorCallback = NULL,
        .printCallback = NULL,
        .window = NULL,
        .count = 0,
        .maxDisplay = MAX_ITEM_SHOWN,
        .headerXOffset = 0,
        .textXOffset = 16,
        .cursorXOffset = 0,
        .yOffset = 8,
        .textColorFg = 1,
        .textColorBg = 15,
        .textColorShadow = 2,
        .letterSpacing = 0,
        .lineSpacing = 0,
        .pagerMode = PAGER_MODE_NONE,
        .fontID = FONT_SYSTEM,
        .cursorType = 0,
        .parent = NULL
    };

    if (itemList->active == TRUE) {
        return;
    }

    itemList->active = TRUE;
    itemList->maxListItems = maxItems + 1;
    itemList->unk_130 = param6;
    itemList->updateFunc = updateFunc;
    itemList->window = Window_New(heapID, 1);

    Window_Add(bgConfig, itemList->window, BG_LAYER_MAIN_3, 17, 1, 14, 16, FIELD_MESSAGE_PALETTE_INDEX, ((((1 + (18 + 12)) + 9) + (27 * 4)) + (14 * 6)));

    itemList->strTemplate = StringTemplate_Default(heapID);
    itemList->tempString = String_Init(32, heapID);

    fmtString = MessageLoader_GetNewString(msgLoader, FlowerShop_Text_BerryNameFormat);

    for (i = 0; i < maxItems; i++) {
        StringTemplate_SetContestAccessoryName(itemList->strTemplate, 0, items[i].accessoryID);
        StringTemplate_Format(itemList->strTemplate, itemList->tempString, fmtString);

        itemList->string[i] = String_Clone(itemList->tempString, heapID);
        itemList->strList[i].entry = itemList->string[i];
        itemList->strList[i].index = i;
    }

    itemList->string[maxItems] = MessageLoader_GetNewString(msgLoader, FlowerShop_Text_Exit);
    itemList->strList[maxItems].entry = itemList->string[maxItems];
    itemList->strList[maxItems].index = maxItems;

    StringTemplate_Free(itemList->strTemplate);
    String_Free(itemList->tempString);
    String_Free(fmtString);

    listTemplate.window = itemList->window;
    listTemplate.count = itemList->maxListItems;
    listTemplate.choices = itemList->strList;

    itemList->listMenu = ListMenu_New(&listTemplate, 0, 0, heapID);

    Window_DrawStandardFrame(itemList->window, FALSE, (1 + (18 + 12)), FIELD_WINDOW_PALETTE_INDEX);

    for (i = 0; i < ACCESSORY_SHOP_RES_IDX_COUNT; i++) {
        itemList->spriteResCollections[i] = SpriteResourceCollection_New(1, i, heapID);
    }

    AccessoryShop_LoadScrollArrowGfx(&scrollArrowResource, itemList, heapID);

    scrollArrowCellParams.list = spriteList;
    scrollArrowCellParams.resourceData = &scrollArrowResource;
    scrollArrowCellParams.priority = 0;
    scrollArrowCellParams.vramType = NNS_G2D_VRAM_TYPE_2DMAIN;
    scrollArrowCellParams.heapID = heapID;
    scrollArrowCellParams.position.x = 192 * FX32_ONE;

    for (i = 0; i < ACCESSORY_SHOP_SPRITE_COUNT; i++) {
        scrollArrowCellParams.position.y = scrollArrowsYPos[i] * FX32_ONE;
        itemList->sprites[i] = SpriteList_Add(&scrollArrowCellParams);

        Sprite_SetAnim(itemList->sprites[i], i);
        Sprite_SetAnimateFlag(itemList->sprites[i], TRUE);
    }
}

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
