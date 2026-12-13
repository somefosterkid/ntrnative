#include "applications/bag/main.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/map_load.h"
#include "constants/heap.h"
#include "constants/items.h"

#include "struct_defs/special_encounter.h"

#include "applications/bag/application.h"
#include "applications/bag/sprites.h"
#include "applications/bag/windows.h"

#include "bag.h"
#include "bag_context.h"
#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "item_use_functions.h"
#include "list_menu.h"
#include "math_util.h"
#include "menu.h"
#include "message.h"
#include "narc.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "render_text.h"
#include "render_window.h"
#include "save_player.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "special_encounter.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "trainer_info.h"
#include "unk_0208C098.h"
#include "vram_transfer.h"

#include "res/graphics/bag/bag_graphics.naix"
#include "res/text/bank/bag.h"

#define DIAL_CENTER_X      (HW_LCD_WIDTH / 2)
#define DIAL_CENTER_Y      80
#define DIAL_RADIUS        80
#define DIAL_BUTTON_RADIUS 24

#define BASE_TILE_BAG_WINDOW_FRAME (1024 - STANDARD_WINDOW_TILE_COUNT)
#define BASE_TILE_MSG_BOX_FRAME    (BASE_TILE_BAG_WINDOW_FRAME - SCROLLING_MESSAGE_BOX_TILE_COUNT)

#define ITEM_LIST_EMPTY_ENTRY -3

enum ItemListInput {
    ITEM_LIST_INPUT_NONE = 0,
    ITEM_LIST_INPUT_SELECT_ITEM,
    ITEM_LIST_INPUT_MOVE_ITEM,
    ITEM_LIST_INPUT_EXIT_BAG,
};

enum BagApplicationState {
    BAG_APP_STATE_WAIT_INITIAL_SCREEN_FADE = 0,
    BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL,
    BAG_APP_STATE_SWITCH_POCKET,
    BAG_APP_STATE_MOVING_ITEM,
    BAG_APP_STATE_WAIT_SELECT_ITEM_ACTION,
    BAG_APP_STATE_UNUSED_5,
    BAG_APP_STATE_UNUSED_6,
    BAG_APP_STATE_SELECT_ITEM_TRASH_COUNT,
    BAG_APP_STATE_SHOW_CONFIRM_TRASH_MSG,
    BAG_APP_STATE_CONFIRM_TRASH,
    BAG_APP_STATE_RESOLVE_TRASH,
    BAG_APP_STATE_SHOWING_TRASHED_MSG,
    BAG_APP_STATE_SHOWING_ITEM_USE_MSG,
    BAG_APP_STATE_RUN_ITEM_USE_TASK,
    BAG_APP_STATE_SELECT_ITEM_TO_GIVE,
    BAG_APP_STATE_SHOWING_ITEM_CANT_BE_HELD_MSG,
    BAG_APP_STATE_SELECT_ITEM_TO_SELL,
    BAG_APP_STATE_WAIT_SELL_HOW_MANY_MSG,
    BAG_APP_STATE_SELECT_ITEM_SELL_COUNT,
    BAG_APP_STATE_PRINT_CONFIRM_SALE_MSG,
    BAG_APP_STATE_CONFIRM_SALE,
    BAG_APP_STATE_RESOLVE_SALE,
    BAG_APP_STATE_SHOWING_ITEMS_SOLD_MSG,
    BAG_APP_STATE_SELECT_ITEM_GARDENING,
    BAG_APP_STATE_EXIT,
};

typedef struct PocketButtonCoordinateLists {
    const u8 *buttonSprite;
    const TouchScreenRect *buttonTouchRect;
} PocketButtonCoordinateLists;

