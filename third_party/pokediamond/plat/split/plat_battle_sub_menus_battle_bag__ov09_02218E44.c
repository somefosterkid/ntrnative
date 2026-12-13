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

u8 BattleBagTask_SetupMenuScreen(BattleBag *battleBag)
{
    ChangeBattleBagScreen(battleBag, BATTLE_BAG_SCREEN_MENU);
    return TASK_STATE_MENU_SCREEN;
}

u8 BattleBagTask_SetupPocketMenuScreen(BattleBag *battleBag)
{
    ChangeBattleBagScreen(battleBag, BATTLE_BAG_SCREEN_POCKET_MENU);
    return TASK_STATE_POCKET_MENU_SCREEN;
}

u8 BattleBagTask_SetupUseItemScreen(BattleBag *battleBag)
{
    ChangeBattleBagScreen(battleBag, BATTLE_BAG_SCREEN_USE_ITEM);
    return TASK_STATE_USE_ITEM_SCREEN;
}

u8 BattleBagTask_ClearErrorMessage(BattleBag *battleBag)
{
    Window_EraseMessageBox(&battleBag->messageBoxWindow, FALSE);
    return TASK_STATE_USE_ITEM_SCREEN;
}

u8 BattleBagTask_AwaitingTextFinish(BattleBag *battleBag)
{
    if (Text_IsPrinterActive(battleBag->textPrinterID) == FALSE) {
        return TASK_STATE_AWAITING_INPUT;
    }

    return TASK_STATE_AWAITING_TEXT_FINISH;
}

u8 BattleBagTask_AwaitingInput(BattleBag *battleBag)
{
    if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B) || TouchScreen_Tapped() == TRUE) {
        return battleBag->queuedState;
    }

    return TASK_STATE_AWAITING_INPUT;
}

u8 BattleBagTask_ScreenTransition(BattleBag *battleBag)
{
    if (battleBag->pressedButtonState == BATTLE_SUB_MENU_BUTTON_STATE_PRESSED) {
        return battleBag->queuedState;
    }

    return TASK_STATE_SCREEN_TRANSITION;
}

u8 BattleBagTask_Exit(BattleBag *battleBag)
{
    PaletteData_StartFade(battleBag->palette, PLTTBUF_SUB_BG_F | PLTTBUF_SUB_OBJ_F, 0xffff, -8, 0, 16, 0);
    return TASK_STATE_FINISH_TASK;
}

BOOL BattleBagTask_FinishTask(SysTask *task, BattleBag *battleBag)
{
    if (PaletteData_GetSelectedBuffersMask(battleBag->palette) != 0) {
        return FALSE;
    }

    BattleBagSprites_CleanupSprites(battleBag);
    BattleBagText_ClearWindows(battleBag);
    CleanupMessageLoader(battleBag);
    CleanupBackground(battleBag->background);

    battleBag->context->isCursorEnabled = IsBattleSubMenuCursorVisible(battleBag->cursor);

    DeleteBattleSubMenuCursor(battleBag->cursor);
    Font_Free(FONT_SUBSCREEN);

    if (battleBag->context->selectedBattleBagItem != ITEM_NONE) {
        BagCursor *cursor = BattleSystem_GetBagCursor(battleBag->context->battleSys);

        for (u8 i = 0; i < BATTLE_POCKET_MAX; i++) {
            BagCursor_SetBattleCategoryPosition(cursor, i, battleBag->context->pocketCurrentPagePositions[i], battleBag->context->pocketCurrentPages[i]);
        }

        BagCursor_SetBattleCurrentCategory(cursor, battleBag->currentBattlePocket);
    }

    battleBag->context->battleBagExited = TRUE;
    SysTask_FinishAndFreeParam(task);

    return TRUE;
}

u8 BattleBagTask_CatchTutorial(BattleBag *battleBag)
{
    if (PaletteData_GetSelectedBuffersMask(battleBag->palette) != 0) {
        return TASK_STATE_CATCH_TUTORIAL;
    }

    switch (battleBag->catchTutorialState) {
    case CATCH_TUTORIAL_STATE_MENU_SCREEN:
        if (Indicator_GetHasDropped(battleBag->catchTutorialCursor) == TRUE) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            battleBag->currentBattlePocket = BATTLE_POCKET_INDEX_POKE_BALLS;
            battleBag->queuedState = TASK_STATE_CATCH_TUTORIAL;
            BattleBagButtons_PressButton(battleBag, BATTLE_BAG_MENU_SCREEN_BUTTON_POKE_BALLS_POCKET, 0);
            battleBag->catchTutorialTickCount = 0;
            battleBag->catchTutorialState++;
            return TASK_STATE_SCREEN_TRANSITION;
        } else {
            battleBag->catchTutorialTickCount++;
        }
        break;
    case CATCH_TUTORIAL_STATE_SETUP_POCKET_MENU_SCREEN:
        BattleBagTask_SetupPocketMenuScreen(battleBag);
        battleBag->catchTutorialState++;
        break;
    case CATCH_TUTORIAL_STATE_POCKET_MENU_SCREEN:
        if (Indicator_GetHasDropped(battleBag->catchTutorialCursor) == TRUE) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            battleBag->context->pocketCurrentPagePositions[battleBag->currentBattlePocket] = 0;
            battleBag->queuedState = TASK_STATE_CATCH_TUTORIAL;
            BattleBagButtons_PressButton(battleBag, BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_1, 0);
            battleBag->catchTutorialTickCount = 0;
            battleBag->catchTutorialState++;
            return TASK_STATE_SCREEN_TRANSITION;
        } else {
            battleBag->catchTutorialTickCount++;
        }
        break;
    case CATCH_TUTORIAL_STATE_SETUP_USE_ITEM_SCREEN:
        BattleBagTask_SetupUseItemScreen(battleBag);
        battleBag->catchTutorialState++;
        break;
    case CATCH_TUTORIAL_STATE_USE_ITEM_SCREEN:
        if (Indicator_GetHasDropped(battleBag->catchTutorialCursor) == TRUE) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            battleBag->context->selectedBattleBagItem = BattleBag_GetItem(battleBag, battleBag->context->pocketCurrentPagePositions[battleBag->currentBattlePocket]);
            battleBag->context->selectedBattleBagPocket = battleBag->currentBattlePocket;
            BattleBagButtons_PressButton(battleBag, BATTLE_BAG_USE_ITEM_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_USE_ITEM_SCREEN_BUTTON_USE, 0);
            return TryUseItem(battleBag);
        } else {
            battleBag->catchTutorialTickCount++;
        }
        break;
    }

    return TASK_STATE_CATCH_TUTORIAL;
}

void InitializeBackground(BattleBag *battleBag);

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
