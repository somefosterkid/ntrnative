#include "yes_no_touch_menu.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "constants/narc.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"

#include "res/graphics/yes_no_touch_menu/yes_no_touch_menu.naix"

// this file uses these instead of 0 and 1 for some reason
#define SCREEN_MAIN 0
#define SCREEN_SUB  4

#define BUTTON_STATE_INIT 8

#define BUTTON_WIDTH  6
#define BUTTON_HEIGHT 4

typedef struct YesNoButtonTemplate {
    BgConfig *bgConfig;
    enum BgLayer bgLayer;
    enum NarcID narcID;
    u32 screenDataNarcIndices[BUTTON_FRAME_COUNT];
    u32 baseTile;
    u32 palette;
    const fx32 *frameThresholds;
    u32 frameCount;
    u8 tilemapLeft;
    u8 tilemapTop;
} YesNoButtonTemplate;

typedef struct LoadCharContext {
    BgConfig *bgConfig;
    NNSG2dCharacterData *charData;
    void *ncgrBuffer;
    enum BgLayer bgLayer;
    int baseTile;
} LoadCharContext;

typedef struct LoadPlttContext {
    NNSG2dPaletteData *paletteData;
    void *nclrBuffer;
    int screen;
    int offset;
    int size;
} LoadPlttContext;

void YesNoTouchMenu_Init(YesNoTouchMenu *menu, enum HeapID heapID);
void YesNoTouchMenu_LoadChar(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params);
void YesNoTouchMenu_LoadPltt(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params);
void YesNoTouchMenu_InitButtons(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params);
void YesNoTouchMenu_InitButtonHitTable(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params);
void YesNoTouchMenu_ButtonPressedCallback(u32 buttonIndex, enum TouchScreenButtonState buttonState, void *data);
void YesNoTouchMenu_InitButtonSprite(YesNoButtonSprite *sprite, const YesNoButtonTemplate *template, enum HeapID heapID);
BOOL YesNoTouchMenu_AnimateButton(YesNoButtonSprite *sprite);
void YesNoTouchMenu_ClearButton(YesNoButtonSprite *sprite);
void YesNoTouchMenu_DrawCurrentButtonAnimFrame(YesNoButtonSprite *sprite);
void YesNoTouchMenu_InitButtonAnimation(YesNoButtonAnimData *animData, const fx32 *frameThresholds, u32 frameCount);
void YesNoTouchMenu_ProgressButtonAnimation(YesNoButtonAnimData *animData, fx32 progress);
u32 YesNoTouchMenu_GetButtonAnimFrame(const YesNoButtonAnimData *animData);
void YesNoTouchMenu_QueueLoadCharTask(enum NarcID narcID, u32 narcMemberIdx, BgConfig *bgConfig, enum BgLayer bgLayer, u32 baseTile, enum HeapID heapID);
void YesNoTouchMenu_QueueLoadPlttTask(enum NarcID narcID, u32 narcMemberIdx, int screen, u32 offset, u32 size, enum HeapID heapID);
void YesNoTouchMenu_LoadCharTask(SysTask *sysTask, void *data);
void YesNoTouchMenu_LoadPlttTask(SysTask *sysTask, void *data);
void YesNoTouchMenu_DrawButton(BgConfig *bgConfig, enum BgLayer bgLayer, const NNSG2dScreenData *screenData, int tilemapLeft, int tilemapTop);
void YesNoTouchMenu_WriteTilesToScreenData(const NNSG2dScreenData *screenData, int baseTile);
void YesNoTouchMenu_ApplyPaletteToTiles(const NNSG2dScreenData *screenData, int palette);

YesNoTouchMenu *YesNoTouchMenu_New(enum HeapID heapID)
{
    YesNoTouchMenu *menu = Heap_Alloc(heapID, sizeof(YesNoTouchMenu));
    YesNoTouchMenu_Init(menu, heapID);

    return menu;
}

void YesNoTouchMenu_Free(YesNoTouchMenu *menu)
{
    if (menu->paramsApplied == TRUE) {
        YesNoTouchMenu_Reset(menu);
    }

    Heap_Free(menu);
}

void YesNoTouchMenu_InitWithParams(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params)
{
    menu->bgConfig = params->bgConfig;
    menu->bgLayer = params->bgLayer;
    menu->tilemapLeft = params->tilemapLeft;
    menu->tilemapTop = params->tilemapTop;

    YesNoTouchMenu_LoadChar(menu, params);
    YesNoTouchMenu_LoadPltt(menu, params);
    YesNoTouchMenu_InitButtons(menu, params);
    YesNoTouchMenu_InitButtonHitTable(menu, params);

    menu->paramsApplied = TRUE;
    menu->buttonState = BUTTON_STATE_INIT;
}