void RetrieveSaveData(BagController *controller);
void BagUIVBlankCB(void *data);
void SetVRAMBanks(void);
void SetupBGLayers(BgConfig *bgConfig);
void FreeBGLayers(BgConfig *bgConfig);
void LoadGraphics(BagController *controller);
u8 ProcessItemListMenuInput(BagController *interface);
u8 CheckPocketChange_DPad(BagController *controller);
int ProcessMenuInput_SelectAction(BagController *controller);
void LoadCurrentPocketItemNames(BagController *controller);
void LimitItemListScroll(u16 *cursorScroll, u16 *cursorPos, u8 numEntries);
void RestrictItemListCursor(u16 *cursorScroll, u16 *cursorPos, u8 numEntries, u8 numVisibleSlots);
void CreateItemListMenu(BagController *controller, u16 initialScroll, u16 initialPos);
void ItemListMenuCursorCB(ListMenu *menu, u32 index, u8 onInit);
void ItemListMenuPrintCB(ListMenu *menu, u32 index, u8 yOffset);
void FreeItemListMenu(BagController *controller);
void CountAccessiblePockets(BagController *controller);
void CalcPocketSelectorIconsPos(BagController *controller);
int CheckPlayerPressedPocketButton(BagController *controller);
void StepPocketSelectorArrowsAnim(BagController *controller);
u8 CheckPocketChange_Touch(BagController *controller);
int CheckPlayerHeldPocketButton(BagController *controller);
u8 StepPocketSelectorAnim(BagController *controller);
void DrawPocketButton(BagController *interface, u8 pocketIdx, u8 buttonState);
void DrawTouchScreenButtons(BagController *controller);
u8 CanMoveSelectedEntry(BagController *controller);
void StartMovingItem(BagController *controller);
u8 ProcessItemListInput_MovingItem(BagController *controller);
void MoveItemToCurrentPosition(BagController *controller);
void StopMovingItem(BagController *controller);
void SwitchSpritesForSorting(BagController *interface);
void SetupPocketChangeFromDPad(BagController *controller);
void SetupPocketChangeFromTouch(BagController *controller);
void SetupPocketSwitch(BagController *controller);
u8 DoPocketSwitch(BagController *controller);
u8 DoDPadPocketSwitch(BagController *controller);
u8 StepPocketSwitchPressedButtonAnim(BagController *controller);
u8 StepPocketSelectorAnim(BagController *controller);
void SetupTextLoaders(BagController *controller);
void MakeItemActionsMenu(BagController *controller);
void InitItemNameBuffers(BagController *controller);
void FreeItemNameBuffers(BagController *controller);
int ItemActionFunc_Use(BagController *controller);
int ItemActionFunc_CheckTag(BagController *controller);
int ItemActionFunc_Confirm(BagController *controller);
int ItemActionFunc_Trash(BagController *controller);
int ItemActionFunc_Give(BagController *controller);
int ItemActionFunc_Register(BagController *controller);
int ItemActionFunc_Deselect(BagController *controller);
int ProcessItemListInput_Normal(BagController *controller);
int ProcessItemListInput_SellItems(BagController *controller);
int CheckPlayerDismissedItemsSoldMsg(BagController *interface);
int ShowSaleCountValueWindow(BagController *controller);
int ProcessItemCountInput_SellCount(BagController *interface);
int WaitConfirmSaleMsgPrinted(BagController *controller);
int ProcessMenuInput_ConfirmSale(BagController *interface);
int ResolveSale(BagController *interface);
int CheckPlayerDismissedItemUseMsg(BagController *interface);
int ProcessItemCountInput_TrashCount(BagController *controller);
int ShowConfirmTrashMenu(BagController *controller);
int ProcessMenuInput_ConfirmTrash(BagController *controller);
int ResolveTrash(BagController *controller);
int CheckPlayerDismissedTrashedMsg(BagController *controller);
int ProcessItemListInput_GiveToMon(BagController *controller);
int CheckPlayerDismissedItemCantBeHeldMsg(BagController *controller);
int ProcessItemListInput_Gardening(BagController *controller);
void RestoreCursorPosition(BagController *controller);
void SaveCursorPosition(BagController *controller);
int HandleItemUsed(BagController *interface);
int RunItemUseCallback(BagController *controller);
int TMHMUseTask(BagController *controller);
BOOL UseItemInBag(BagController *controller, u16 item);
String *TryUseRepel(BagController *controller, u16 item);
void TrashSelectedItem(BagController *controller);
int InBagItemUseTask(BagController *controller);
void ToggleHideItemSprite(BagController *controller, u8 hide);
BOOL CheckDialButtonPressed(BagController *controller);
void DrawDialButton(BagController *controller, u8 buttonState);
void StepDialButtonPressedAnim(BagController *controller);
void RotateDial(BagController *controller, s8 angle);
BOOL CheckDialScroll_Menu(BagController *controller);
BOOL CalcDialScroll(BagController *controller, u16 stepAngle);
BOOL CheckItemListDialScroll_Normal(BagController *controller);
BOOL CheckItemListDialScroll_Sorting(BagController *interface);
BOOL CheckDialItemAmountChange(BagController *controller, s16 *amount, u16 maxValue);
BOOL DoItemListInput_Normal(BagController *interface, u16 input);
BOOL DoItemListInput_Sorting(BagController *interface, u16 input);
BOOL DoMenuInput(BagController *controller, u8 input);

extern const ApplicationManagerTemplate gBagApplicationTemplate;

extern const ListMenuTemplate sItemListMenuTemplate;

// clang-format off
extern const u8 sPocketButtonSpritesPositions_8Pockets[16];

extern const TouchScreenRect sPocketButtonTouchRectangles_8Pockets[9];

extern const u8 sPocketButtonSpritesPositions_4Pockets[8];

extern const TouchScreenRect sPocketButtonTouchRectangles_4Pockets[5];

extern const u8 sPocketButtonSpritesPositions_1Pocket[2];

extern const TouchScreenRect sPocketButtonTouchRectangles_1Pocket[2];

extern const u8 sPocketButtonSpritesPositions_7Pockets[14];

extern const TouchScreenRect sPocketButtonTouchRectangles_7Pockets[8];
// clang-format on


extern const PocketButtonCoordinateLists sPocketButtonCoordLists[POCKET_MAX + 1];

extern const u8 sPocketSizes[POCKET_MAX];

extern const u32 sItemActionFuncs[];

// clang-format off
extern const u16 sItemSpriteBoxTiles[25];

extern const u16 sHiddenItemSpriteBoxTiles[25];
// clang-format on

extern const TouchScreenRect sDialBtnTouchRect[2];

// Used to detect when the player starts touching the pokeball dial on the bottom screen.
// The first, smaller circle is used to exclude the button, which mimics the A button instead.
extern const TouchScreenHitTable sDialTouchedTouchBox[3];

// Used to detect when the player stops touching the pokeball dial or moves outside of the dial area.
// The valid touch zone is larger than the one above to be more lenient when moving the stylus around to scroll.
extern const TouchScreenHitTable sDialHeldTouchBox[3];

int BagApplication_Init(ApplicationManager *appMan, int *state);

int BagApplication_Main(ApplicationManager *appMan, int *state);

int BagApplication_Exit(ApplicationManager *appMan, int *state);

