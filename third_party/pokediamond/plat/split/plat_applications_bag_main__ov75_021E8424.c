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

void CountAccessiblePockets(BagController *controller);

u16 BagInterface_GetItemSlotParam(BagController *controller, u16 slotIndex, u16 itemParam);

void LoadItemName(MessageLoader *loader, String *dest, u16 item, u32 unused);

void LoadTMHMMoveName(MessageLoader *loader, String *dest, u16 item, u32 unused);

void RestoreCursorPosition(BagController *controller);

void SaveCursorPosition(BagController *controller);

void LoadCurrentPocketItemNames(BagController *controller);

void InitItemNameBuffers(BagController *controller);

void FreeItemNameBuffers(BagController *controller);

void LimitItemListScroll(u16 *cursorScroll, u16 *cursorPos, u8 numEntries);

void RestrictItemListCursor(u16 *cursorScroll, u16 *cursorPos, u8 numEntries, u8 numVisibleSlots);

void CreateItemListMenu(BagController *controller, u16 initialScroll, u16 initialPos);

void ItemListMenuCursorCB(ListMenu *menu, u32 index, u8 onInit);

void ItemListMenuPrintCB(ListMenu *menu, u32 index, u8 yOffset);

void FreeItemListMenu(BagController *controller);

int ProcessItemListInput_Normal(BagController *controller);

u8 ProcessItemListMenuInput(BagController *interface);

void CalcPocketSelectorIconsPos(BagController *controller);

u8 CheckPocketChange_DPad(BagController *controller);

void SetupPocketChangeFromDPad(BagController *controller);

void SetupPocketChangeFromTouch(BagController *controller);

void SetupPocketSwitch(BagController *controller);

u8 DoPocketSwitch(BagController *controller);

u8 DoDPadPocketSwitch(BagController *controller);

u8 StepPocketSelectorAnim(BagController *controller);

u8 CheckPocketChange_Touch(BagController *controller);

int CheckPlayerPressedPocketButton(BagController *controller);

int CheckPlayerHeldPocketButton(BagController *controller);

u8 StepPocketSwitchPressedButtonAnim(BagController *controller)
{
    BagPocketSelector *pocketSelector = &controller->pocketSelector;

    switch (pocketSelector->pocketChangeState) {
    case 0:
        pocketSelector->pocketChangeFrame = 0;
        pocketSelector->unk_07_7 = 1;
        pocketSelector->pressedPocketBtnIdx = pocketSelector->nextPocket;
        pocketSelector->pocketChangeState++;
        break;
    case 1:
        if (pocketSelector->pocketChangeFrame != 3) {
            break;
        }

        Sound_PlayEffect(SEQ_SE_DP_BUTTON9_sseq);
        DrawPocketButton(controller, pocketSelector->pressedPocketBtnIdx, 2);
        Bg_ScheduleTilemapTransfer(controller->bgConfig, BG_LAYER_SUB_0);
        BagUI_DrawBtnShockwave(controller, sPocketButtonCoordLists[controller->numPockets].buttonSprite[pocketSelector->pressedPocketBtnIdx * 2] * TILE_WIDTH_PIXELS + (5 * TILE_WIDTH_PIXELS) / 2, sPocketButtonCoordLists[controller->numPockets].buttonSprite[pocketSelector->pressedPocketBtnIdx * 2 + 1] * TILE_HEIGHT_PIXELS + (5 * TILE_HEIGHT_PIXELS) / 2);

        pocketSelector->pocketChangeState++;
        break;
    case 2:
        if (pocketSelector->pocketChangeFrame != 7) {
            break;
        }

        pocketSelector->pocketChangeState++;
        return TRUE;
    case 3:
        return TRUE;
    case 4:
        pocketSelector->pocketChangeState = 3;
        return TRUE;
    }

    pocketSelector->pocketChangeFrame++;
    return FALSE;
}

void DrawPocketButton(BagController *interface, u8 pocketIdx, u8 buttonState)
{
    u16 *tilemapBuffer = (u16 *)Bg_GetTilemapBuffer(interface->bgConfig, BG_LAYER_SUB_0);
    const u8 *iconCoordinates = &sPocketButtonCoordLists[interface->numPockets].buttonSprite[pocketIdx * 2];
    u8 pocketType = interface->bagCtx->accessiblePockets[pocketIdx].pocketType;
    u16 pocketButtonTilesStart = (pocketType / 2) * (30 * 5) + (pocketType & 1) * 15 + 30 + buttonState * 5;

    for (u8 y = 0; y < 5; y++) {
        for (u8 x = 0; x < 5; x++) {
            tilemapBuffer[(y + iconCoordinates[1]) * 32 + x + iconCoordinates[0]] = pocketButtonTilesStart + y * 30 + x + (2 << 12);
        }
    }
}

void DrawDialButton(BagController *controller, u8 buttonState)
{
    u16 *tilemapBuffer = (u16 *)Bg_GetTilemapBuffer(controller->bgConfig, BG_LAYER_SUB_0);
    u16 buttonTilesStart = 0x276 + 6 * buttonState;

    for (u8 y = 0; y < 6; y++) {
        for (u8 x = 0; x < 6; x++) {
            tilemapBuffer[(7 + y) * 32 + 13 + x] = buttonTilesStart + y * 30 + x + (3 << 12);
        }
    }

    Bg_ScheduleTilemapTransfer(controller->bgConfig, BG_LAYER_SUB_0);
}

void StepDialButtonPressedAnim(BagController *controller)
{
    switch (controller->dialButtonAnimStep) {
    case 0:
        break;
    case 1:
        BagUI_DrawBtnShockwave(controller, DIAL_CENTER_X, DIAL_CENTER_Y);
        Sound_PlayEffect(SEQ_SE_DP_BUTTON9_sseq);
        DrawDialButton(controller, 2);

        controller->dialButtonAnimFrame = 0;
        controller->dialButtonAnimStep++;
        break;
    case 2:
        if (controller->dialButtonAnimFrame == 3) {
            DrawDialButton(controller, 1);

            controller->dialButtonAnimStep++;
            controller->dialButtonAnimFrame = 0;
        } else {
            controller->dialButtonAnimFrame++;
        }

        break;
    case 3:
        if (controller->dialButtonAnimFrame == 2) {
            DrawDialButton(controller, 0);

            controller->dialButtonAnimStep = 0;
            controller->dialButtonAnimFrame = 0;
        } else {
            controller->dialButtonAnimFrame++;
        }
    }
}

void DrawTouchScreenButtons(BagController *controller)
{
    DrawDialButton(controller, 0);
    if (controller->numPockets != 1) {
        for (u8 i = 0; i < controller->numPockets; i++) {
            DrawPocketButton(controller, i, 0);
        }
    }

    Bg_ScheduleTilemapTransfer(controller->bgConfig, BG_LAYER_SUB_0);
}

void StepPocketSelectorArrowsAnim(BagController *controller)
{
    if (controller->pocketSelectorArrowsAnimTimer == 0) {
        s16 x, y;

        switch (controller->pocketSelectorArrowsAnimStep) {
        case 0:
        case 1:
            ManagedSprite_GetPositionXY(controller->sprites[BAG_SPRITE_POCKET_SELECTOR_LEFT_ARROW], &x, &y);

            x -= 1;
            ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_POCKET_SELECTOR_LEFT_ARROW], x, y);
            ManagedSprite_GetPositionXY(controller->sprites[BAG_SPRITE_POCKET_SELECTOR_RIGHT_ARROW], &x, &y);

            x += 1;
            ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_POCKET_SELECTOR_RIGHT_ARROW], x, y);
            break;
        case 2:
        case 3:
            ManagedSprite_GetPositionXY(controller->sprites[BAG_SPRITE_POCKET_SELECTOR_LEFT_ARROW], &x, &y);

            x += 1;
            ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_POCKET_SELECTOR_LEFT_ARROW], x, y);
            ManagedSprite_GetPositionXY(controller->sprites[BAG_SPRITE_POCKET_SELECTOR_RIGHT_ARROW], &x, &y);

            x -= 1;
            ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_POCKET_SELECTOR_RIGHT_ARROW], x, y);
            break;
        }

        controller->pocketSelectorArrowsAnimStep = (controller->pocketSelectorArrowsAnimStep + 1) & 3;
    }

    controller->pocketSelectorArrowsAnimTimer = (controller->pocketSelectorArrowsAnimTimer + 1) & 3;
}

