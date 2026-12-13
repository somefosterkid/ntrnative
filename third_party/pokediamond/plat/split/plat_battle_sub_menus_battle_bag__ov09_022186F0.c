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

void BattleBagTask_Start(BattleBagContext *context)
{
    BattleBag *battleBagTask = SysTask_GetParam(SysTask_StartAndAllocateParam(BattleBagTask_Tick, sizeof(BattleBag), 100, context->heapID));
    memset(battleBagTask, 0, sizeof(BattleBag));

    battleBagTask->context = context;
    battleBagTask->background = BattleSystem_GetBgConfig(context->battleSys);
    battleBagTask->palette = BattleSystem_GetPaletteData(context->battleSys);
    battleBagTask->currentState = TASK_STATE_INITIALIZE;

    BagCursor *cursor = BattleSystem_GetBagCursor(context->battleSys);

    for (u8 i = 0; i < BATTLE_POCKET_MAX; i++) {
        BagCursor_GetBattleCategoryPosition(cursor, i, &battleBagTask->context->pocketCurrentPagePositions[i], &battleBagTask->context->pocketCurrentPages[i]);
    }

    battleBagTask->context->lastUsedItem = BagCursor_GetLastUsedBattleItem(cursor);
    battleBagTask->context->lastUsedItemPocket = BagCursor_GetLastUsedBattleItemCategory(cursor);

    BattleBag_CanUseLastUsedItem(battleBagTask);

    if (BattleSystem_GetBattleType(battleBagTask->context->battleSys) & BATTLE_TYPE_CATCH_TUTORIAL) {
        battleBagTask->context->isInCatchTutorial = TRUE;
    }
}

void BattleBagTask_Tick(SysTask *task, void *taskParam)
{
    BattleBag *battleBag = taskParam;

    switch (battleBag->currentState) {
    case TASK_STATE_INITIALIZE:
        battleBag->currentState = BattleBagTask_Initialize(battleBag);
        break;
    case TASK_STATE_MENU_SCREEN:
        battleBag->currentState = BattleBagTask_MenuScreen(battleBag);
        break;
    case TASK_STATE_POCKET_MENU_SCREEN:
        battleBag->currentState = BattleBagTask_PocketMenuScreen(battleBag);
        break;
    case TASK_STATE_USE_ITEM_SCREEN:
        battleBag->currentState = BattleBagTask_UseItemScreen(battleBag);
        break;
    case TASK_STATE_SETUP_MENU_SCREEN:
        battleBag->currentState = BattleBagTask_SetupMenuScreen(battleBag);
        break;
    case TASK_STATE_SETUP_POCKET_MENU_SCREEN:
        battleBag->currentState = BattleBagTask_SetupPocketMenuScreen(battleBag);
        break;
    case TASK_STATE_SETUP_USE_ITEM_SCREEN:
        battleBag->currentState = BattleBagTask_SetupUseItemScreen(battleBag);
        break;
    case TASK_STATE_CHANGE_POCKET_PAGE:
        battleBag->currentState = BattleBagTask_ChangePocketPage(battleBag);
        break;
    case TASK_STATE_CLEAR_ERROR_MESSAGE:
        battleBag->currentState = BattleBagTask_ClearErrorMessage(battleBag);
        break;
    case TASK_STATE_AWAITING_TEXT_FINISH:
        battleBag->currentState = BattleBagTask_AwaitingTextFinish(battleBag);
        break;
    case TASK_STATE_AWAITING_INPUT:
        battleBag->currentState = BattleBagTask_AwaitingInput(battleBag);
        break;
    case TASK_STATE_SCREEN_TRANSITION:
        battleBag->currentState = BattleBagTask_ScreenTransition(battleBag);
        break;
    case TASK_STATE_CATCH_TUTORIAL:
        battleBag->currentState = BattleBagTask_CatchTutorial(battleBag);
        break;
    case TASK_STATE_EXIT:
        battleBag->currentState = BattleBagTask_Exit(battleBag);
        break;
    case TASK_STATE_FINISH_TASK:
        if (BattleBagTask_FinishTask(task, battleBag) == TRUE) {
            return;
        }
    }

    BattleBagButtons_Tick(battleBag);
    SpriteSystem_DrawSprites(battleBag->spriteManager);
}