void RetrieveSaveData(BagController *controller);

SpecialEncounter *GetSpecialEncounter(BagController *controller);

void SetRepelSteps(BagController *controller, u8 stepCount);

void SetFluteActive(BagController *controller, u8 flute);

void BagUIVBlankCB(void *data);

void SetVRAMBanks(void);

void SetupBGLayers(BgConfig *bgConfig);

void FreeBGLayers(BgConfig *bgConfig);

void LoadGraphics(BagController *controller);

void SetupTextLoaders(BagController *controller);

void CountAccessiblePockets(BagController *controller)
{
    controller->numPockets = 0;

    for (u8 i = 0; i < POCKET_MAX; i++) {
        if (controller->bagCtx->accessiblePockets[i].items != NULL) {
            controller->numPockets++;
        }
    }
}

u16 BagInterface_GetItemSlotParam(BagController *controller, u16 slotIndex, u16 itemParam)
{
    BagApplicationPocket *pocket = &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx];

    if (itemParam == BAG_APP_ITEM_SLOT_PARAM_ITEM) {
        return pocket->items[slotIndex].item;
    }

    return pocket->items[slotIndex].quantity;
}

void LoadItemName(MessageLoader *loader, String *dest, u16 item, u32 unused)
{
    MessageLoader_GetString(loader, item, dest);
}

void LoadTMHMMoveName(MessageLoader *loader, String *dest, u16 item, u32 unused)
{
    MessageLoader_GetString(loader, Item_MoveForTMHM(item), dest);
}

void RestoreCursorPosition(BagController *controller)
{
    u16 i; // forward declaration required to match

    controller->bagCtx->currPocketIdx = 0;
    BagApplicationPocket *pockets = controller->bagCtx->accessiblePockets;

    if (controller->bagCtx->bagCursor == NULL) {
        for (i = 0; i < POCKET_MAX; i++) {
            if (pockets[i].items == NULL) {
                break;
            }

            pockets[i].cursorPos = 1; // Prevent accessing the first entry
            pockets[i].cursorScroll = 0;
        }

        return;
    }

    for (i = 0; i < POCKET_MAX; i++) {
        if (pockets[i].items == NULL) {
            break;
        }

        u8 savedPos, savedScroll;
        BagCursor_GetFieldPocketPosition(controller->bagCtx->bagCursor, pockets[i].pocketType, &savedPos, &savedScroll);

        if (savedPos == 0) {
            savedPos = 1; // Prevent accessing the first entry
        }

        pockets[i].cursorPos = savedPos;
        pockets[i].cursorScroll = savedScroll;
    }

    u16 savedPocket = BagCursor_GetFieldPocket(controller->bagCtx->bagCursor);

    for (i = 0; i < POCKET_MAX; i++) {
        if (pockets[i].items == NULL) {
            break;
        }

        if (pockets[i].pocketType == savedPocket) {
            controller->bagCtx->currPocketIdx = i;
        }
    }
}

void SaveCursorPosition(BagController *controller)
{
    if (controller->bagCtx->bagCursor == NULL) {
        return;
    }

    BagApplicationPocket *pocket = controller->bagCtx->accessiblePockets;

    for (u32 i = 0; i < POCKET_MAX; i++) {
        if (pocket[i].items == NULL) {
            break;
        }

        BagCursor_SetFieldPocketPosition(controller->bagCtx->bagCursor, pocket[i].pocketType, pocket[i].cursorPos, pocket[i].cursorScroll);
    }

    BagCursor_SetFieldPocket(controller->bagCtx->bagCursor, pocket[controller->bagCtx->currPocketIdx].pocketType);
}

void LoadCurrentPocketItemNames(BagController *controller)
{
    BagApplicationPocket *pocket = &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx];
    controller->itemListEntries = StringList_New(sPocketSizes[pocket->pocketType] + 3, HEAP_ID_BAG); // + 3 to account for some non-item entries

    // The first line of the items list is partially hidden behind the UI, so we begin with an empty entry.
    // Similarly, the last line is partially hidden so a second empty entry gets added to the end later on.
    StringList_AddFromMessageBank(controller->itemListEntries, controller->bagStringsLoader, Bag_Text_Empty, ITEM_LIST_EMPTY_ENTRY);

    if (pocket->pocketType == POCKET_TMHMS) {
        u32 i;
        for (i = 0; i < sPocketSizes[pocket->pocketType]; i++) {
            if (pocket->items[i].item == ITEM_NONE || pocket->items[i].quantity == 0) {
                break;
            }

            LoadTMHMMoveName(controller->moveNamesLoader, controller->itemNames[i], pocket->items[i].item, HEAP_ID_BAG);
            StringList_AddFromString(controller->itemListEntries, controller->itemNames[i], i);
        }

        StringList_AddFromMessageBank(controller->itemListEntries, controller->bagStringsLoader, Bag_Text_Empty, MENU_CANCEL);
        StringList_AddFromMessageBank(controller->itemListEntries, controller->bagStringsLoader, Bag_Text_Empty, ITEM_LIST_EMPTY_ENTRY);

        pocket->listEntryCount = i + 3;
    } else {
        u32 i;
        for (i = 0; i < sPocketSizes[pocket->pocketType]; i++) {
            if (pocket->items[i].item == ITEM_NONE || pocket->items[i].quantity == 0) {
                break;
            }

            LoadItemName(controller->itemNamesLoader, controller->itemNames[i], pocket->items[i].item, HEAP_ID_BAG);
            StringList_AddFromString(controller->itemListEntries, controller->itemNames[i], i);
        }

        if (controller->bagCtx->mode != BAG_MODE_POFFIN_MULTIPLAYER) {
            if (pocket->pocketType == POCKET_BERRIES) {
                StringList_AddFromMessageBank(controller->itemListEntries, controller->bagStringsLoader, Bag_Text_Empty, MENU_CANCEL); // The game has some logic to print the close bag message instead of the empty string in this case
            } else {
                StringList_AddFromMessageBank(controller->itemListEntries, controller->bagStringsLoader, Bag_Text_CloseBag, MENU_CANCEL);
            }

            StringList_AddFromMessageBank(controller->itemListEntries, controller->bagStringsLoader, Bag_Text_Empty, ITEM_LIST_EMPTY_ENTRY);
            pocket->listEntryCount = i + 3;
        } else { // Can't close the bag when choosing a berry for multiplayer poffin making
            StringList_AddFromMessageBank(controller->itemListEntries, controller->bagStringsLoader, Bag_Text_Empty, ITEM_LIST_EMPTY_ENTRY);
            pocket->listEntryCount = i + 2;
        }
    }
}

