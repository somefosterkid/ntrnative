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

static void RetrieveSaveData(BagController *controller);
void BagUIVBlankCB(void *data);
void SetVRAMBanks(void);
void SetupBGLayers(BgConfig *bgConfig);
static void FreeBGLayers(BgConfig *bgConfig);
static void LoadGraphics(BagController *controller);
static u8 ProcessItemListMenuInput(BagController *interface);
static u8 CheckPocketChange_DPad(BagController *controller);
static int ProcessMenuInput_SelectAction(BagController *controller);
static void LoadCurrentPocketItemNames(BagController *controller);
static void LimitItemListScroll(u16 *cursorScroll, u16 *cursorPos, u8 numEntries);
static void RestrictItemListCursor(u16 *cursorScroll, u16 *cursorPos, u8 numEntries, u8 numVisibleSlots);
static void CreateItemListMenu(BagController *controller, u16 initialScroll, u16 initialPos);
static void ItemListMenuCursorCB(ListMenu *menu, u32 index, u8 onInit);
static void ItemListMenuPrintCB(ListMenu *menu, u32 index, u8 yOffset);
static void FreeItemListMenu(BagController *controller);
static void CountAccessiblePockets(BagController *controller);
static void CalcPocketSelectorIconsPos(BagController *controller);
static int CheckPlayerPressedPocketButton(BagController *controller);
static void StepPocketSelectorArrowsAnim(BagController *controller);
static u8 CheckPocketChange_Touch(BagController *controller);
static int CheckPlayerHeldPocketButton(BagController *controller);
static u8 StepPocketSelectorAnim(BagController *controller);
static void DrawPocketButton(BagController *interface, u8 pocketIdx, u8 buttonState);
static void DrawTouchScreenButtons(BagController *controller);
static u8 CanMoveSelectedEntry(BagController *controller);
static void StartMovingItem(BagController *controller);
static u8 ProcessItemListInput_MovingItem(BagController *controller);
static void MoveItemToCurrentPosition(BagController *controller);
static void StopMovingItem(BagController *controller);
static void SwitchSpritesForSorting(BagController *interface);
static void SetupPocketChangeFromDPad(BagController *controller);
static void SetupPocketChangeFromTouch(BagController *controller);
static void SetupPocketSwitch(BagController *controller);
static u8 DoPocketSwitch(BagController *controller);
static u8 DoDPadPocketSwitch(BagController *controller);
static u8 StepPocketSwitchPressedButtonAnim(BagController *controller);
static u8 StepPocketSelectorAnim(BagController *controller);
static void SetupTextLoaders(BagController *controller);
static void MakeItemActionsMenu(BagController *controller);
static void InitItemNameBuffers(BagController *controller);
static void FreeItemNameBuffers(BagController *controller);
static int ItemActionFunc_Use(BagController *controller);
static int ItemActionFunc_CheckTag(BagController *controller);
static int ItemActionFunc_Confirm(BagController *controller);
static int ItemActionFunc_Trash(BagController *controller);
static int ItemActionFunc_Give(BagController *controller);
static int ItemActionFunc_Register(BagController *controller);
static int ItemActionFunc_Deselect(BagController *controller);
static int ProcessItemListInput_Normal(BagController *controller);
static int ProcessItemListInput_SellItems(BagController *controller);
static int CheckPlayerDismissedItemsSoldMsg(BagController *interface);
static int ShowSaleCountValueWindow(BagController *controller);
static int ProcessItemCountInput_SellCount(BagController *interface);
static int WaitConfirmSaleMsgPrinted(BagController *controller);
static int ProcessMenuInput_ConfirmSale(BagController *interface);
static int ResolveSale(BagController *interface);
static int CheckPlayerDismissedItemUseMsg(BagController *interface);
static int ProcessItemCountInput_TrashCount(BagController *controller);
static int ShowConfirmTrashMenu(BagController *controller);
static int ProcessMenuInput_ConfirmTrash(BagController *controller);
static int ResolveTrash(BagController *controller);
static int CheckPlayerDismissedTrashedMsg(BagController *controller);
static int ProcessItemListInput_GiveToMon(BagController *controller);
static int CheckPlayerDismissedItemCantBeHeldMsg(BagController *controller);
static int ProcessItemListInput_Gardening(BagController *controller);
static void RestoreCursorPosition(BagController *controller);
static void SaveCursorPosition(BagController *controller);
static int HandleItemUsed(BagController *interface);
static int RunItemUseCallback(BagController *controller);
static int TMHMUseTask(BagController *controller);
static BOOL UseItemInBag(BagController *controller, u16 item);
static String *TryUseRepel(BagController *controller, u16 item);
static void TrashSelectedItem(BagController *controller);
static int InBagItemUseTask(BagController *controller);
static void ToggleHideItemSprite(BagController *controller, u8 hide);
static BOOL CheckDialButtonPressed(BagController *controller);
static void DrawDialButton(BagController *controller, u8 buttonState);
static void StepDialButtonPressedAnim(BagController *controller);
static void RotateDial(BagController *controller, s8 angle);
static BOOL CheckDialScroll_Menu(BagController *controller);
static BOOL CalcDialScroll(BagController *controller, u16 stepAngle);
static BOOL CheckItemListDialScroll_Normal(BagController *controller);
static BOOL CheckItemListDialScroll_Sorting(BagController *interface);
static BOOL CheckDialItemAmountChange(BagController *controller, s16 *amount, u16 maxValue);
static BOOL DoItemListInput_Normal(BagController *interface, u16 input);
static BOOL DoItemListInput_Sorting(BagController *interface, u16 input);
static BOOL DoMenuInput(BagController *controller, u8 input);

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

