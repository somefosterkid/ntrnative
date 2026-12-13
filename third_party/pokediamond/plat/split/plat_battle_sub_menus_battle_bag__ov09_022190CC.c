#include "battle_sub_menus/battle_bag.h"

#include "generated/text_banks.h"

#include "struct_decls/battle_system.h"

#include "battle/battle_lib.h"
#include "battle/battle_system.h"
#include "battle/indicator.h"
#include "battle_sub_menus/battle_bag_buttons.h"
#include "battle_sub_menus/battle_bag_sprites.h"
#include "battle_sub_menus/battle_bag_text.h"
#include "battle_sub_menus/battle_bag_utils.h"
#include "battle_sub_menus/battle_sub_menu_cursor.h"

#include "bag.h"
#include "bg_window.h"
#include "font.h"
#include "font_special_chars.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "item.h"
#include "message.h"
#include "narc.h"
#include "palette.h"
#include "party.h"
#include "pc_boxes.h"
#include "pokemon.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite_system.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "touch_screen.h"

#include "res/text/bank/battle_bag.h"
#include "res/text/bank/common_strings.h"

#define TASK_STATE_INITIALIZE               0
#define TASK_STATE_MENU_SCREEN              1
#define TASK_STATE_POCKET_MENU_SCREEN       2
#define TASK_STATE_USE_ITEM_SCREEN          3
#define TASK_STATE_SETUP_MENU_SCREEN        4
#define TASK_STATE_SETUP_POCKET_MENU_SCREEN 5
#define TASK_STATE_SETUP_USE_ITEM_SCREEN    6
#define TASK_STATE_CHANGE_POCKET_PAGE       7
#define TASK_STATE_CLEAR_ERROR_MESSAGE      8
#define TASK_STATE_AWAITING_TEXT_FINISH     9
#define TASK_STATE_AWAITING_INPUT           10
#define TASK_STATE_SCREEN_TRANSITION        11
#define TASK_STATE_CATCH_TUTORIAL           12
#define TASK_STATE_EXIT                     13
#define TASK_STATE_FINISH_TASK              14

enum CatchTutorialState {
    CATCH_TUTORIAL_STATE_MENU_SCREEN = 0,
    CATCH_TUTORIAL_STATE_SETUP_POCKET_MENU_SCREEN,
    CATCH_TUTORIAL_STATE_POCKET_MENU_SCREEN,
    CATCH_TUTORIAL_STATE_SETUP_USE_ITEM_SCREEN,
    CATCH_TUTORIAL_STATE_USE_ITEM_SCREEN,
};

#define POCKET_NEXT_PAGE 1
#define POCKET_PREV_PAGE -1

static void BattleBagTask_Tick(SysTask *task, void *taskParam);
static u8 BattleBagTask_Initialize(BattleBag *battleBag);
static u8 BattleBagTask_MenuScreen(BattleBag *battleBag);
static u8 BattleBagTask_PocketMenuScreen(BattleBag *battleBag);
static u8 BattleBagTask_UseItemScreen(BattleBag *battleBag);
static u8 BattleBagTask_SetupMenuScreen(BattleBag *battleBag);
static u8 BattleBagTask_SetupPocketMenuScreen(BattleBag *battleBag);
static u8 BattleBagTask_SetupUseItemScreen(BattleBag *battleBag);
static u8 BattleBagTask_ChangePocketPage(BattleBag *battleBag);
static u8 BattleBagTask_ClearErrorMessage(BattleBag *battleBag);
static u8 BattleBagTask_AwaitingTextFinish(BattleBag *battleBag);
static u8 BattleBagTask_AwaitingInput(BattleBag *battleBag);
static u8 BattleBagTask_ScreenTransition(BattleBag *battleBag);
static u8 BattleBagTask_CatchTutorial(BattleBag *battleBag);
static u8 BattleBagTask_Exit(BattleBag *battleBag);
static BOOL BattleBagTask_FinishTask(SysTask *task, BattleBag *battleBag);
void InitializeBackground(BattleBag *battleBag);
static void CleanupBackground(BgConfig *background);
static void LoadGraphicsData(BattleBag *battleBag);
static void InitializeMessageLoader(BattleBag *battleBag);
static void CleanupMessageLoader(BattleBag *battleBag);
static u8 TryUseItem(BattleBag *battleBag);
static void SetupBackgroundScroll(BattleBag *battleBag, enum BattleBagScreen screen);
static void ChangeBattleBagScreen(BattleBag *battleBag, u8 screen);
static int CheckTouchRectIsPressed(BattleBag *battleBag, const TouchScreenRect *rect);
static void UseBagItem(BattleSystem *battleSys, u16 item, u16 category, enum HeapID heapID);

extern const TouchScreenRect sMenuTouchRects[];