void InitItemNameBuffers(BagController *controller)
{
    for (u32 i = 0; i < LARGEST_POCKET_SIZE; i++) {
        controller->itemNames[i] = String_Init(18, HEAP_ID_BAG);
    }
}

void FreeItemNameBuffers(BagController *controller)
{
    for (u32 i = 0; i < LARGEST_POCKET_SIZE; i++) {
        String_Free(controller->itemNames[i]);
    }
}

void LimitItemListScroll(u16 *cursorScroll, u16 *cursorPos, u8 numEntries)
{
    numEntries -= 1;

    u8 numShownEntries;
    if (numEntries > BAG_UI_NUM_VISIBLE_ITEMS - 1) {
        numShownEntries = BAG_UI_NUM_VISIBLE_ITEMS - 2;
    } else {
        numShownEntries = numEntries - 1;
    }

    if (*cursorScroll != 0) {
        if (*cursorScroll + numShownEntries > numEntries - 1) {
            *cursorScroll = numEntries - 1 - numShownEntries;
        }
    }

    if (*cursorScroll + *cursorPos >= numEntries - 1) {
        *cursorPos = numEntries - 1 - *cursorScroll;
    }
}

void RestrictItemListCursor(u16 *cursorScroll, u16 *cursorPos, u8 numEntries, u8 numVisibleSlots)
{
    numEntries -= 1;

    u8 numShownEntries;
    if (numEntries > BAG_UI_NUM_VISIBLE_ITEMS - 1) {
        numShownEntries = BAG_UI_NUM_VISIBLE_ITEMS - 2;
    } else {
        numShownEntries = numEntries - 1;
    }

    if (!(*cursorPos >= (numVisibleSlots >> 1) + 2)) {
        return;
    }

    for (u8 i = 0; i <= *cursorPos - (numVisibleSlots >> 1) - 2; i++) {
        if (*cursorScroll + numShownEntries == numEntries - 1) {
            break;
        }
        *cursorPos -= 1;
        *cursorScroll += 1;
    }
}

void CreateItemListMenu(BagController *controller, u16 initialScroll, u16 initialPos)
{
    ListMenuTemplate template = sItemListMenuTemplate;
    template.choices = controller->itemListEntries;
    template.window = &controller->windows[BAG_UI_WINDOW_ITEM_LIST];
    template.count = controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].listEntryCount;
    template.parent = (void *)controller;

    if (controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType == POCKET_TMHMS
        || controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType == POCKET_BERRIES) {
        template.textXOffset = 35; // Space to print the berry/HM/TM number
    } else {
        template.textXOffset = 0;
    }

    controller->itemList = ListMenu_New(&template, initialScroll, initialPos, HEAP_ID_BAG);
    Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_LIST]);
}

void ItemListMenuCursorCB(ListMenu *menu, u32 index, u8 onInit)
{
    BagController *controller = (BagController *)ListMenu_GetAttribute(menu, LIST_MENU_PARENT);

    if (onInit != TRUE) {
        switch (controller->cursorSoundIdx) {
        case 0:
            Sound_PlayEffect(SEQ_SE_DP_GASA01_sseq);
            break;
        case 1:
            Sound_PlayEffect(SEQ_SE_DP_GASA02_sseq);
            break;
        default:
            Sound_PlayEffect(SEQ_SE_DP_GASA03_sseq);
        }

        controller->cursorSoundIdx = (controller->cursorSoundIdx + 1) % 3;

        if (controller->isTouchingDial == FALSE || ManagedSprite_IsAnimated(controller->sprites[BAG_SPRITE_BAG]) == FALSE) {
            ManagedSprite_SetAnimationFrame(controller->sprites[BAG_SPRITE_BAG], 0);
            ManagedSprite_SetAnim(
                controller->sprites[BAG_SPRITE_BAG], 8 + controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType);
        }
    }

    if (controller->isMovingItem == TRUE) {
        return;
    }

    Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION], 0);

    if (index != MENU_CANCEL) {
        BagApplicationPocket *pocket;

        pocket = &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx];
        BagUI_PrintItemDescription(controller, pocket->items[index].item);
        BagUI_UpdateItemSprite(controller, pocket->items[index].item);
    } else {
        BagUI_PrintItemDescription(controller, -1);
        BagUI_UpdateItemSprite(controller, -1);
    }

    if (controller->hideDescription == FALSE) {
        Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
    }
}