u8 BattleBagTask_Initialize(BattleBag *battleBag)
{
    G2S_BlendNone();

    battleBag->cursor = MakeBattleSubMenuCursor(battleBag->context->heapID);

    InitializeBackground(battleBag);
    LoadGraphicsData(battleBag);
    InitializeMessageLoader(battleBag);
    Font_InitManager(FONT_SUBSCREEN, battleBag->context->heapID);

    battleBag->currentBattlePocket = (u8)BagCursor_GetBattleCurrentCategory(BattleSystem_GetBagCursor(battleBag->context->battleSys));

    BattleBag_Init(battleBag);
    BattleBagButtons_InitializeButtons(battleBag, battleBag->currentScreen);

    BattleBagText_InitializeWindows(battleBag);
    BattleBagText_ChangeScreen(battleBag, battleBag->currentScreen);
    BattleBagSprites_InitializeSprites(battleBag);
    BattleBagSprites_SetupScreen(battleBag, battleBag->currentScreen);

    if (battleBag->context->isCursorEnabled != FALSE) {
        SetBattleSubMenuCursorVisibility(battleBag->cursor, TRUE);
    }

    BattleBagSprites_SetupCursor(battleBag, battleBag->currentScreen);
    BattleBagSprites_SetupCatchTutorialCursor(battleBag, battleBag->currentScreen);
    PaletteData_StartFade(battleBag->palette, PLTTBUF_SUB_BG_F | PLTTBUF_SUB_OBJ_F, 0xffff, -8, 16, 0, 0);

    if (battleBag->context->isInCatchTutorial == TRUE) {
        return TASK_STATE_CATCH_TUTORIAL;
    }

    return TASK_STATE_MENU_SCREEN;
}

u8 BattleBagTask_MenuScreen(BattleBag *battleBag)
{
    if (PaletteData_GetSelectedBuffersMask(battleBag->palette) != 0) {
        return TASK_STATE_MENU_SCREEN;
    }

    enum BattleBagMenuScreenButton menuButtonPressed = CheckTouchRectIsPressed(battleBag, sMenuTouchRects);

    if (menuButtonPressed == TOUCHSCREEN_INPUT_NONE) {
        menuButtonPressed = BattleSubMenuCursorTick(battleBag->cursor);

        if (menuButtonPressed == BATTLE_SUB_MENU_CURSOR_BACK_INDEX) {
            menuButtonPressed = BATTLE_BAG_MENU_SCREEN_BUTTON_CANCEL;
        }
    } else {
        BattleBagSprites_DisableCursor(battleBag);
    }

    switch (menuButtonPressed) {
    case BATTLE_BAG_MENU_SCREEN_BUTTON_RECOVER_HP_POCKET:
    case BATTLE_BAG_MENU_SCREEN_BUTTON_RECOVER_STATUS_POCKET:
    case BATTLE_BAG_MENU_SCREEN_BUTTON_POKE_BALLS_POCKET:
    case BATTLE_BAG_MENU_SCREEN_BUTTON_BATTLE_ITEMS_POCKET:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        battleBag->currentBattlePocket = menuButtonPressed;
        battleBag->queuedState = TASK_STATE_SETUP_POCKET_MENU_SCREEN;
        BattleBagButtons_PressButton(battleBag, menuButtonPressed, 0);
        return TASK_STATE_SCREEN_TRANSITION;
    case BATTLE_BAG_MENU_SCREEN_BUTTON_LAST_USED_ITEM:
        if (battleBag->context->lastUsedItem != ITEM_NONE) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            battleBag->currentBattlePocket = battleBag->context->lastUsedItemPocket;
            battleBag->queuedState = TASK_STATE_SETUP_USE_ITEM_SCREEN;
            BattleBag_SetLastUsedPocket(battleBag);
            BattleBagButtons_PressButton(battleBag, BATTLE_BAG_MENU_SCREEN_BUTTON_LAST_USED_ITEM, 0);
            return TASK_STATE_SCREEN_TRANSITION;
        }
        break;
    case BATTLE_BAG_MENU_SCREEN_BUTTON_CANCEL:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        battleBag->context->selectedBattleBagItem = ITEM_NONE;
        battleBag->context->selectedBattleBagPocket = BATTLE_POCKET_INDEX_NONE;
        BattleBagButtons_PressButton(battleBag, BATTLE_BAG_MENU_SCREEN_BUTTON_CANCEL, 0);
        return TASK_STATE_EXIT;
    }

    return TASK_STATE_MENU_SCREEN;
}