BOOL CheckDialButtonPressed(BagController *controller)
{
    int touchedZoneIdx = TouchScreen_CheckRectanglePressed(sDialBtnTouchRect);

    if (touchedZoneIdx != TOUCHSCREEN_INPUT_NONE) {
        u16 mask = ~1;

        if (Bg_DoesPixelAtXYMatchVal(controller->bgConfig, BG_LAYER_SUB_0, gSystem.touchX, gSystem.touchY, &mask) == FALSE) {
            return FALSE;
        }

        return TRUE;
    }

    return FALSE;
}

u8 CanMoveSelectedEntry(BagController *controller)
{
    BagApplicationPocket *pocket = &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx];

    if (ListMenu_GetIndexOfChoice(controller->itemList, pocket->cursorScroll + pocket->cursorPos) == MENU_CANCEL) {
        return FALSE;
    }

    if (controller->bagCtx->mode != BAG_MODE_NORMAL) {
        return FALSE;
    }

    if (pocket->pocketType == POCKET_BERRIES || pocket->pocketType == POCKET_TMHMS) {
        return FALSE;
    }

    return TRUE;
}

void StartMovingItem(BagController *controller)
{
    BagApplicationPocket *pocket = &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx];

    controller->isMovingItem = TRUE;
    controller->movedItemPos = pocket->cursorScroll + pocket->cursorPos;
    controller->movedItemID = ListMenu_GetIndexOfChoice(controller->itemList, controller->movedItemPos);

    BagUI_PrintMovingItemMsg(controller);
    ListMenu_Draw(controller->itemList);
    SwitchSpritesForSorting(controller);
}

u8 ProcessItemListInput_MovingItem(BagController *controller)
{

    if (CheckItemListDialScroll_Sorting(controller) == TRUE) {
        return FALSE;
    }

    BagApplicationPocket *pocket = &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx];
    ListMenu_GetListAndCursorPos(controller->itemList, &pocket->cursorScroll, &pocket->cursorPos);

    if (CheckDialButtonPressed(controller) == TRUE) {
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        MoveItemToCurrentPosition(controller);
        controller->dialButtonAnimStep = 1;

        return TRUE;
    }

    if (gSystem.pressedKeys & PAD_BUTTON_SELECT) {
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        MoveItemToCurrentPosition(controller);
        return TRUE;
    }

    u32 selectedItem = ListMenu_ProcessInput(controller->itemList);
    u16 cursorScroll, cursorPos;
    ListMenu_GetListAndCursorPos(controller->itemList, &cursorScroll, &cursorPos);

    if (pocket->cursorPos != cursorPos) {
        ManagedSprite_SetPositionXY(controller->sprites[BAG_SPRITE_MOVING_ITEM_POS_BAR], 177, 16 + TEXT_LINES(cursorPos - 1));
    }

    pocket->cursorScroll = cursorScroll;
    pocket->cursorPos = cursorPos;

    switch (selectedItem) {
    case MENU_NOTHING_CHOSEN: {
        u8 lastAction = ListMenu_GetLastAction(controller->itemList);

        if (lastAction == LIST_MENU_ACTION_MOVE_UP) {
            RotateDial(controller, 36);
        } else if (lastAction == LIST_MENU_ACTION_MOVE_DOWN) {
            RotateDial(controller, -36);
        }
    } break;
    case MENU_CANCEL:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        if (gSystem.pressedKeys & PAD_BUTTON_A) {
            MoveItemToCurrentPosition(controller);
        } else {
            StopMovingItem(controller);
        }

        return TRUE;
    default:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        MoveItemToCurrentPosition(controller);
        return TRUE;
    }

    return FALSE;
}

void MoveItemToCurrentPosition(BagController *controller)
{
    BagApplicationPocket *pocket = &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx];
    u16 currentPos = pocket->cursorScroll + pocket->cursorPos;

    if (!(controller->movedItemPos == currentPos || controller->movedItemPos == (currentPos - 1))) {
        Item_MoveInPocket(pocket->items, controller->movedItemPos - 1, currentPos - 1);
        StringList_Free(controller->itemListEntries);
        LoadCurrentPocketItemNames(controller);
    }

    StopMovingItem(controller);
}

void StopMovingItem(BagController *controller)
{
    BagApplicationPocket *pocket = &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx];

    ListMenu_Free(controller->itemList, &pocket->cursorScroll, &pocket->cursorPos);
    controller->itemList = NULL;

    if (controller->movedItemPos < (pocket->cursorScroll + pocket->cursorPos)) {
        pocket->cursorPos -= 1;
    }

    controller->isMovingItem = FALSE;
    controller->movedItemPos = 0;
    controller->movedItemID = ITEM_NONE;

    CreateItemListMenu(controller, pocket->cursorScroll, pocket->cursorPos);
    SwitchSpritesForSorting(controller);
}

void SwitchSpritesForSorting(BagController *interface)
{
    BagApplicationPocket *pocket = &interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx];

    if (interface->isMovingItem == FALSE) {
        ManagedSprite_SetPositionXY(interface->sprites[BAG_SPRITE_ITEM_HIGHLIGHT], 177, 24 + TEXT_LINES(pocket->cursorPos - 1));
        ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_ITEM_HIGHLIGHT], TRUE);
        ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_MOVING_ITEM_POS_BAR], FALSE);

        if (interface->numPockets != 1) {
            ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_POCKET_SELECTOR_LEFT_ARROW], TRUE);
            ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_POCKET_SELECTOR_RIGHT_ARROW], TRUE);
        }
    } else {
        ManagedSprite_SetPositionXY(interface->sprites[BAG_SPRITE_MOVING_ITEM_POS_BAR], 177, 16 + TEXT_LINES(pocket->cursorPos - 1));
        ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_ITEM_HIGHLIGHT], FALSE);
        ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_MOVING_ITEM_POS_BAR], TRUE);

        if (interface->numPockets != 1) {
            ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_POCKET_SELECTOR_LEFT_ARROW], FALSE);
            ManagedSprite_SetDrawFlag(interface->sprites[BAG_SPRITE_POCKET_SELECTOR_RIGHT_ARROW], FALSE);
        }
    }
}