extern const TouchScreenRect sPocketMenuTouchRects[];

extern const TouchScreenRect sUseItemMenuTouchRects[];

void BattleBagTask_Start(BattleBagContext *context);

void BattleBagTask_Tick(SysTask *task, void *taskParam);

u8 BattleBagTask_Initialize(BattleBag *battleBag);

u8 BattleBagTask_MenuScreen(BattleBag *battleBag);

u8 BattleBagTask_PocketMenuScreen(BattleBag *battleBag);

u8 BattleBagTask_ChangePocketPage(BattleBag *battleBag);

u8 BattleBagTask_UseItemScreen(BattleBag *battleBag);

u8 TryUseItem(BattleBag *battleBag);

u8 BattleBagTask_SetupMenuScreen(BattleBag *battleBag);

u8 BattleBagTask_SetupPocketMenuScreen(BattleBag *battleBag);

u8 BattleBagTask_SetupUseItemScreen(BattleBag *battleBag);

u8 BattleBagTask_ClearErrorMessage(BattleBag *battleBag);

u8 BattleBagTask_AwaitingTextFinish(BattleBag *battleBag);

u8 BattleBagTask_AwaitingInput(BattleBag *battleBag);

u8 BattleBagTask_ScreenTransition(BattleBag *battleBag);

u8 BattleBagTask_Exit(BattleBag *battleBag);

BOOL BattleBagTask_FinishTask(SysTask *task, BattleBag *battleBag);

u8 BattleBagTask_CatchTutorial(BattleBag *battleBag);

void InitializeBackground(BattleBag *battleBag)
{
    {
        GraphicsModes graphicsMode = {
            .displayMode = GX_DISPMODE_GRAPHICS,
            .mainBgMode = GX_BGMODE_0,
            .subBgMode = GX_BGMODE_0,
            .bg0As2DOr3D = GX_BG0_AS_3D,
        };

        SetScreenGraphicsModes(&graphicsMode, DS_SCREEN_SUB);
    }

    {
        BgTemplate background = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x2000,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_512x512,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xd000,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_23,
            .priority = 3,
            .areaOver = 0,
            .mosaic = FALSE
        };

        Bg_InitFromTemplate(battleBag->background, BG_LAYER_SUB_2, &background, BG_TYPE_STATIC);
    }

    {
        BgTemplate background = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf800,
            .charBase = GX_BG_CHARBASE_0x10000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 1,
            .areaOver = 0,
            .mosaic = FALSE
        };

        Bg_InitFromTemplate(battleBag->background, BG_LAYER_SUB_1, &background, BG_TYPE_STATIC);
        Bg_ClearTilemap(battleBag->background, BG_LAYER_SUB_1);
    }

    {
        BgTemplate background = {
            .x = 0,
            .y = 0,
            .bufferSize = 0x800,
            .baseTile = 0,
            .screenSize = BG_SCREEN_SIZE_256x256,
            .colorMode = GX_BG_COLORMODE_16,
            .screenBase = GX_BG_SCRBASE_0xf000,
            .charBase = GX_BG_CHARBASE_0x00000,
            .bgExtPltt = GX_BG_EXTPLTT_01,
            .priority = 0,
            .areaOver = 0,
            .mosaic = FALSE
        };

        Bg_InitFromTemplate(battleBag->background, BG_LAYER_SUB_0, &background, BG_TYPE_STATIC);
        Bg_ClearTilemap(battleBag->background, BG_LAYER_SUB_0);
    }

    Bg_ClearTilesRange(BG_LAYER_SUB_1, PALETTE_SIZE_BYTES, 0, battleBag->context->heapID);
    Bg_ClearTilesRange(BG_LAYER_SUB_0, PALETTE_SIZE_BYTES, 0, battleBag->context->heapID);
    Bg_ScheduleTilemapTransfer(battleBag->background, BG_LAYER_SUB_1);
    Bg_ScheduleTilemapTransfer(battleBag->background, BG_LAYER_SUB_0);
}

void CleanupBackground(BgConfig *background);

void LoadGraphicsData(BattleBag *battleBag);

void InitializeMessageLoader(BattleBag *battleBagTask);

void CleanupMessageLoader(BattleBag *battleBag);

void SetupBackgroundScroll(BattleBag *battleBag, enum BattleBagScreen screen);

void SetupBackgroundTilemap(BattleBag *battleBag, enum BattleBagScreen screen);

void ChangeBattleBagScreen(BattleBag *battleBag, u8 screen);

int CheckTouchRectIsPressed(BattleBag *battleBag, const TouchScreenRect *rect);

int BattleBagTask_GetSelectedPartySlot(BattleBag *battleBag);

void UseBagItem(BattleSystem *battleSys, u16 item, u16 category, enum HeapID heapID);