void ItemListMenuPrintCB(ListMenu *menu, u32 index, u8 yOffset)
{
    BagController *controller = (BagController *)ListMenu_GetAttribute(menu, LIST_MENU_PARENT);
    BagApplicationPocket *pocket = &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx];

    if (controller->isMovingItem == TRUE && controller->movedItemID == index) {
        ListMenu_SetAltTextColors(menu, 8, 0, 9);
    } else {
        ListMenu_SetAltTextColors(menu, 1, 0, 2);
    }

    if (pocket->pocketType == POCKET_KEY_ITEMS) {
        if (index != ITEM_LIST_EMPTY_ENTRY && index != MENU_CANCEL) {
            if (Bag_GetRegisteredItem(controller->bag) == pocket->items[index].item) {
                BagUI_DrawRegisteredIcon(controller, yOffset);
            }
        }
    } else if (pocket->pocketType == POCKET_TMHMS) {
        if (index == MENU_CANCEL) {
            BagUI_PrintCloseBagEntry(controller, yOffset);
        } else if (index != ITEM_LIST_EMPTY_ENTRY) {
            BagUI_PrintTMHMNumber(controller, &pocket->items[index], yOffset);
        }
    } else if (pocket->pocketType == POCKET_BERRIES) {
        if (index == MENU_CANCEL) {
            BagUI_PrintCloseBagEntry(controller, yOffset);
        } else if (index != ITEM_LIST_EMPTY_ENTRY) {
            BagUI_PrintBerryNumber(controller, &pocket->items[index], yOffset);
        }
    } else {
        if (index != ITEM_LIST_EMPTY_ENTRY && index != MENU_CANCEL) {
            if (controller->isMovingItem == 1 && controller->movedItemID == index) {
                BagUI_PrintItemCount(controller, pocket->items[index].quantity, yOffset, TEXT_COLOR(8, 9, 0));
            } else {
                BagUI_PrintItemCount(controller, pocket->items[index].quantity, yOffset, TEXT_COLOR(1, 2, 0));
            }
        }
    }
}

void FreeItemListMenu(BagController *controller)
{
    ListMenu_Free(controller->itemList, &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorScroll, &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorPos);
    StringList_Free(controller->itemListEntries);
    controller->itemList = NULL;
}

int ProcessItemListInput_Normal(BagController *controller)
{
    StepPocketSelectorArrowsAnim(controller);

    if (CheckItemListDialScroll_Normal(controller) == TRUE) {
        return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
    }

    if (CheckPocketChange_DPad(controller) == TRUE) {
        return BAG_APP_STATE_SWITCH_POCKET;
    }

    if (CheckPocketChange_Touch(controller) == TRUE) {
        return BAG_APP_STATE_SWITCH_POCKET;
    }

    u8 input = ProcessItemListMenuInput(controller);

    if (input == ITEM_LIST_INPUT_SELECT_ITEM) {
        BagUI_SetHighlightSpritesPalette(controller, 2);
        Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION], 0);
        Window_ClearAndCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
        MakeItemActionsMenu(controller);

        if (controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType == POCKET_TMHMS) {
            ToggleHideItemSprite(controller, TRUE);
        }

        return BAG_APP_STATE_WAIT_SELECT_ITEM_ACTION;
    } else if (input == ITEM_LIST_INPUT_MOVE_ITEM) {
        StartMovingItem(controller);
        return BAG_APP_STATE_MOVING_ITEM;
    } else if (input == ITEM_LIST_INPUT_EXIT_BAG) {
        return BAG_APP_STATE_EXIT;
    }

    return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
}

u8 ProcessItemListMenuInput(BagController *interface)
{
    BagApplicationPocket *pocket = &interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx];

    ListMenu_GetListAndCursorPos(interface->itemList, &pocket->cursorScroll, &pocket->cursorPos);

    if (JOY_NEW(PAD_BUTTON_SELECT)) {
        if (CanMoveSelectedEntry(interface) == TRUE) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            return ITEM_LIST_INPUT_MOVE_ITEM;
        }
    }

    u32 selectedItem = ListMenu_ProcessInput(interface->itemList);
    u16 newCursorScroll, newCursorPos;
    ListMenu_GetListAndCursorPos(interface->itemList, &newCursorScroll, &newCursorPos);

    if (pocket->cursorPos != newCursorPos) {
        ManagedSprite_SetPositionXY(
            interface->sprites[BAG_SPRITE_ITEM_HIGHLIGHT], 177, 24 + TEXT_LINES(newCursorPos - 1));
    }

    pocket->cursorScroll = newCursorScroll;
    pocket->cursorPos = newCursorPos;

    if (selectedItem == MENU_NOTHING_CHOSEN) {
        if (CheckDialButtonPressed(interface) == TRUE) {
            selectedItem = ListMenu_GetIndexOfChoice(interface->itemList, newCursorScroll + newCursorPos);
            interface->dialButtonAnimStep = 1;
        }
    }

    switch (selectedItem) {
    case MENU_NOTHING_CHOSEN: {
        u8 lastAction = ListMenu_GetLastAction(interface->itemList);

        if (lastAction == LIST_MENU_ACTION_MOVE_UP) {
            RotateDial(interface, 36);
        } else if (lastAction == LIST_MENU_ACTION_MOVE_DOWN) {
            RotateDial(interface, -36);
        }
    } break;
    case MENU_CANCEL:
        if (interface->bagCtx->mode == BAG_MODE_POFFIN_MULTIPLAYER) {
            return ITEM_LIST_INPUT_NONE;
        }

        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        interface->bagCtx->selectedItem = ITEM_NONE;
        interface->bagCtx->exitCode = BAG_EXIT_CODE_DONE;
        App_StartScreenFade(TRUE, HEAP_ID_BAG);
        return ITEM_LIST_INPUT_EXIT_BAG;
    default:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        interface->bagCtx->selectedItem = (u16)pocket->items[selectedItem].item;
        interface->selectedItemCountLimit = (u16)pocket->items[selectedItem].quantity;
        return ITEM_LIST_INPUT_SELECT_ITEM;
    }

    return ITEM_LIST_INPUT_NONE;
}