void MakeItemActionsMenu(BagController *controller)
{
    void *itemData;
    u32 itemActionsIdx;
    u8 currentPocketType;
    u8 itemActions[NUM_ITEM_ACTIONS];

    itemData = Item_Load(controller->bagCtx->selectedItem, ITEM_FILE_TYPE_DATA, HEAP_ID_BAG);
    itemActionsIdx = 0;
    currentPocketType = controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType;

    if (controller->bagCtx->mode == BAG_MODE_NORMAL) {
        if (currentPocketType == POCKET_BERRIES) {
            itemActions[itemActionsIdx] = ITEM_ACTION_CHECK_TAG;
            itemActionsIdx++;
        }

        if (controller->bagCtx->mapLoadType == MAP_LOAD_TYPE_COLOSSEUM
            || controller->bagCtx->mapLoadType == MAP_LOAD_TYPE_UNION) {
            if (controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType == POCKET_MAIL) {
                itemActions[itemActionsIdx] = ITEM_ACTION_CHECK;
                itemActionsIdx++;
            }
        } else {
            if (Item_Get(itemData, ITEM_PARAM_FIELD_USE_FUNC) != ITEM_USE_FUNC_NONE) {
                if (controller->bagCtx->selectedItem == ITEM_BICYCLE && controller->bagCtx->isCycling == TRUE) {
                    itemActions[itemActionsIdx] = ITEM_ACTION_WALK;
                } else if (controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType == POCKET_MAIL) {
                    itemActions[itemActionsIdx] = ITEM_ACTION_CHECK;
                } else if (controller->bagCtx->selectedItem == ITEM_POFFIN_CASE) {
                    itemActions[itemActionsIdx] = ITEM_ACTION_OPEN;
                } else if (controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType == POCKET_BERRIES && BerryPatch_IsEmpty(controller->bagCtx->itemUseCtx) == TRUE) {
                    itemActions[itemActionsIdx] = ITEM_ACTION_PLANT;
                } else {
                    itemActions[itemActionsIdx] = ITEM_ACTION_USE;
                }

                itemActionsIdx++;
            }
        }
        if (Item_Get(itemData, ITEM_PARAM_PREVENT_TOSS) == FALSE) {
            itemActions[itemActionsIdx] = ITEM_ACTION_GIVE;
            itemActionsIdx++;

            if (currentPocketType != POCKET_TMHMS) {
                itemActions[itemActionsIdx] = ITEM_ACTION_TRASH;
                itemActionsIdx++;
            }
        }
        if (Item_Get(itemData, ITEM_PARAM_CAN_REGISTER)) {
            if (Bag_GetRegisteredItem(controller->bag) == controller->bagCtx->selectedItem) {
                itemActions[itemActionsIdx] = ITEM_ACTION_DESELECT;
            } else {
                itemActions[itemActionsIdx] = ITEM_ACTION_REGISTER;
            }

            itemActionsIdx++;
        }
    } else if (controller->bagCtx->mode == BAG_MODE_POFFIN_SINGLEPLAYER
        || controller->bagCtx->mode == BAG_MODE_POFFIN_MULTIPLAYER) {
        itemActions[itemActionsIdx] = ITEM_ACTION_CONFIRM;
        itemActionsIdx++;
        itemActions[itemActionsIdx] = ITEM_ACTION_CHECK_TAG;
        itemActionsIdx++;
    }

    itemActions[itemActionsIdx] = ITEM_ACTION_CANCEL;
    itemActionsIdx++;
    BagUI_ShowItemActionsMenu(controller, itemActions, itemActionsIdx);
    Heap_Free(itemData);
}

int ProcessMenuInput_SelectAction(BagController *controller)
{
    if (CheckDialScroll_Menu(controller) == TRUE) {
        return BAG_APP_STATE_WAIT_SELECT_ITEM_ACTION;
    }

    u32 selectedOption = Menu_ProcessInput(controller->menu);

    if (selectedOption == MENU_NOTHING_CHOSEN) {
        if (CheckDialButtonPressed(controller) == TRUE) {
            selectedOption = Menu_ProcessExternalInput(controller->menu, MENU_INPUT_CONFIRM);
            controller->dialButtonAnimStep = 1;
        }
    }

    switch (selectedOption) {
    case MENU_NOTHING_CHOSEN: {
        u8 lastAction = Menu_GetLastAction(controller->menu);

        if (lastAction == MENU_ACTION_MOVE_UP) {
            RotateDial(controller, 18);
        } else if (lastAction == MENU_ACTION_MOVE_DOWN) {
            RotateDial(controller, -18);
        }
    } break;
    case MENU_CANCEL:
        BagUI_SetHighlightSpritesPalette(controller, 1);
        BagUI_CloseItemActionsMenu(controller);

        if (controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType == POCKET_TMHMS) {
            ToggleHideItemSprite(controller, FALSE);
        }

        return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
    default: {
        ItemActionFuncPtr itemAction = (ItemActionFuncPtr)selectedOption;
        return itemAction(controller);
    }
    }

    return BAG_APP_STATE_WAIT_SELECT_ITEM_ACTION;
}

void ToggleHideItemSprite(BagController *controller, u8 hide)
{
    if (hide == FALSE) {
        Bg_LoadToTilemapRect(controller->bgConfig, BG_LAYER_MAIN_1, sItemSpriteBoxTiles, 0, 18, 5, 5);
        ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_ITEM], TRUE);
    } else {
        Bg_LoadToTilemapRect(controller->bgConfig, BG_LAYER_MAIN_1, sHiddenItemSpriteBoxTiles, 0, 18, 5, 5);
        ManagedSprite_SetDrawFlag(controller->sprites[BAG_SPRITE_ITEM], FALSE);
    }

    Bg_ScheduleTilemapTransfer(controller->bgConfig, BG_LAYER_MAIN_1);
}

const u32 BagApplication_GetItemActionFunc(enum ItemAction action)
{
    return sItemActionFuncs[action];
}

int ItemActionFunc_Use(BagController *controller)
{
    BagUI_CloseItemActionsMenu(controller);

    s32 itemUseFuncIdx = Item_LoadParam(controller->bagCtx->selectedItem, ITEM_PARAM_FIELD_USE_FUNC, HEAP_ID_BAG);
    ItemCheckUseFunc checkFunc = (ItemCheckUseFunc)ItemUseFunction_Get(ITEM_FUNC_CHECK_CAN_USE, itemUseFuncIdx);

    if (checkFunc != NULL) {
        enum ItemUseCheckResult checkResult = checkFunc(controller->bagCtx->itemUseCtx);

        if (checkResult != 0) {
            BagContext_FormatErrorMessage(controller->trainerInfo, controller->stringBuffer, controller->bagCtx->selectedItem, checkResult, HEAP_ID_BAG);
            Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
            Window_DrawMessageBoxWithScrollCursor(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE, BASE_TILE_MSG_BOX_FRAME, 12);
            controller->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(controller);

            return BAG_APP_STATE_SHOWING_ITEM_USE_MSG;
        }
    }

    return HandleItemUsed(controller);
}

int CheckPlayerDismissedItemUseMsg(BagController *interface)
{
    if (Text_IsPrinterActive(interface->msgBoxPrinterID) == FALSE) {
        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B) || gSystem.touchPressed) {
            Window_EraseMessageBox(&interface->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE);
            Window_ScheduleCopyToVRAM(&interface->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
            BagUI_SetHighlightSpritesPalette(interface, 1);

            if (interface->bagCtx->mode == BAG_MODE_GARDENING) {
                return BAG_APP_STATE_SELECT_ITEM_GARDENING;
            } else {
                return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
            }
        }
    }

    return BAG_APP_STATE_SHOWING_ITEM_USE_MSG;
}

int HandleItemUsed(BagController *interface)
{
    BagApplicationPocket *pocket = &interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx];

    interface->itemUseTaskState = 0;

    if (pocket->pocketType == POCKET_TMHMS) {
        interface->itemUseCallback = TMHMUseTask;
        return BAG_APP_STATE_RUN_ITEM_USE_TASK;
    }

    if (BagContext_FormatUsageMessage(interface->bagCtx->saveData, interface->stringBuffer, interface->bagCtx->selectedItem, HEAP_ID_BAG) == TRUE) {
        Window_FillTilemap(&interface->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
        Window_DrawMessageBoxWithScrollCursor(&interface->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE, BASE_TILE_MSG_BOX_FRAME, 12);
        interface->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(interface);
        return BAG_APP_STATE_SHOWING_ITEM_USE_MSG;
    }

    if (UseItemInBag(interface, interface->bagCtx->selectedItem) == TRUE) {
        interface->itemUseCallback = InBagItemUseTask;
        return BAG_APP_STATE_RUN_ITEM_USE_TASK;
    }

    App_StartScreenFade(1, HEAP_ID_BAG);
    interface->bagCtx->exitCode = BAG_EXIT_CODE_USE_ITEM;

    return BAG_APP_STATE_EXIT;
}

int RunItemUseCallback(BagController *controller)
{
    return controller->itemUseCallback(controller);
}