u8 BattleBagTask_PocketMenuScreen(BattleBag *battleBag)
{
    enum BattleBagPocketMenuScreenButton pocketMenuScreenButtonPressed = CheckTouchRectIsPressed(battleBag, sPocketMenuTouchRects);

    if (pocketMenuScreenButtonPressed == TOUCHSCREEN_INPUT_NONE) {
        pocketMenuScreenButtonPressed = BattleSubMenuCursorTick(battleBag->cursor);

        if (pocketMenuScreenButtonPressed == BATTLE_SUB_MENU_CURSOR_BACK_INDEX) {
            pocketMenuScreenButtonPressed = BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_CANCEL;
        }
    } else {
        BattleBagSprites_DisableCursor(battleBag);
    }

    switch (pocketMenuScreenButtonPressed) {
    case BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_1:
    case BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_2:
    case BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_3:
    case BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_4:
    case BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_5:
    case BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_ITEM_6:
        if (BattleBag_GetItem(battleBag, pocketMenuScreenButtonPressed) != ITEM_NONE) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            battleBag->context->pocketCurrentPagePositions[battleBag->currentBattlePocket] = pocketMenuScreenButtonPressed;
            battleBag->queuedState = TASK_STATE_SETUP_USE_ITEM_SCREEN;
            BattleBagButtons_PressButton(battleBag, BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + pocketMenuScreenButtonPressed, 0);
            return TASK_STATE_SCREEN_TRANSITION;
        }
        break;
    case BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_PREV_PAGE:
        if (battleBag->numBattlePocketPages[battleBag->currentBattlePocket] != 0) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            battleBag->queuedState = TASK_STATE_CHANGE_POCKET_PAGE;
            battleBag->queuedBattlePocketPageChange = POCKET_PREV_PAGE;
            BattleBagButtons_PressButton(battleBag, BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_PREV_PAGE, 0);
            return TASK_STATE_SCREEN_TRANSITION;
        }
        break;
    case BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_NEXT_PAGE:
        if (battleBag->numBattlePocketPages[battleBag->currentBattlePocket] != 0) {
            Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            battleBag->queuedState = TASK_STATE_CHANGE_POCKET_PAGE;
            battleBag->queuedBattlePocketPageChange = POCKET_NEXT_PAGE;
            BattleBagButtons_PressButton(battleBag, BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_NEXT_PAGE, 0);
            return TASK_STATE_SCREEN_TRANSITION;
        }
        break;
    case BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_CANCEL:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        battleBag->queuedState = TASK_STATE_SETUP_MENU_SCREEN;
        BattleBagButtons_PressButton(battleBag, BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_POCKET_MENU_SCREEN_BUTTON_CANCEL, 0);
        return TASK_STATE_SCREEN_TRANSITION;
    }

    return TASK_STATE_POCKET_MENU_SCREEN;
}

u8 BattleBagTask_ChangePocketPage(BattleBag *battleBag)
{
    s8 currentPage = battleBag->context->pocketCurrentPages[battleBag->currentBattlePocket];

    battleBag->context->pocketCurrentPagePositions[battleBag->currentBattlePocket] = 0;
    currentPage += battleBag->queuedBattlePocketPageChange;

    if (currentPage > battleBag->numBattlePocketPages[battleBag->currentBattlePocket]) {
        battleBag->context->pocketCurrentPages[battleBag->currentBattlePocket] = 0;
    } else if (currentPage < 0) {
        battleBag->context->pocketCurrentPages[battleBag->currentBattlePocket] = battleBag->numBattlePocketPages[battleBag->currentBattlePocket];
    } else {
        battleBag->context->pocketCurrentPages[battleBag->currentBattlePocket] = currentPage;
    }

    BattleBagText_PrintAllPocketItemInfo(battleBag);
    BattleBagText_PrintPocketPageNums(battleBag);
    BattleBagSprites_SetupScreen(battleBag, battleBag->currentScreen);
    BattleBagButtons_InitializeButtons(battleBag, battleBag->currentScreen);

    return TASK_STATE_POCKET_MENU_SCREEN;
}

u8 BattleBagTask_UseItemScreen(BattleBag *battleBag)
{
    enum BattleBagUseItemScreenButton useItemScreenButtonPressed = CheckTouchRectIsPressed(battleBag, sUseItemMenuTouchRects);

    if (useItemScreenButtonPressed == TOUCHSCREEN_INPUT_NONE) {
        useItemScreenButtonPressed = BattleSubMenuCursorTick(battleBag->cursor);

        if (useItemScreenButtonPressed == BATTLE_SUB_MENU_CURSOR_BACK_INDEX) {
            useItemScreenButtonPressed = BATTLE_BAG_USE_ITEM_SCREEN_BUTTON_CANCEL;
        }
    } else {
        BattleBagSprites_DisableCursor(battleBag);
    }

    switch (useItemScreenButtonPressed) {
    case BATTLE_BAG_USE_ITEM_SCREEN_BUTTON_USE:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        battleBag->context->selectedBattleBagItem = BattleBag_GetItem(battleBag, battleBag->context->pocketCurrentPagePositions[battleBag->currentBattlePocket]);
        battleBag->context->selectedBattleBagPocket = battleBag->currentBattlePocket;
        BattleBagButtons_PressButton(battleBag, BATTLE_BAG_USE_ITEM_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_USE_ITEM_SCREEN_BUTTON_USE, 0);
        return TryUseItem(battleBag);
    case BATTLE_BAG_USE_ITEM_SCREEN_BUTTON_CANCEL:
        Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
        battleBag->queuedState = TASK_STATE_SETUP_POCKET_MENU_SCREEN;
        BattleBagButtons_PressButton(battleBag, BATTLE_BAG_USE_ITEM_MENU_SCREEN_BUTTON_OFFSET + BATTLE_BAG_USE_ITEM_SCREEN_BUTTON_CANCEL, 0);
        return TASK_STATE_SCREEN_TRANSITION;
    }

    return TASK_STATE_USE_ITEM_SCREEN;
}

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
