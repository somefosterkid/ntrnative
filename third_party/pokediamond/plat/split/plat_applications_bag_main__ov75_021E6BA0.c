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

int BagApplication_Init(ApplicationManager *appMan, int *state)
{
    BagController *controller;

    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();

    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);
    G2_BlendNone();
    G2S_BlendNone();

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_BAG, HEAP_SIZE_BAG);

    controller = ApplicationManager_NewData(appMan, sizeof(BagController), HEAP_ID_BAG);
    memset(controller, 0, sizeof(BagController));
    controller->bagCtx = ApplicationManager_Args(appMan);

    RetrieveSaveData(controller);

    controller->bgConfig = BgConfig_New(HEAP_ID_BAG);
    controller->trainerGender = TrainerInfo_Gender(controller->trainerInfo);

    StartScreenFade(FADE_MAIN_THEN_SUB, FADE_TYPE_DOWNWARD_IN, FADE_TYPE_DOWNWARD_IN, COLOR_BLACK, 6, 1, HEAP_ID_BAG);
    SetAutorepeat(3, 8);

    RestoreCursorPosition(controller);
    SetupTextLoaders(controller);
    InitItemNameBuffers(controller);
    CountAccessiblePockets(controller);
    CalcPocketSelectorIconsPos(controller);
    SetVRAMBanks();
    SetupBGLayers(controller->bgConfig);
    LoadGraphics(controller);
    DrawTouchScreenButtons(controller);

    EnableTouchPad();
    InitializeTouchPad(4);

    BagUI_CreateWindows(controller);
    RenderControlFlags_SetSpeedUpOnTouch(TRUE);
    BagUI_LoadPocketNames(controller);
    BagUI_ClearPocketNameBox(controller);
    BagUI_PrintPocketNames(controller);
    BagUI_DrawPocketSelectorIcons(controller);
    BagUI_LoadItemActionStrings(controller);
    BagUI_LoadItemCountStrings(controller);
    LoadCurrentPocketItemNames(controller);

    // Can't use a temporary variable since it wouldn't match
#define pocket controller->bagCtx->accessiblePockets[controller->bagCtx->currPocketIdx]
    LimitItemListScroll(&pocket.cursorScroll, &pocket.cursorPos, pocket.listEntryCount);
    RestrictItemListCursor(&pocket.cursorScroll, &pocket.cursorPos, pocket.listEntryCount, BAG_UI_NUM_VISIBLE_ITEMS);
    BagUI_InitSprites(controller);
    CreateItemListMenu(controller, pocket.cursorScroll, pocket.cursorPos);
#undef pocket

    if (controller->bagCtx->mode == BAG_MODE_POFFIN_SINGLEPLAYER || controller->bagCtx->mode == BAG_MODE_POFFIN_MULTIPLAYER) {
        BagUI_DrawPoffinCountMsgBox(controller);
    }

    SetVBlankCallback(BagUIVBlankCB, controller);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_BAG, SEQ_NONE, 0);
    NetworkIcon_InitIfConnected();

    return TRUE;
}