int TMHMUseTask(BagController *controller)
{
    switch (controller->itemUseTaskState) {
    case 0: {
        u16 move = Item_MoveForTMHM(controller->bagCtx->selectedItem);

        StringTemplate_SetMoveName(controller->strTemplate, 0, move);

        if (Item_IsHMMove(move) == TRUE) {
            MessageLoader_GetString(controller->bagStringsLoader, Bag_Text_BootedUpHM, controller->stringBuffer);
        } else {
            MessageLoader_GetString(controller->bagStringsLoader, Bag_Text_BootedUpTM, controller->stringBuffer);
        }
    }
        Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
        Window_DrawMessageBoxWithScrollCursor(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE, BASE_TILE_MSG_BOX_FRAME, 12);

        controller->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(controller);
        controller->itemUseTaskState = 1;
        break;
    case 1:
        if (Text_IsPrinterActive(controller->msgBoxPrinterID)) {
            break;
        }

        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B) || gSystem.touchPressed) {
            String *string = MessageLoader_GetNewString(controller->bagStringsLoader, Bag_Text_TMHMContainedMove);

            Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
            StringTemplate_Format(controller->strTemplate, controller->stringBuffer, string);
            String_Free(string);

            controller->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(controller);
            controller->itemUseTaskState = 2;
        }
        break;
    case 2:
        if (Text_IsPrinterActive(controller->msgBoxPrinterID) != FALSE) {
            break;
        }

        BagUI_ShowYesNoMenu(controller);
        controller->itemUseTaskState = 3;
        break;
    case 3: {
        u32 selected;

        if (CheckDialScroll_Menu(controller) == TRUE) {
            break;
        }

        if (CheckDialButtonPressed(controller) == TRUE) {
            selected = Menu_ProcessExternalInputAndHandleExit(controller->menu, MENU_INPUT_CONFIRM, HEAP_ID_BAG);
            controller->dialButtonAnimStep = 1;
        } else {
            selected = Menu_ProcessInputAndHandleExit(controller->menu, HEAP_ID_BAG);
        }

        switch (selected) {
        case MENU_YES:
            App_StartScreenFade(TRUE, HEAP_ID_BAG);
            ToggleHideItemSprite(controller, FALSE);
            controller->bagCtx->exitCode = BAG_EXIT_CODE_USE_ITEM;
            return BAG_APP_STATE_EXIT;
        case MENU_NOTHING_CHOSEN:
            u8 action = Menu_GetLastAction(controller->menu);

            if (action == MENU_ACTION_MOVE_UP) {
                RotateDial(controller, 18);
            } else if (action == MENU_ACTION_MOVE_DOWN) {
                RotateDial(controller, -18);
            }
            break;
        case MENU_CANCEL:
            Window_EraseMessageBox(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE);
            Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
            BagUI_SetHighlightSpritesPalette(controller, 1);
            ToggleHideItemSprite(controller, FALSE);
            return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
        }
    } break;
    }

    return BAG_APP_STATE_RUN_ITEM_USE_TASK;
}

BOOL UseItemInBag(BagController *controller, u16 item)
{
    StringTemplate_SetPlayerName(controller->strTemplate, 0, controller->trainerInfo);
    StringTemplate_SetItemName(controller->strTemplate, 1, item);

    String *string;
    if (item == ITEM_BLACK_FLUTE) {
        string = MessageLoader_GetNewString(controller->bagStringsLoader, Bag_Text_UsedBlackFlute);
        SetFluteActive(controller, FLUTE_FACTOR_USED_BLACK);
        controller->selectedItemCount = 0;
    } else if (item == ITEM_WHITE_FLUTE) {
        string = MessageLoader_GetNewString(controller->bagStringsLoader, Bag_Text_UsedWhiteFlute);
        SetFluteActive(controller, FLUTE_FACTOR_USED_WHITE);
        controller->selectedItemCount = 0;
    } else if (item == ITEM_MAX_REPEL || item == ITEM_SUPER_REPEL || item == ITEM_REPEL) {
        string = TryUseRepel(controller, item);
    } else {
        return FALSE;
    }

    StringTemplate_Format(controller->strTemplate, controller->stringBuffer, string);
    String_Free(string);
    return TRUE;
}

String *TryUseRepel(BagController *controller, u16 item)
{
    if (SpecialEncounter_RepelStepsEmpty(GetSpecialEncounter(controller)) == FALSE) {
        controller->selectedItemCount = 0;
        return MessageLoader_GetNewString(controller->bagStringsLoader, Bag_Text_RepelEffectsLinger);
    }

    u32 stepCount = Item_LoadParam(item, ITEM_PARAM_EFFECT_PARAM, HEAP_ID_BAG);
    SetRepelSteps(controller, stepCount);
    controller->selectedItemCount = 1;
    Sound_PlayEffect(SEQ_SE_DP_CARD2_sseq);

    return MessageLoader_GetNewString(controller->bagStringsLoader, Bag_Text_UsedRepel);
}

void TrashSelectedItem(BagController *controller)
{
    Pocket_TryRemoveItem(controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].items, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].listEntryCount - 3, controller->bagCtx->selectedItem, controller->selectedItemCount, HEAP_ID_BAG);
    ListMenu_Free(controller->itemList, &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorScroll, &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorPos);
    StringList_Free(controller->itemListEntries);

    LoadCurrentPocketItemNames(controller);
    LimitItemListScroll(&controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorScroll, &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorPos, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].listEntryCount);
    RestrictItemListCursor(&controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorScroll, &controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorPos, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].listEntryCount, BAG_UI_NUM_VISIBLE_ITEMS);
    CreateItemListMenu(controller, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorScroll, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].cursorPos);
}

int InBagItemUseTask(BagController *controller)
{
    switch (controller->itemUseTaskState) {
    case 0:
        Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
        Window_DrawMessageBoxWithScrollCursor(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 0, BASE_TILE_MSG_BOX_FRAME, 12);
        controller->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(controller);
        controller->itemUseTaskState = 1;
        break;
    case 1:
        if (Text_IsPrinterActive(controller->msgBoxPrinterID)) {
            break;
        }

        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B) || gSystem.touchPressed) {
            Window_EraseMessageBox(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE);
            controller->itemUseTaskState = 2;
        }

        break;
    case 2:
        if (controller->selectedItemCount != 0) {
            TrashSelectedItem(controller);
        }

        Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
        BagUI_SetHighlightSpritesPalette(controller, 1);

        return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
    }

    return BAG_APP_STATE_RUN_ITEM_USE_TASK;
}

int ItemActionFunc_CheckTag(BagController *controller)
{
    BagUI_CloseItemActionsMenu(controller);
    App_StartScreenFade(TRUE, HEAP_ID_BAG);
    controller->bagCtx->exitCode = BAG_EXIT_CODE_CHECK_BERRY_TAG;

    return BAG_APP_STATE_EXIT;
}

int ItemActionFunc_Confirm(BagController *controller)
{
    BagUI_CloseItemActionsMenu(controller);
    App_StartScreenFade(TRUE, HEAP_ID_BAG);
    controller->bagCtx->exitCode = BAG_EXIT_CODE_POFFIN_BERRY_CHOSEN;

    return BAG_APP_STATE_EXIT;
}

int ItemActionFunc_Trash(BagController *controller)
{
    BagUI_CloseItemActionsMenu(controller);
    controller->selectedItemCount = 1;
    if (Pocket_GetItemQuantity(controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].items, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].listEntryCount - 3, controller->bagCtx->selectedItem, HEAP_ID_BAG) == 1) {
        BagUI_PrintConfirmItemTrashMsg(controller);
        return BAG_APP_STATE_SHOW_CONFIRM_TRASH_MSG;
    }

    BagUI_ShowItemTrashWindows(controller);
    BagUI_ShowItemCountArrows(controller, BAG_ITEM_COUNT_ARROWS_POS_TRASH);

    return BAG_APP_STATE_SELECT_ITEM_TRASH_COUNT;
}