u32 YesNoTouchMenu_ProcessInputInstant(YesNoTouchMenu *menu)
{
    menu->buttonState = BUTTON_STATE_INIT;

    u32 input = YesNoTouchMenu_ProcessInput(menu);

    if (input == YES_NO_TOUCH_MENU_NOTHING_CHOSEN && menu->buttonState == TOUCH_BUTTON_PRESSED) {
        return menu->pressedButton == BUTTON_YES ? YES_NO_TOUCH_MENU_YES_INSTANT : YES_NO_TOUCH_MENU_NO_INSTANT;
    }

    return input;
}

u32 YesNoTouchMenu_ProcessInput(YesNoTouchMenu *menu)
{
    GF_ASSERT(menu->paramsApplied == TRUE);

    if (menu->pressedButton == BUTTON_NONE) {
        TouchScreenActions_HandleAction(menu->buttonAction);
    }

    BOOL pressAnimDone = FALSE;

    if (menu->pressedButton != BUTTON_NONE) {
        pressAnimDone = YesNoTouchMenu_AnimateButton(&menu->buttonSprites[menu->pressedButton]);
    }

    if (pressAnimDone == TRUE) {
        return menu->pressedButton == BUTTON_YES ? YES_NO_TOUCH_MENU_YES : YES_NO_TOUCH_MENU_NO;
    }

    return YES_NO_TOUCH_MENU_NOTHING_CHOSEN;
}

void YesNoTouchMenu_Reset(YesNoTouchMenu *menu)
{
    TouchScreenActions_Free(menu->buttonAction);

    for (int i = 0; i < BUTTON_COUNT; i++) {
        YesNoTouchMenu_ClearButton(&menu->buttonSprites[i]);
    }

    YesNoTouchMenu_Init(menu, menu->heapID);
}

void YesNoTouchMenu_Init(YesNoTouchMenu *menu, enum HeapID heapID)
{
    memset(menu, 0, sizeof(YesNoTouchMenu));

    menu->paramsApplied = FALSE;
    menu->heapID = heapID;
    menu->pressedButton = BUTTON_NONE;
    menu->buttonState = BUTTON_STATE_INIT;
}

void YesNoTouchMenu_LoadChar(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params)
{
    YesNoTouchMenu_QueueLoadCharTask(NARC_INDEX_GRAPHIC__TOUCH_SUBWINDOW, yes_no_button_tiles_NCGR_lz, menu->bgConfig, menu->bgLayer, params->baseTile, menu->heapID);
}

void YesNoTouchMenu_LoadPltt(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params)
{
    u32 screen = menu->bgLayer < BG_LAYER_SUB_0 ? SCREEN_MAIN : SCREEN_SUB;

    YesNoTouchMenu_QueueLoadPlttTask(NARC_INDEX_GRAPHIC__TOUCH_SUBWINDOW, yes_no_button_tiles_NCLR, screen, PLTT_OFFSET(params->palette), BUTTON_COUNT * PALETTE_SIZE_BYTES, menu->heapID);
}

void YesNoTouchMenu_InitButtons(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params);

void YesNoTouchMenu_InitButtonHitTable(YesNoTouchMenu *menu, const YesNoTouchMenuParams *unused);

void YesNoTouchMenu_ButtonPressedCallback(u32 buttonIndex, enum TouchScreenButtonState buttonState, void *data);

void YesNoTouchMenu_InitButtonSprite(YesNoButtonSprite *sprite, const YesNoButtonTemplate *template, enum HeapID heapID);

// returns true when animation reaches final frame
BOOL YesNoTouchMenu_AnimateButton(YesNoButtonSprite *sprite);

void YesNoTouchMenu_ClearButton(YesNoButtonSprite *sprite);

void YesNoTouchMenu_DrawCurrentButtonAnimFrame(YesNoButtonSprite *sprite);

void YesNoTouchMenu_InitButtonAnimation(YesNoButtonAnimData *animData, const fx32 *frameThresholds, u32 frameCount);

void YesNoTouchMenu_ProgressButtonAnimation(YesNoButtonAnimData *animData, fx32 progress);

u32 YesNoTouchMenu_GetButtonAnimFrame(const YesNoButtonAnimData *animData);

void YesNoTouchMenu_QueueLoadCharTask(enum NarcID narcID, u32 narcMemberIdx, BgConfig *bgConfig, enum BgLayer bgLayer, u32 baseTile, enum HeapID heapID);

void YesNoTouchMenu_QueueLoadPlttTask(enum NarcID narcID, u32 narcMemberIdx, int screen, u32 offset, u32 size, enum HeapID heapID);

void YesNoTouchMenu_LoadCharTask(SysTask *sysTask, void *data);

void YesNoTouchMenu_LoadPlttTask(SysTask *sysTask, void *data);

void YesNoTouchMenu_DrawButton(BgConfig *bgConfig, enum BgLayer bgLayer, const NNSG2dScreenData *screenData, int tilemapLeft, int tilemapTop);

void YesNoTouchMenu_WriteTilesToScreenData(const NNSG2dScreenData *screenData, int baseTile);

void YesNoTouchMenu_ApplyPaletteToTiles(const NNSG2dScreenData *screenData, int palette);