int BagApplication_Main(ApplicationManager *appMan, int *state)
{
    BagController *controller = ApplicationManager_Data(appMan);

    switch (*state) {
    case BAG_APP_STATE_WAIT_INITIAL_SCREEN_FADE:
        if (IsScreenFadeDone() == TRUE) {
            if (controller->bagCtx->mode == BAG_MODE_SELL_ITEMS) {
                *state = BAG_APP_STATE_SELECT_ITEM_TO_SELL;
            } else if (controller->bagCtx->mode == BAG_MODE_GIVE_TO_MON) {
                *state = BAG_APP_STATE_SELECT_ITEM_TO_GIVE;
            } else if (controller->bagCtx->mode == BAG_MODE_GARDENING) {
                *state = BAG_APP_STATE_SELECT_ITEM_GARDENING;
            } else {
                *state = BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
            }
        }
        break;
    case BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL:
        *state = ProcessItemListInput_Normal(controller);
        break;
    case BAG_APP_STATE_SWITCH_POCKET:
        StepPocketSelectorArrowsAnim(controller);
        if (DoPocketSwitch(controller) == TRUE) {
            if (controller->bagCtx->mode == BAG_MODE_SELL_ITEMS) {
                *state = BAG_APP_STATE_SELECT_ITEM_TO_SELL;
            } else if (controller->bagCtx->mode == BAG_MODE_GIVE_TO_MON) {
                *state = BAG_APP_STATE_SELECT_ITEM_TO_GIVE;
            } else if (controller->bagCtx->mode == BAG_MODE_GARDENING) {
                *state = BAG_APP_STATE_SELECT_ITEM_GARDENING;
            } else {
                *state = BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
            }
        }
        break;
    case BAG_APP_STATE_MOVING_ITEM:
        if (ProcessItemListInput_MovingItem(controller) == TRUE) {
            *state = BAG_APP_STATE_WAIT_SELECT_ITEM_GENERAL;
        }
        break;
    case BAG_APP_STATE_WAIT_SELECT_ITEM_ACTION:
        *state = ProcessMenuInput_SelectAction(controller);
        break;
    case BAG_APP_STATE_UNUSED_5:
        break;
    case BAG_APP_STATE_UNUSED_6:
        break;
    case BAG_APP_STATE_SELECT_ITEM_TRASH_COUNT:
        *state = ProcessItemCountInput_TrashCount(controller);
        break;
    case BAG_APP_STATE_SHOW_CONFIRM_TRASH_MSG:
        *state = ShowConfirmTrashMenu(controller);
        break;
    case BAG_APP_STATE_CONFIRM_TRASH:
        *state = ProcessMenuInput_ConfirmTrash(controller);
        break;
    case BAG_APP_STATE_RESOLVE_TRASH:
        *state = ResolveTrash(controller);
        break;
    case BAG_APP_STATE_SHOWING_TRASHED_MSG:
        *state = CheckPlayerDismissedTrashedMsg(controller);
        break;
    case BAG_APP_STATE_SHOWING_ITEM_USE_MSG:
        *state = CheckPlayerDismissedItemUseMsg(controller);
        break;
    case BAG_APP_STATE_RUN_ITEM_USE_TASK:
        *state = RunItemUseCallback(controller);
        break;
    case BAG_APP_STATE_SELECT_ITEM_TO_GIVE:
        *state = ProcessItemListInput_GiveToMon(controller);
        break;
    case BAG_APP_STATE_SHOWING_ITEM_CANT_BE_HELD_MSG:
        *state = CheckPlayerDismissedItemCantBeHeldMsg(controller);
        break;
    case BAG_APP_STATE_SELECT_ITEM_TO_SELL:
        *state = ProcessItemListInput_SellItems(controller);
        break;
    case BAG_APP_STATE_WAIT_SELL_HOW_MANY_MSG:
        *state = ShowSaleCountValueWindow(controller);
        break;
    case BAG_APP_STATE_SELECT_ITEM_SELL_COUNT:
        *state = ProcessItemCountInput_SellCount(controller);
        break;
    case BAG_APP_STATE_PRINT_CONFIRM_SALE_MSG:
        *state = WaitConfirmSaleMsgPrinted(controller);
        break;
    case BAG_APP_STATE_CONFIRM_SALE:
        *state = ProcessMenuInput_ConfirmSale(controller);
        break;
    case BAG_APP_STATE_RESOLVE_SALE:
        *state = ResolveSale(controller);
        break;
    case BAG_APP_STATE_SHOWING_ITEMS_SOLD_MSG:
        *state = CheckPlayerDismissedItemsSoldMsg(controller);
        break;
    case BAG_APP_STATE_SELECT_ITEM_GARDENING:
        *state = ProcessItemListInput_Gardening(controller);
        break;
    case BAG_APP_STATE_EXIT:
        if (IsScreenFadeDone() == TRUE) {
            return TRUE;
        }
        break;
    }

    StepDialButtonPressedAnim(controller);
    BagUI_TickBtnShockwaveAnim(controller);
    BagUI_TickSpriteAnimations(controller);
    SpriteSystem_DrawSprites(controller->spriteMan);

    return FALSE;
}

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