int ProcessItemCountInput_TrashCount(BagController *controller)
{
    if (CheckDialItemAmountChange(controller, &controller->selectedItemCount, controller->selectedItemCountLimit) == TRUE) {
        BagUI_PrintItemTrashCount(controller);
        return BAG_APP_STATE_SELECT_ITEM_TRASH_COUNT;
    }

    if (CheckDialButtonPressed(controller) == TRUE) {
        BagUI_PrintConfirmItemTrashMsg(controller);
        BagUI_ToggleItemCountArrows(controller, FALSE);
        controller->dialButtonAnimStep = 1;

        return BAG_APP_STATE_SHOW_CONFIRM_TRASH_MSG;
    }

    switch (sub_0208C15C(&controller->selectedItemCount, controller->selectedItemCountLimit)) {
    case 0:
        break;
    case 1:
        RotateDial(controller, 18);
        BagUI_PrintItemTrashCount(controller);
        Sound_PlayEffect(SEQ_SE_DP_BAG_004_sseq);
        return BAG_APP_STATE_SELECT_ITEM_TRASH_COUNT;
    case 2:
        RotateDial(controller, -18);
        BagUI_PrintItemTrashCount(controller);
        Sound_PlayEffect(SEQ_SE_DP_BAG_004_sseq);
        return BAG_APP_STATE_SELECT_ITEM_TRASH_COUNT;
    }
    if (JOY_NEW(PAD_BUTTON_A)) {
        BagUI_PrintConfirmItemTrashMsg(controller);
        BagUI_ToggleItemCountArrows(controller, FALSE);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        return BAG_APP_STATE_SHOW_CONFIRM_TRASH_MSG;
    }
    if (JOY_NEW(PAD_BUTTON_B)) {
        BagUI_CloseItemTrashWindows(controller);
        BagUI_ToggleItemCountArrows(controller, FALSE);
        BagUI_SetHighlightSpritesPalette(controller, 1);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
    }

    return BAG_APP_STATE_SELECT_ITEM_TRASH_COUNT;
}

int ShowConfirmTrashMenu(BagController *controller)
{
    if (Text_IsPrinterActive(controller->msgBoxPrinterID) == FALSE) {
        BagUI_ShowYesNoMenu(controller);
        return BAG_APP_STATE_CONFIRM_TRASH;
    }

    return BAG_APP_STATE_SHOW_CONFIRM_TRASH_MSG;
}

int ProcessMenuInput_ConfirmTrash(BagController *controller)
{
    if (CheckDialScroll_Menu(controller) == TRUE) {
        return BAG_APP_STATE_CONFIRM_TRASH;
    }

    u32 selectedOption;
    if (CheckDialButtonPressed(controller) == TRUE) {
        selectedOption = Menu_ProcessExternalInputAndHandleExit(controller->menu, MENU_INPUT_CONFIRM, HEAP_ID_BAG);
        controller->dialButtonAnimStep = 1;
    } else {
        selectedOption = Menu_ProcessInputAndHandleExit(controller->menu, HEAP_ID_BAG);
    }

    switch (selectedOption) {
    case MENU_YES:
        String *string = MessageLoader_GetNewString(controller->bagStringsLoader, Bag_Text_ThrewAwayItem);

        if (controller->selectedItemCount == 1) {
            StringTemplate_SetItemName(controller->strTemplate, 0, controller->bagCtx->selectedItem);
        } else {
            StringTemplate_SetItemNamePlural(controller->strTemplate, 0, controller->bagCtx->selectedItem);
        }

        StringTemplate_SetNumber(controller->strTemplate, 1, controller->selectedItemCount, 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
        StringTemplate_Format(controller->strTemplate, controller->stringBuffer, string);
        String_Free(string);

        Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
        controller->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(controller);
        return BAG_APP_STATE_RESOLVE_TRASH;

    case MENU_NOTHING_CHOSEN:
        u8 action = Menu_GetLastAction(controller->menu);

        if (action == MENU_ACTION_MOVE_UP) {
            RotateDial(controller, 18);
        } else if (action == MENU_ACTION_MOVE_DOWN) {
            RotateDial(controller, -18);
        }
        break;
    case MENU_CANCEL:
        Window_EraseMessageBox(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE);
        Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
        BagUI_SetHighlightSpritesPalette(controller, 1);
        return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
    }

    return BAG_APP_STATE_CONFIRM_TRASH;
}

int ResolveTrash(BagController *controller)
{
    if (Text_IsPrinterActive(controller->msgBoxPrinterID)) {
        return BAG_APP_STATE_RESOLVE_TRASH;
    }

    controller->hideDescription = TRUE;
    TrashSelectedItem(controller);
    Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE]);

    return BAG_APP_STATE_SHOWING_TRASHED_MSG;
}

int CheckPlayerDismissedTrashedMsg(BagController *controller)
{
    if (Text_IsPrinterActive(controller->msgBoxPrinterID) == FALSE) {
        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B) || gSystem.touchPressed) {
            controller->hideDescription = FALSE;
            Window_EraseMessageBox(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE);
            Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
            BagUI_SetHighlightSpritesPalette(controller, 1);

            return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
        }
    }

    return BAG_APP_STATE_SHOWING_TRASHED_MSG;
}

int ItemActionFunc_Register(BagController *controller)
{
    Bag_RegisterItem(controller->bag, controller->bagCtx->selectedItem);
    ListMenu_Draw(controller->itemList);
    BagUI_CloseItemActionsMenu(controller);
    Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
    BagUI_SetHighlightSpritesPalette(controller, 1);

    return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
}

int ItemActionFunc_Deselect(BagController *controller)
{
    Bag_RegisterItem(controller->bag, ITEM_NONE);
    ListMenu_Draw(controller->itemList);
    BagUI_CloseItemActionsMenu(controller);
    Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
    BagUI_SetHighlightSpritesPalette(controller, 1);

    return BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
}

int ItemActionFunc_Give(BagController *controller)
{
    BagUI_CloseItemActionsMenu(controller);
    App_StartScreenFade(TRUE, HEAP_ID_BAG);
    ToggleHideItemSprite(controller, FALSE);
    controller->bagCtx->exitCode = BAG_EXIT_CODE_GIVE_ITEM;

    return BAG_APP_STATE_EXIT;
}

int ProcessItemListInput_GiveToMon(BagController *controller)
{
    StepPocketSelectorArrowsAnim(controller);
    if (CheckItemListDialScroll_Normal(controller) == TRUE) {
        return BAG_APP_STATE_SELECT_ITEM_TO_GIVE;
    }

    if (CheckPocketChange_DPad(controller) == TRUE) {
        return BAG_APP_STATE_SWITCH_POCKET;
    }

    if (CheckPocketChange_Touch(controller) == TRUE) {
        return BAG_APP_STATE_SWITCH_POCKET;
    }

    {
        u8 input = ProcessItemListMenuInput(controller);

        if (input == ITEM_LIST_INPUT_SELECT_ITEM) {
            if (Item_LoadParam(controller->bagCtx->selectedItem, ITEM_PARAM_PREVENT_TOSS, HEAP_ID_BAG)) {
                String *string;

                Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
                Window_DrawMessageBoxWithScrollCursor(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE, BASE_TILE_MSG_BOX_FRAME, 12);

                StringTemplate_SetItemName(controller->strTemplate, 0, controller->bagCtx->selectedItem);

                string = MessageLoader_GetNewString(controller->bagStringsLoader, Bag_Text_ItemCantBeHeld);

                StringTemplate_Format(controller->strTemplate, controller->stringBuffer, string);
                String_Free(string);
                controller->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(controller);
                BagUI_SetHighlightSpritesPalette(controller, 2);

                return BAG_APP_STATE_SHOWING_ITEM_CANT_BE_HELD_MSG;
            }

            controller->bagCtx->exitCode = BAG_EXIT_CODE_GIVE_FROM_MON_MENU;
            App_StartScreenFade(TRUE, HEAP_ID_BAG);

            return BAG_APP_STATE_EXIT;
        } else if (input == ITEM_LIST_INPUT_EXIT_BAG) {
            controller->bagCtx->exitCode = BAG_EXIT_CODE_GIVE_FROM_MON_MENU;
            return BAG_APP_STATE_EXIT;
        }
    }
    return BAG_APP_STATE_SELECT_ITEM_TO_GIVE;
}

