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

void BattleBagTask_Tick(SysTask *task, void *taskParam);
u8 BattleBagTask_Initialize(BattleBag *battleBag);
u8 BattleBagTask_MenuScreen(BattleBag *battleBag);
u8 BattleBagTask_PocketMenuScreen(BattleBag *battleBag);
u8 BattleBagTask_UseItemScreen(BattleBag *battleBag);
u8 BattleBagTask_SetupMenuScreen(BattleBag *battleBag);
u8 BattleBagTask_SetupPocketMenuScreen(BattleBag *battleBag);
u8 BattleBagTask_SetupUseItemScreen(BattleBag *battleBag);
u8 BattleBagTask_ChangePocketPage(BattleBag *battleBag);
u8 BattleBagTask_ClearErrorMessage(BattleBag *battleBag);
u8 BattleBagTask_AwaitingTextFinish(BattleBag *battleBag);
u8 BattleBagTask_AwaitingInput(BattleBag *battleBag);
u8 BattleBagTask_ScreenTransition(BattleBag *battleBag);
u8 BattleBagTask_CatchTutorial(BattleBag *battleBag);
u8 BattleBagTask_Exit(BattleBag *battleBag);
BOOL BattleBagTask_FinishTask(SysTask *task, BattleBag *battleBag);
void InitializeBackground(BattleBag *battleBag);
void CleanupBackground(BgConfig *background);
void LoadGraphicsData(BattleBag *battleBag);
void InitializeMessageLoader(BattleBag *battleBag);
void CleanupMessageLoader(BattleBag *battleBag);
u8 TryUseItem(BattleBag *battleBag);
void SetupBackgroundScroll(BattleBag *battleBag, enum BattleBagScreen screen);
void ChangeBattleBagScreen(BattleBag *battleBag, u8 screen);
int CheckTouchRectIsPressed(BattleBag *battleBag, const TouchScreenRect *rect);
void UseBagItem(BattleSystem *battleSys, u16 item, u16 category, enum HeapID heapID);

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

void InitializeBackground(BattleBag *battleBag);

void CleanupBackground(BgConfig *background)
{
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ, FALSE);
    Bg_FreeTilemapBuffer(background, BG_LAYER_SUB_0);
    Bg_FreeTilemapBuffer(background, BG_LAYER_SUB_1);
    Bg_FreeTilemapBuffer(background, BG_LAYER_SUB_2);
}

void LoadGraphicsData(BattleBag *battleBag);

void InitializeMessageLoader(BattleBag *battleBagTask);

void CleanupMessageLoader(BattleBag *battleBag);

void SetupBackgroundScroll(BattleBag *battleBag, enum BattleBagScreen screen);

void SetupBackgroundTilemap(BattleBag *battleBag, enum BattleBagScreen screen);

void ChangeBattleBagScreen(BattleBag *battleBag, u8 screen);

int CheckTouchRectIsPressed(BattleBag *battleBag, const TouchScreenRect *rect);

int BattleBagTask_GetSelectedPartySlot(BattleBag *battleBag);

void UseBagItem(BattleSystem *battleSys, u16 item, u16 category, enum HeapID heapID);