void CalcPocketSelectorIconsPos(BagController *controller)
{
    controller->pocketSelectorIconsX = 6 + (90 - (10 * controller->numPockets)) / (controller->numPockets + 1);
    controller->pocketSelectorIconsSpacing = 10 + controller->pocketSelectorIconsX - 6;
}

u8 CheckPocketChange_DPad(BagController *controller)
{
    if (JOY_REPEAT(PAD_KEY_LEFT)) {
        if (controller->numPockets == 1) {
            return FALSE;
        }

        Sound_PlayEffect(SEQ_SE_DP_BAG_030_sseq);

        if (controller->bagCtx->currPocketIdx != 0) {
            controller->pocketSelector.nextPocket = controller->bagCtx->currPocketIdx - 1;
            controller->nextPocket = controller->bagCtx->currPocketIdx - 1;
        } else {
            controller->pocketSelector.nextPocket = controller->numPockets - 1;
            controller->nextPocket = controller->numPockets - 1;
        }

        BagUI_StartMovingPocketHighlight(controller);
        controller->pocketSelector.nextPocketDirection = 0;
        SetupPocketChangeFromDPad(controller);
        Bg_ScheduleTilemapTransfer(controller->bgConfig, BG_LAYER_SUB_0);

        return TRUE;
    }
    if (JOY_REPEAT(PAD_KEY_RIGHT)) {
        if (controller->numPockets == 1) {
            return FALSE;
        }

        Sound_PlayEffect(SEQ_SE_DP_BAG_030_sseq);

        if (controller->bagCtx->currPocketIdx + 1 < controller->numPockets) {
            controller->pocketSelector.nextPocket = controller->bagCtx->currPocketIdx + 1;
            controller->nextPocket = controller->bagCtx->currPocketIdx + 1;
        } else {
            controller->pocketSelector.nextPocket = 0;
            controller->nextPocket = 0;
        }

        BagUI_StartMovingPocketHighlight(controller);
        controller->pocketSelector.nextPocketDirection = 1;
        SetupPocketChangeFromDPad(controller);
        Bg_ScheduleTilemapTransfer(controller->bgConfig, BG_LAYER_SUB_0);

        return TRUE;
    }

    return FALSE;
}

void SetupPocketChangeFromDPad(BagController *controller)
{
    SetupPocketSwitch(controller);
    controller->pocketSelector.pocketChangeState = 3;
    controller->pocketSelector.unk_07_7 = 0;
}

void SetupPocketChangeFromTouch(BagController *controller)
{
    if (controller->pocketSelector.nextPocketDirection != 2) {
        SetupPocketSwitch(controller);
    } else {
        controller->pocketSelector.animStage = 2;
    }

    controller->pocketSelector.pocketChangeState = 0;
    controller->pocketSelector.unk_07_7 = 1;
}

void SetupPocketSwitch(BagController *controller)
{
    BagPocketSelector *animMan = &controller->pocketSelector;

    animMan->animStage = 0;
    animMan->animFrame = 0;
    animMan->pocketChangeFrame = 0;
    animMan->unk_07_0 = 0;
    animMan->unk_07_4 = 0;

    FreeItemListMenu(controller);
    Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_ITEM_LIST], 0);
    Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION], 0);
    Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_LIST]);
    Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
    ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_ITEM_HIGHLIGHT], FALSE);
    ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_ITEM], FALSE);
    BagUI_DrawPocketSelectorIcon(controller, controller->bagCtx->currPocketIdx, FALSE);
    DrawPocketButton(controller, controller->bagCtx->currPocketIdx, 0);
}