int CheckPlayerDismissedItemCantBeHeldMsg(BagController *controller)
{
    if (Text_IsPrinterActive(controller->msgBoxPrinterID) == FALSE) {
        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B) || gSystem.touchPressed) {
            Window_EraseMessageBox(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE);
            Window_ScheduleCopyToVRAM(&controller->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
            BagUI_SetHighlightSpritesPalette(controller, 1);

            return BAG_APP_STATE_SELECT_ITEM_TO_GIVE;
        }
    }

    return BAG_APP_STATE_SHOWING_ITEM_CANT_BE_HELD_MSG;
}

int ProcessItemListInput_SellItems(BagController *controller)
{
    StepPocketSelectorArrowsAnim(controller);
    if (CheckItemListDialScroll_Normal(controller) == TRUE) {
        return BAG_APP_STATE_SELECT_ITEM_TO_SELL;
    }

    if (CheckPocketChange_DPad(controller) == TRUE) {
        return BAG_APP_STATE_SWITCH_POCKET;
    }

    if (CheckPocketChange_Touch(controller) == TRUE) {
        return BAG_APP_STATE_SWITCH_POCKET;
    }

    {
        u8 input = ProcessItemListMenuInput(controller);

        if (input == ITEM_LIST_INPUT_SELECT_ITEM) {
            String *string;

            BagUI_PrintMoney(controller, 0);
            Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
            Window_DrawMessageBoxWithScrollCursor(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 0, BASE_TILE_MSG_BOX_FRAME, 12);
            StringTemplate_SetItemName(controller->strTemplate, 0, controller->bagCtx->selectedItem);
            BagUI_SetHighlightSpritesPalette(controller, 2);

            controller->soldItemPrice = Item_LoadParam(controller->bagCtx->selectedItem, ITEM_PARAM_PRICE, HEAP_ID_BAG);

            if (Item_LoadParam(controller->bagCtx->selectedItem, ITEM_PARAM_PREVENT_TOSS, HEAP_ID_BAG) != 0
                || controller->soldItemPrice == 0) {
                string = MessageLoader_GetNewString(controller->bagStringsLoader, Bag_Text_CantSellItem);
                StringTemplate_Format(controller->strTemplate, controller->stringBuffer, string);
                String_Free(string);

                controller->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(controller);
                return BAG_APP_STATE_SHOWING_ITEMS_SOLD_MSG;
            }

            controller->selectedItemCount = 1;
            controller->soldItemPrice >>= 1;

            if (Pocket_GetItemQuantity(controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].items, controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].listEntryCount - 3, controller->bagCtx->selectedItem, HEAP_ID_BAG) == 1) {
                string = MessageLoader_GetNewString(controller->bagStringsLoader, Bag_Text_ConfirmSellPrice);
                StringTemplate_SetNumber(controller->strTemplate, 0, controller->selectedItemCount * controller->soldItemPrice, 6, PADDING_MODE_NONE, CHARSET_MODE_EN);
                StringTemplate_Format(controller->strTemplate, controller->stringBuffer, string);
                String_Free(string);

                controller->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(controller);
                return BAG_APP_STATE_PRINT_CONFIRM_SALE_MSG;
            }

            string = MessageLoader_GetNewString(controller->bagStringsLoader, Bag_Text_SellHowMany);
            StringTemplate_Format(controller->strTemplate, controller->stringBuffer, string);
            String_Free(string);

            controller->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(controller);
            return BAG_APP_STATE_WAIT_SELL_HOW_MANY_MSG;
        } else if (input == ITEM_LIST_INPUT_EXIT_BAG) {
            return BAG_APP_STATE_EXIT;
        }
    }

    return BAG_APP_STATE_SELECT_ITEM_TO_SELL;
}

int ShowSaleCountValueWindow(BagController *controller)
{
    if (Text_IsPrinterActive(controller->msgBoxPrinterID) == FALSE) {
        if (controller->selectedItemCountLimit > 99) {
            controller->selectedItemCountLimit = 99;
        }

        BagUI_PrintSellCountAndValue(controller, FALSE);
        BagUI_ShowItemCountArrows(controller, BAG_ITEM_COUNT_ARROWS_POS_SELL);
        return BAG_APP_STATE_SELECT_ITEM_SELL_COUNT;
    }

    return BAG_APP_STATE_WAIT_SELL_HOW_MANY_MSG;
}

