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

YesNoTouchMenu *YesNoTouchMenu_New(enum HeapID heapID);

void YesNoTouchMenu_Free(YesNoTouchMenu *menu);

void YesNoTouchMenu_InitWithParams(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params);

u32 YesNoTouchMenu_ProcessInputInstant(YesNoTouchMenu *menu);

u32 YesNoTouchMenu_ProcessInput(YesNoTouchMenu *menu);

void YesNoTouchMenu_Reset(YesNoTouchMenu *menu);

void YesNoTouchMenu_Init(YesNoTouchMenu *menu, enum HeapID heapID);

void YesNoTouchMenu_LoadChar(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params);

void YesNoTouchMenu_LoadPltt(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params);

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


void YesNoTouchMenu_InitButtons(YesNoTouchMenu *menu, const YesNoTouchMenuParams *params)
{
    int i;

    for (i = 0; i < BUTTON_FRAME_COUNT; i++) {
        menu->frameThresholds[i] = FX32_ONE * (i + 1);
    }

    YesNoButtonTemplate template;
    template.bgConfig = menu->bgConfig;
    template.bgLayer = menu->bgLayer;
    template.narcID = NARC_INDEX_GRAPHIC__TOUCH_SUBWINDOW;
    template.baseTile = params->baseTile;
    template.palette = params->palette;
    template.frameThresholds = menu->frameThresholds;
    template.frameCount = BUTTON_FRAME_COUNT;
    template.tilemapLeft = menu->tilemapLeft;

    for (i = 0; i < BUTTON_COUNT; i++) {
        for (int j = 0; j < BUTTON_FRAME_COUNT; j++) {
            template.screenDataNarcIndices[j] = yes_button_NSCR_lz + (BUTTON_COUNT * j) + i;
        }

        template.tilemapTop = BUTTON_HEIGHT * i + menu->tilemapTop;
        template.palette += i;

        YesNoTouchMenu_InitButtonSprite(&menu->buttonSprites[i], &template, menu->heapID);
    }
}

void YesNoTouchMenu_InitButtonHitTable(YesNoTouchMenu *menu, const YesNoTouchMenuParams *unused)
{
    for (int i = 0; i < BUTTON_COUNT; i++) {
        menu->hitTable[i].rect.top = menu->tilemapTop * TILE_HEIGHT_PIXELS + i * BUTTON_HEIGHT * TILE_HEIGHT_PIXELS;
        menu->hitTable[i].rect.bottom = menu->tilemapTop * TILE_HEIGHT_PIXELS + i * BUTTON_HEIGHT * TILE_HEIGHT_PIXELS + BUTTON_HEIGHT * TILE_HEIGHT_PIXELS;
        menu->hitTable[i].rect.left = menu->tilemapLeft * TILE_WIDTH_PIXELS;
        menu->hitTable[i].rect.right = menu->tilemapLeft * TILE_WIDTH_PIXELS + BUTTON_WIDTH * TILE_WIDTH_PIXELS;
    }

    menu->buttonAction = TouchScreenActions_RegisterHandler(menu->hitTable, BUTTON_COUNT, YesNoTouchMenu_ButtonPressedCallback, menu, menu->heapID);
}