u8 DoPocketSwitch(BagController *controller)
{

    BagPocketSelector *pocketSelector = &controller->pocketSelector;

    if (TouchScreen_Touched() == 0) {
        pocketSelector->unk_07_4 = 1;
    }

    int pocketIdx = CheckPlayerHeldPocketButton(controller);

    if (pocketIdx == TOUCHSCREEN_INPUT_NONE || pocketIdx != pocketSelector->nextPocket) {
        pocketSelector->unk_07_0 = 1;
    }

    if (DoDPadPocketSwitch(controller) == FALSE) {
        if (pocketSelector->unk_07_4 == 1 && pocketIdx != TOUCHSCREEN_INPUT_NONE) {
            controller->bagCtx->currPocketIdx = pocketSelector->nextPocket;

            if (pocketSelector->nextPocket > (u8)pocketIdx) {
                pocketSelector->nextPocketDirection = 0;
                pocketSelector->animStage = 0;
                DrawPocketButton(controller, pocketSelector->nextPocket, 0);
                BagUI_DrawPocketSelectorIcon(controller, pocketSelector->nextPocket, FALSE);
            } else if (pocketSelector->nextPocket < (u8)pocketIdx) {
                pocketSelector->nextPocketDirection = 1;
                pocketSelector->animStage = 0;
                DrawPocketButton(controller, pocketSelector->nextPocket, 0);
                BagUI_DrawPocketSelectorIcon(controller, pocketSelector->nextPocket, FALSE);
            } else {
                pocketSelector->nextPocketDirection = 2;
            }

            pocketSelector->nextPocket = (u8)pocketIdx;
            pocketSelector->unk_07_0 = 0;
            pocketSelector->unk_07_4 = 0;
            pocketSelector->pocketChangeState = 0;
            controller->nextPocket = (u8)pocketIdx;

            BagUI_StartMovingPocketHighlight(controller);
        }
    }

    u8 pocketSelectorAnimDone = StepPocketSelectorAnim(controller);
    u8 pocketButtonAnimDone = StepPocketSwitchPressedButtonAnim(controller);

    BagUI_StepPocketHighlightMovement(controller);

    if (pocketSelectorAnimDone == TRUE && pocketButtonAnimDone == TRUE && pocketSelector->unk_07_0 == TRUE && BagUI_IsPocketHighlightDoneMoving(controller) == TRUE) {
        if (pocketSelector->unk_07_7 == TRUE) {
            DrawPocketButton(controller, pocketSelector->nextPocket, 1);
            Bg_ScheduleTilemapTransfer(controller->bgConfig, BG_LAYER_SUB_0);
        }

        ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_ITEM], TRUE);
        return TRUE;
    }

    return FALSE;
}

u8 DoDPadPocketSwitch(BagController *controller)
{
    BagPocketSelector *pocketSelector = &controller->pocketSelector;

    if (gSystem.pressedKeys & PAD_KEY_LEFT) {
        if (controller->numPockets == 1) {
            return TRUE;
        }

        Sound_PlayEffect(SEQ_SE_DP_BAG_030_sseq);
        ManagedSprite_SetAnim(controller->sprites[BAG_SPRITE_BAG], controller->bagCtx->accessiblePockets[pocketSelector->nextPocket].pocketType);
        DrawPocketButton(controller, pocketSelector->nextPocket, 0);
        Bg_ScheduleTilemapTransfer(controller->bgConfig, BG_LAYER_SUB_0);

        controller->bagCtx->currPocketIdx = pocketSelector->nextPocket;

        if (pocketSelector->nextPocket != 0) {
            pocketSelector->nextPocket = pocketSelector->nextPocket - 1;
            controller->nextPocket = controller->nextPocket - 1;
        } else {
            pocketSelector->nextPocket = controller->numPockets - 1;
            controller->nextPocket = controller->numPockets - 1;
        }

        pocketSelector->animStage = 0;
        pocketSelector->nextPocketDirection = 0;
        pocketSelector->unk_07_4 = 1;
        pocketSelector->unk_07_0 = 1;
        pocketSelector->unk_07_7 = 0;

        if (pocketSelector->pocketChangeState != 3) {
            pocketSelector->pocketChangeState = 4;
        }

        BagUI_StartMovingPocketHighlight(controller);
        return TRUE;
    }
    if (gSystem.pressedKeys & PAD_KEY_RIGHT) {
        if (controller->numPockets == 1) {
            return TRUE;
        }

        Sound_PlayEffect(SEQ_SE_DP_BAG_030_sseq);
        ManagedSprite_SetAnim(controller->sprites[BAG_SPRITE_BAG], controller->bagCtx->accessiblePockets[pocketSelector->nextPocket].pocketType);
        DrawPocketButton(controller, pocketSelector->nextPocket, 0);
        Bg_ScheduleTilemapTransfer(controller->bgConfig, BG_LAYER_SUB_0);

        controller->bagCtx->currPocketIdx = pocketSelector->nextPocket;

        if (pocketSelector->nextPocket + 1 < controller->numPockets) {
            pocketSelector->nextPocket = pocketSelector->nextPocket + 1;
            controller->nextPocket = controller->nextPocket + 1;
        } else {
            pocketSelector->nextPocket = 0;
            controller->nextPocket = 0;
        }

        pocketSelector->animStage = 0;
        pocketSelector->nextPocketDirection = 1;
        pocketSelector->unk_07_4 = 1;
        pocketSelector->unk_07_0 = 1;
        pocketSelector->unk_07_7 = 0;

        if (pocketSelector->pocketChangeState != 3) {
            pocketSelector->pocketChangeState = 4;
        }

        BagUI_StartMovingPocketHighlight(controller);
        return TRUE;
    }

    return FALSE;
}