int ProcessItemCountInput_SellCount(BagController *interface)
{
    if (CheckDialItemAmountChange(interface, &interface->selectedItemCount, interface->selectedItemCountLimit) == TRUE) {
        BagUI_PrintSellCountAndValue(interface, TRUE);
        return BAG_APP_STATE_SELECT_ITEM_SELL_COUNT;
    }
    if (CheckDialButtonPressed(interface) == TRUE) {
        String *string;

        BagUI_ToggleItemCountArrows(interface, FALSE);
        Window_EraseStandardFrame(&interface->windows[BAG_UI_WINDOW_SELL_COUNT_VALUE], TRUE);
        Window_FillTilemap(&interface->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
        string = MessageLoader_GetNewString(interface->bagStringsLoader, Bag_Text_ConfirmSellPrice);
        StringTemplate_SetNumber(interface->strTemplate, 0, interface->selectedItemCount * interface->soldItemPrice, 6, PADDING_MODE_NONE, CHARSET_MODE_EN);
        StringTemplate_Format(interface->strTemplate, interface->stringBuffer, string);
        String_Free(string);
        interface->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(interface);
        interface->dialButtonAnimStep = 1;

        return BAG_APP_STATE_PRINT_CONFIRM_SALE_MSG;
    }

    switch (sub_0208C15C(&interface->selectedItemCount, interface->selectedItemCountLimit)) {
    case 0:
        break;
    case 1:
        RotateDial(interface, 18);
        BagUI_PrintSellCountAndValue(interface, TRUE);
        Sound_PlayEffect(SEQ_SE_DP_BAG_004_sseq);
        return BAG_APP_STATE_SELECT_ITEM_SELL_COUNT;
    case 2:
        RotateDial(interface, -18);
        BagUI_PrintSellCountAndValue(interface, TRUE);
        Sound_PlayEffect(SEQ_SE_DP_BAG_004_sseq);
        return BAG_APP_STATE_SELECT_ITEM_SELL_COUNT;
    }
    if (JOY_NEW(PAD_BUTTON_A)) {
        String *string;

        BagUI_ToggleItemCountArrows(interface, FALSE);
        Window_EraseStandardFrame(&interface->windows[BAG_UI_WINDOW_SELL_COUNT_VALUE], TRUE);
        Window_FillTilemap(&interface->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);

        string = MessageLoader_GetNewString(interface->bagStringsLoader, Bag_Text_ConfirmSellPrice);

        StringTemplate_SetNumber(interface->strTemplate, 0, interface->selectedItemCount * interface->soldItemPrice, 6, PADDING_MODE_NONE, CHARSET_MODE_EN);
        StringTemplate_Format(interface->strTemplate, interface->stringBuffer, string);
        String_Free(string);
        interface->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(interface);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        return BAG_APP_STATE_PRINT_CONFIRM_SALE_MSG;
    }
    if (JOY_NEW(PAD_BUTTON_B)) {
        interface->soldItemPrice = 0;

        BagUI_ToggleItemCountArrows(interface, FALSE);
        Window_EraseStandardFrame(&interface->windows[BAG_UI_WINDOW_MONEY], TRUE);
        Window_EraseStandardFrame(&interface->windows[BAG_UI_WINDOW_SELL_COUNT_VALUE], TRUE);
        Window_EraseMessageBox(&interface->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE);
        Window_ScheduleCopyToVRAM(&interface->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
        BagUI_SetHighlightSpritesPalette(interface, 1);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        return BAG_APP_STATE_SELECT_ITEM_TO_SELL;
    }

    return BAG_APP_STATE_SELECT_ITEM_SELL_COUNT;
}

int WaitConfirmSaleMsgPrinted(BagController *controller)
{
    if (Text_IsPrinterActive(controller->msgBoxPrinterID) == 0) {
        BagUI_ShowYesNoMenu(controller);

        return BAG_APP_STATE_CONFIRM_SALE;
    }

    return BAG_APP_STATE_PRINT_CONFIRM_SALE_MSG;
}

int ProcessMenuInput_ConfirmSale(BagController *interface)
{
    if (CheckDialScroll_Menu(interface) == TRUE) {
        return BAG_APP_STATE_CONFIRM_SALE;
    }

    u32 selected;
    if (CheckDialButtonPressed(interface) == TRUE) {
        selected = Menu_ProcessExternalInputAndHandleExit(interface->menu, MENU_INPUT_CONFIRM, HEAP_ID_BAG);
        interface->dialButtonAnimStep = 1;
    } else {
        selected = Menu_ProcessInputAndHandleExit(interface->menu, HEAP_ID_BAG);
    }

    switch (selected) {
    case MENU_YES:
        String *string = MessageLoader_GetNewString(interface->bagStringsLoader, Bag_Text_TurnedOverItems);

        if (interface->selectedItemCount > 1) {
            StringTemplate_SetItemNamePlural(interface->strTemplate, 0, interface->bagCtx->selectedItem);
        } else {
            StringTemplate_SetItemName(interface->strTemplate, 0, interface->bagCtx->selectedItem);
        }

        StringTemplate_SetNumber(interface->strTemplate, 1, interface->selectedItemCount * interface->soldItemPrice, 6, PADDING_MODE_NONE, CHARSET_MODE_EN);
        StringTemplate_Format(interface->strTemplate, interface->stringBuffer, string);
        String_Free(string);

        Window_FillTilemap(&interface->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
        interface->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(interface);
        return BAG_APP_STATE_RESOLVE_SALE;
    case MENU_NOTHING_CHOSEN:
        u8 action = Menu_GetLastAction(interface->menu);

        if (action == MENU_ACTION_MOVE_UP) {
            RotateDial(interface, 18);
        } else if (action == MENU_ACTION_MOVE_DOWN) {
            RotateDial(interface, -18);
        }
        break;
    case MENU_CANCEL:
        interface->soldItemPrice = 0;
        Window_EraseStandardFrame(&interface->windows[BAG_UI_WINDOW_MONEY], TRUE);
        Window_EraseMessageBox(&interface->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE);
        Window_ScheduleCopyToVRAM(&interface->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
        BagUI_SetHighlightSpritesPalette(interface, 1);

        return BAG_APP_STATE_SELECT_ITEM_TO_SELL;
    }

    return BAG_APP_STATE_CONFIRM_SALE;
}

int ResolveSale(BagController *interface)
{
    if (Text_IsPrinterActive(interface->msgBoxPrinterID) != FALSE) {
        return BAG_APP_STATE_RESOLVE_SALE;
    }

    Sound_PlayEffect(SEQ_SE_DP_REGI_sseq);
    TrainerInfo_GiveMoney(interface->trainerInfo, interface->selectedItemCount * interface->soldItemPrice);

    if (interface->selectedItemCount == 1) {
        if (interface->bagCtx->soldAmount != 0xff) {
            interface->bagCtx->soldAmount++;
        }
    } else {
        interface->bagCtx->soldAmount = 2;
    }

    BagUI_PrintMoney(interface, TRUE);
    interface->hideDescription = TRUE;
    TrashSelectedItem(interface);
    Window_ScheduleCopyToVRAM(&interface->windows[BAG_UI_WINDOW_MSG_BOX_WIDE]);

    return BAG_APP_STATE_SHOWING_ITEMS_SOLD_MSG;
}

int CheckPlayerDismissedItemsSoldMsg(BagController *interface)
{
    if (Text_IsPrinterActive(interface->msgBoxPrinterID) == FALSE) {
        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B) || gSystem.touchPressed) {
            interface->hideDescription = FALSE;
            interface->soldItemPrice = 0;

            Window_EraseStandardFrame(&interface->windows[BAG_UI_WINDOW_MONEY], TRUE);
            Window_EraseMessageBox(&interface->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], FALSE);
            Window_ScheduleCopyToVRAM(&interface->windows[BAG_UI_WINDOW_ITEM_DESCRIPTION]);
            BagUI_SetHighlightSpritesPalette(interface, 1);

            return BAG_APP_STATE_SELECT_ITEM_TO_SELL;
        }
    }

    return BAG_APP_STATE_SHOWING_ITEMS_SOLD_MSG;
}

int ProcessItemListInput_Gardening(BagController *controller)
{
    StepPocketSelectorArrowsAnim(controller);

    if (CheckItemListDialScroll_Normal(controller) == TRUE) {
        return BAG_APP_STATE_SELECT_ITEM_GARDENING;
    }

    if (CheckPocketChange_DPad(controller) == TRUE) {
        return BAG_APP_STATE_SWITCH_POCKET;
    }

    if (CheckPocketChange_Touch(controller) == TRUE) {
        return BAG_APP_STATE_SWITCH_POCKET;
    }

    {
        u8 input = ProcessItemListMenuInput(controller);

        if (input == ITEM_LIST_INPUT_SELECT_ITEM) {
            if (controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx].pocketType == POCKET_ITEMS
                && Item_LoadParam(controller->bagCtx->selectedItem, ITEM_PARAM_FIELD_USE_FUNC, HEAP_ID_BAG) != ITEM_USE_FUNC_MULCH) {

                BagContext_FormatErrorMessage(controller->trainerInfo, controller->stringBuffer, controller->bagCtx->selectedItem, ITEM_USE_CANNOT_USE_GENERIC, HEAP_ID_BAG);
                Window_FillTilemap(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 15);
                Window_DrawMessageBoxWithScrollCursor(&controller->windows[BAG_UI_WINDOW_MSG_BOX_WIDE], 0, BASE_TILE_MSG_BOX_FRAME, 12);

                controller->msgBoxPrinterID = BagUI_PrintStrBufferToWideMsgBox(controller);
                return BAG_APP_STATE_SHOWING_ITEM_USE_MSG;
            }

            controller->bagCtx->exitCode = BAG_EXIT_CODE_USE_ITEM;
            App_StartScreenFade(TRUE, HEAP_ID_BAG);
            return BAG_APP_STATE_EXIT;
        } else if (input == ITEM_LIST_INPUT_EXIT_BAG) {
            controller->bagCtx->exitCode = BAG_EXIT_CODE_DONE;
            return BAG_APP_STATE_EXIT;
        }
    }
    return BAG_APP_STATE_SELECT_ITEM_GARDENING;
}

void RotateDial(BagController *controller, s8 angle)
{
    s16 dialRotation = Bg_GetRotation(controller->bgConfig, BG_LAYER_SUB_3);

    dialRotation += angle;

    if (dialRotation >= 360) {
        dialRotation -= 360;
    } else if (dialRotation < 0) {
        dialRotation += 360;
    }

    Bg_ScheduleAffineRotation(controller->bgConfig, BG_LAYER_SUB_3, BG_AFFINE_UPDATE_SET_ROTATION, dialRotation);
    controller->dialRotation = dialRotation;
}

BOOL DetectPlayerTouchedDial(void)
{
    return TouchScreen_CheckPressedHitTableID(sDialTouchedTouchBox) == 1;
}