void SetVRAMBanks(void)
{
    GXBanks banks = {
        GX_VRAM_BG_128_A,
        GX_VRAM_BGEXTPLTT_NONE,
        GX_VRAM_SUB_BG_128_C,
        GX_VRAM_SUB_BGEXTPLTT_NONE,
        GX_VRAM_OBJ_128_B,
        GX_VRAM_OBJEXTPLTT_NONE,
        GX_VRAM_SUB_OBJ_16_I,
        GX_VRAM_SUB_OBJEXTPLTT_NONE,
        GX_VRAM_TEX_NONE,
        GX_VRAM_TEXPLTT_NONE
    };

    GXLayers_SetBanks(&banks);
}

void SetupBGLayers(BgConfig *bgConfig)
{
    GraphicsModes graphicsModes = {
        GX_DISPMODE_GRAPHICS,
        GX_BGMODE_0,
        GX_BGMODE_1,
        GX_BG0_AS_2D,
    };
    SetAllGraphicsModes(&graphicsModes);

    BgTemplate layerMain0 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_0, &layerMain0, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_0);

    BgTemplate layerMain1 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_1, &layerMain1, BG_TYPE_STATIC);

    BgTemplate layerMain2 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe800,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_2, &layerMain2, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_MAIN_2);

    BgTemplate layerMain3 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xe000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    Bg_InitFromTemplate(bgConfig, BG_LAYER_MAIN_3, &layerMain3, BG_TYPE_STATIC);

    BgTemplate layerSub0 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf800,
        .charBase = GX_BG_CHARBASE_0x10000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 0,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_0, &layerSub0, BG_TYPE_STATIC);
    Bg_ClearTilemap(bgConfig, BG_LAYER_SUB_0);

    BgTemplate layerSub1 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0xf000,
        .charBase = GX_BG_CHARBASE_0x08000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 1,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_1, &layerSub1, BG_TYPE_STATIC);

    BgTemplate layerSub3 = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x400,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_256,
        .screenBase = GX_BG_SCRBASE_0xe800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    Bg_InitFromTemplate(bgConfig, BG_LAYER_SUB_3, &layerSub3, BG_TYPE_AFFINE);

    Bg_ScheduleAffineRotationCenter(bgConfig, BG_LAYER_SUB_3, BG_AFFINE_UPDATE_SET_X_CENTER, DIAL_CENTER_X);
    Bg_ScheduleAffineRotationCenter(bgConfig, BG_LAYER_SUB_3, BG_AFFINE_UPDATE_SET_Y_CENTER, DIAL_CENTER_Y);

    Bg_ClearTilesRange(BG_LAYER_MAIN_0, 32, 0, HEAP_ID_BAG);
    Bg_ClearTilesRange(BG_LAYER_SUB_0, 32, 0, HEAP_ID_BAG);
}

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