u8 StepPocketSelectorAnim(BagController *controller)
{
    BagPocketSelector *pocketSelector = &controller->pocketSelector;

    switch (pocketSelector->animStage) {
    case 0:
        pocketSelector->animFrame = 0;
        pocketSelector->animStage++;
        break;
    case 1:
        if (pocketSelector->animFrame < 8) {
            pocketSelector->animFrame++;
            BagUI_PrintPocketNames(controller);
        } else {
            if (controller->itemList != NULL) {
                ListMenu_Free(controller->itemList, &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorScroll, &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorPos);
                StringList_Free(controller->itemListEntries);
            }

            controller->bagCtx->currPocketIdx = pocketSelector->nextPocket;

            ManagedSprite_SetAnim(controller->sprites[BAG_SPRITE_BAG], controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType);
            BagUI_DrawPocketSelectorIcons(controller);
            BagUI_DrawPocketSelectorIcon(controller, controller->bagCtx->currPocketIdx, TRUE);
            LoadCurrentPocketItemNames(controller);
            LimitItemListScroll(&controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorScroll, &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorPos, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].listEntryCount);
            RestrictItemListCursor(&controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorScroll, &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorPos, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].listEntryCount, BAG_UI_NUM_VISIBLE_ITEMS);
            CreateItemListMenu(controller, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorScroll, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorPos);
            ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_ITEM_HIGHLIGHT], 177, 24 + TEXT_LINES(controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorPos - 1));
            ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_ITEM_HIGHLIGHT], TRUE);

            pocketSelector->animStage++;
            return TRUE;
        }

        break;
    case 2:
        return TRUE;
    }

    return FALSE;
}

u8 CheckPocketChange_Touch(BagController *controller)
{
    int pocketIndex = CheckPlayerPressedPocketButton(controller);

    if (pocketIndex == TOUCHSCREEN_INPUT_NONE) {
        return FALSE;
    }

    if (controller->numPockets == 1) {
        return FALSE;
    }

    if (controller->bagCtx->currPocketIdx == (u8)pocketIndex) {
        controller->pocketSelector.nextPocketDirection = 2;
    } else if (controller->bagCtx->currPocketIdx > (u8)pocketIndex) {
        controller->pocketSelector.nextPocketDirection = 0;
    } else {
        controller->pocketSelector.nextPocketDirection = 1;
    }

    controller->pocketSelector.nextPocket = (u8)pocketIndex;
    controller->nextPocket = (u8)pocketIndex;

    BagUI_StartMovingPocketHighlight(controller);
    SetupPocketChangeFromTouch(controller);

    return TRUE;
}

int CheckPlayerPressedPocketButton(BagController *controller);

int CheckPlayerHeldPocketButton(BagController *controller);

u8 StepPocketSwitchPressedButtonAnim(BagController *controller);

void DrawPocketButton(BagController *interface, u8 pocketIdx, u8 buttonState);

void DrawDialButton(BagController *controller, u8 buttonState);

void StepDialButtonPressedAnim(BagController *controller);

void DrawTouchScreenButtons(BagController *controller);

void StepPocketSelectorArrowsAnim(BagController *controller);

BOOL CheckDialButtonPressed(BagController *controller);

u8 CanMoveSelectedEntry(BagController *controller);

void StartMovingItem(BagController *controller);

u8 ProcessItemListInput_MovingItem(BagController *controller);

void MoveItemToCurrentPosition(BagController *controller);

void StopMovingItem(BagController *controller);

void SwitchSpritesForSorting(BagController *interface);

void MakeItemActionsMenu(BagController *controller);

int ProcessMenuInput_SelectAction(BagController *controller);

void ToggleHideItemSprite(BagController *controller, u8 hide);

const u32 BagApplication_GetItemActionFunc(enum ItemAction action);

int ItemActionFunc_Use(BagController *controller);

int CheckPlayerDismissedItemUseMsg(BagController *interface);

int HandleItemUsed(BagController *interface);

int RunItemUseCallback(BagController *controller);

int TMHMUseTask(BagController *controller);

BOOL UseItemInBag(BagController *controller, u16 item);

String *TryUseRepel(BagController *controller, u16 item);

void TrashSelectedItem(BagController *controller);

int InBagItemUseTask(BagController *controller);

int ItemActionFunc_CheckTag(BagController *controller);

int ItemActionFunc_Confirm(BagController *controller);

int ItemActionFunc_Trash(BagController *controller);

int ProcessItemCountInput_TrashCount(BagController *controller);

int ShowConfirmTrashMenu(BagController *controller);

int ProcessMenuInput_ConfirmTrash(BagController *controller);

int ResolveTrash(BagController *controller);

int CheckPlayerDismissedTrashedMsg(BagController *controller);

int ItemActionFunc_Register(BagController *controller);

int ItemActionFunc_Deselect(BagController *controller);

int ItemActionFunc_Give(BagController *controller);

int ProcessItemListInput_GiveToMon(BagController *controller);

int CheckPlayerDismissedItemCantBeHeldMsg(BagController *controller);

int ProcessItemListInput_SellItems(BagController *controller);

int ShowSaleCountValueWindow(BagController *controller);

int ProcessItemCountInput_SellCount(BagController *interface);

int WaitConfirmSaleMsgPrinted(BagController *controller);

int ProcessMenuInput_ConfirmSale(BagController *interface);

int ResolveSale(BagController *interface);

int CheckPlayerDismissedItemsSoldMsg(BagController *interface);

int ProcessItemListInput_Gardening(BagController *controller);

void RotateDial(BagController *controller, s8 angle);

BOOL DetectPlayerTouchedDial(void);

BOOL DetectPlayerHeldDial(void);

BOOL CalcDialScroll(BagController *controller, u16 stepAngle);

BOOL CheckItemListDialScroll_Normal(BagController *controller);

BOOL DoItemListInput_Normal(BagController *interface, u16 input);

BOOL CheckItemListDialScroll_Sorting(BagController *interface);

BOOL DoItemListInput_Sorting(BagController *interface, u16 input);

BOOL CheckDialScroll_Menu(BagController *controller);

BOOL DoMenuInput(BagController *controller, u8 input);

BOOL CheckDialItemAmountChange(BagController *controller, s16 *amount, u16 maxValue);