BOOL DetectPlayerHeldDial(void)
{
    return TouchScreen_CheckHeldHitTableID(sDialHeldTouchBox) == 1;
}

BOOL CalcDialScroll(BagController *controller, u16 stepAngle)
{
    if (DetectPlayerTouchedDial() == TRUE) {
        controller->isTouchingDial = TRUE;
        controller->queuedScroll = 0;
        controller->queuedScrollRemainder = 0;
        controller->previousTouchX = gSystem.touchX;
        controller->previousTouchY = gSystem.touchY;
    }

    if (controller->isTouchingDial == TRUE) {
        if (DetectPlayerHeldDial() == TRUE) {
            s32 scrollArcLength, scrollAngle;

            scrollArcLength = ApproximateArcLength(DIAL_CENTER_X - controller->previousTouchX, DIAL_CENTER_Y - controller->previousTouchY, DIAL_CENTER_X - gSystem.touchX, DIAL_CENTER_Y - gSystem.touchY, DIAL_RADIUS);
            scrollAngle = CalcRadialAngle(DIAL_RADIUS, scrollArcLength * 2);
            scrollAngle = ((scrollAngle << 8) / 182) >> 8;
            controller->dialRotation += scrollAngle;

            if (controller->dialRotation < 0) {
                controller->dialRotation += 360;
            } else if (controller->dialRotation >= 360) {
                controller->dialRotation -= 360;
            }

            Bg_ScheduleAffineRotation(controller->bgConfig, BG_LAYER_SUB_3, BG_AFFINE_UPDATE_SET_ROTATION, controller->dialRotation);
            {
                s32 circumference = 2 * DIAL_RADIUS * 3.14;
                s32 stepDistance = circumference / stepAngle;
                if (scrollArcLength > 0) {
                    if (controller->queuedScroll < 0) { // Changed direction
                        controller->queuedScroll = scrollArcLength / stepDistance;
                        controller->queuedScrollRemainder = scrollArcLength % stepDistance;
                    } else {
                        controller->queuedScroll += ((controller->queuedScrollRemainder + scrollArcLength) / stepDistance);
                        controller->queuedScrollRemainder = (controller->queuedScrollRemainder + scrollArcLength) % stepDistance;
                    }
                } else if (scrollArcLength < 0) {
                    if (controller->queuedScroll > 0) { // Changed direction
                        controller->queuedScroll = scrollArcLength / stepDistance;
                        controller->queuedScrollRemainder = scrollArcLength % stepDistance;
                    } else {
                        controller->queuedScroll += ((controller->queuedScrollRemainder + scrollArcLength) / stepDistance);
                        controller->queuedScrollRemainder = (controller->queuedScrollRemainder + scrollArcLength) % stepDistance;
                    }
                }
            }
            controller->previousTouchX = gSystem.touchX;
            controller->previousTouchY = gSystem.touchY;
        } else {
            controller->isTouchingDial = 0;
            controller->queuedScroll = 0;
        }

        return TRUE;
    }

    return FALSE;
}

BOOL CheckItemListDialScroll_Normal(BagController *controller)
{
    BOOL scrolling = CalcDialScroll(controller, 36);

    if (controller->queuedScroll > 0) {
        if (DoItemListInput_Normal(controller, PAD_KEY_UP) == TRUE) {
            controller->queuedScroll--;
        } else {
            controller->queuedScroll = 0;
        }

        return TRUE;
    } else if (controller->queuedScroll < 0) {
        if (DoItemListInput_Normal(controller, PAD_KEY_DOWN) == TRUE) {
            controller->queuedScroll++;
        } else {
            controller->queuedScroll = 0;
        }

        return TRUE;
    }

    return scrolling;
}

BOOL DoItemListInput_Normal(BagController *interface, u16 input)
{
    u16 cursorScroll = interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorScroll;
    u16 cursorPos = interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorPos;

    ListMenu_TestInput(interface->itemList, NULL, cursorScroll, cursorPos, TRUE, input, &cursorScroll, &cursorPos);

    if (cursorScroll == interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorScroll
        && cursorPos == interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorPos) {
        return FALSE;
    }

    ManagedSprite_SetPositionXY(interface->sprites[BAG_SPRITE_ITEM_HIGHLIGHT], 177, 24 + TEXT_LINES(cursorPos - 1));

    interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorScroll = cursorScroll;
    interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorPos = cursorPos;

    return TRUE;
}

BOOL CheckItemListDialScroll_Sorting(BagController *interface)
{
    BOOL scrolling = CalcDialScroll(interface, 36);

    if (interface->queuedScroll > 0) {
        if (DoItemListInput_Sorting(interface, PAD_KEY_UP) == TRUE) {
            interface->queuedScroll--;
        } else {
            interface->queuedScroll = 0;
        }

        return TRUE;
    } else if (interface->queuedScroll < 0) {
        if (DoItemListInput_Sorting(interface, PAD_KEY_DOWN) == TRUE) {
            interface->queuedScroll++;
        } else {
            interface->queuedScroll = 0;
        }

        return TRUE;
    }

    return scrolling;
}

BOOL DoItemListInput_Sorting(BagController *interface, u16 input)
{
    u16 cursorScroll = interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorScroll;
    u16 cursorPos = interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorPos;

    ListMenu_TestInput(interface->itemList, NULL, cursorScroll, cursorPos, TRUE, input, &cursorScroll, &cursorPos);

    if (cursorScroll == interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorScroll
        && cursorPos == interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorPos) {
        return FALSE;
    }

    ManagedSprite_SetPositionXY(interface->sprites[BAG_SPRITE_MOVING_ITEM_POS_BAR], 177, 24 + TEXT_LINES(cursorPos - 1) - 8);

    interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorScroll = cursorScroll;
    interface->bagCtx->accessiblePockets[interface->bagCtx->currPocketIdx].cursorPos = cursorPos;

    return TRUE;
}

BOOL CheckDialScroll_Menu(BagController *controller)
{
    BOOL isUsingDial = CalcDialScroll(controller, 18);

    if (controller->queuedScroll > 0) {
        if (DoMenuInput(controller, MENU_INPUT_MOVE_UP) == TRUE) {
            controller->queuedScroll--;
        } else {
            controller->queuedScroll = 0;
        }

        return TRUE;
    } else if (controller->queuedScroll < 0) {
        if (DoMenuInput(controller, MENU_INPUT_MOVE_DOWN) == TRUE) {
            controller->queuedScroll++;
        } else {
            controller->queuedScroll = 0;
        }

        return TRUE;
    }

    return isUsingDial;
}

BOOL DoMenuInput(BagController *controller, u8 input)
{
    u8 previousPos = Menu_GetCursorPos(controller->menu);

    Menu_ProcessExternalInput(controller->menu, input);

    if (previousPos == Menu_GetCursorPos(controller->menu)) {
        return FALSE;
    }

    return TRUE;
}

BOOL CheckDialItemAmountChange(BagController *controller, s16 *amount, u16 maxValue)
{
    BOOL isUsingDial = CalcDialScroll(controller, 18);
    s16 prevAmount = *amount;

    if (controller->queuedScroll > 0) {
        controller->queuedScroll--;
        *amount += 1;

        if (*amount > maxValue) {
            *amount = 1;
        }

        if (*amount == prevAmount) {
            return FALSE;
        }

        Sound_PlayEffect(SEQ_SE_DP_BAG_004_sseq);
        return TRUE;
    } else if (controller->queuedScroll < 0) {
        controller->queuedScroll++;
        *amount -= 1;

        if (*amount <= 0) {
            *amount = maxValue;
        }

        if (*amount == prevAmount) {
            return FALSE;
        }

        Sound_PlayEffect(SEQ_SE_DP_BAG_004_sseq);
        return TRUE;
    }

    return isUsingDial;
}
