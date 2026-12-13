#include "applications/pc_boxes/compare_graphics.h"

#include <nitro.h>
#include <string.h>

#include "generated/pokemon_contest_types.h"

#include "applications/pc_boxes/application_manager.h"
#include "applications/pc_boxes/defs.h"
#include "applications/pc_boxes/graphics.h"
#include "applications/pc_boxes/icon_helper.h"

#include "bg_window.h"
#include "coordinates.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "inlines.h"
#include "message.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sprite.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/text/bank/box_messages.h"

static void BoxCompareGraphics_DrawSlotHighlight(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_ShowPageLayer(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_InitWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_RemoveWindows(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_DrawPage(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_ClearPage(BoxCompareGraphics *compareGraphics, int compareMode);
static void BoxCompareGraphics_CreateBattleStatsWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_RemoveBattleStatsWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_DrawContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
static void BoxCompareGraphics_HideContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
static void BoxCompareGraphics_CreateMovesWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_RemoveMovesWindows(BoxCompareGraphics *compareGraphics);
static inline u32 GetCenteredTextX(Window *window, u32 font, const String *string);
void BoxCompareGraphics_DrawLabels(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_ClearLabels(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_DrawBattleStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
static void BoxCompareGraphics_DrawMoves(BoxCompareGraphics *compareGraphics, int compareMonSlot);
static void BoxCompareGraphics_CreateSprites(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_CreateMonIconSprites(BoxCompareGraphics *compareGraphics, u32 vramOffset);
static void BoxCompareGraphics_DeleteSprites(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_UpdateMonIcon(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_DrawMonName(BoxCompareGraphics *compareGraphics, int compareMonSlot);
static void BoxCompareGraphics_CompareButtonTask(SysTask *unused, void *param);

BOOL BoxCompareGraphics_Init(BoxCompareGraphics **outCompareGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList, MessageLoader *msgLoader);

void BoxCompareGraphics_Free(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_LoadGraphics(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_UpdateSlotTabs(BoxCompareGraphics *compareGraphics, BOOL isSwitching);

void BoxCompareGraphics_RefreshSelectedSlot(BoxCompareGraphics *compareGraphics);

BOOL BoxCompareGraphics_ReturnTrue(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_StartPageChange(BoxCompareGraphics *compareGraphics);

BOOL BoxCompareGraphics_IsPageChangeDone(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawSlotHighlight(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_ShowPageLayer(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_InitWindows(BoxCompareGraphics *compareGraphics)
{
    static const WindowTemplate windowTemplate[] = {
        [COMPARE_WINDOW_SLOT_0_NAME] = {
            .bgLayer = BG_LAYER_SUB_0,
            .tilemapLeft = 3,
            .tilemapTop = 1,
            .width = 9,
            .height = 2,
            .palette = 0,
            .baseTile = 1,
        },
        [COMPARE_WINDOW_SLOT_1_NAME] = {
            .bgLayer = BG_LAYER_SUB_0,
            .tilemapLeft = 20,
            .tilemapTop = 1,
            .width = 9,
            .height = 2,
            .palette = 1,
            .baseTile = 19,
        },
        [COMPARE_WINDOW_LABELS] = {
            .bgLayer = BG_LAYER_SUB_0,
            .tilemapLeft = 13,
            .tilemapTop = 4,
            .width = 6,
            .height = 16,
            .palette = 0,
            .baseTile = 37,
        },
    };
    int i;

    for (i = 0; i < COMPARE_WINDOW_COUNT; i++) {
        compareGraphics->windows[i].pixels = NULL;
    }

    for (i = 0; i < NELEMS(windowTemplate); i++) {
        Window_AddFromTemplate(compareGraphics->bgConfig, &compareGraphics->windows[COMPARE_WINDOW_SLOT_0_NAME + i], &windowTemplate[i]);
        Window_PutToTilemap(&compareGraphics->windows[COMPARE_WINDOW_SLOT_0_NAME + i]);
    }

    BoxCompareGraphics_DrawLabels(compareGraphics);
    Window_FillTilemap(&compareGraphics->windows[COMPARE_WINDOW_SLOT_0_NAME], 0);
    Window_FillTilemap(&compareGraphics->windows[COMPARE_WINDOW_SLOT_1_NAME], 0);

    for (i = 0; i < NELEMS(windowTemplate); i++) {
        Window_LoadTiles(&compareGraphics->windows[COMPARE_WINDOW_SLOT_0_NAME + i]);
    }

    BoxCompareGraphics_DrawPage(compareGraphics);
}

void BoxCompareGraphics_RemoveWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawPage(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_ClearPage(BoxCompareGraphics *compareGraphics, int compareMode);

void BoxCompareGraphics_CreateBattleStatsWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_RemoveBattleStatsWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_HideContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_CreateMovesWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_RemoveMovesWindows(BoxCompareGraphics *compareGraphics);

static inline u32 GetCenteredTextX(Window *window, u32 font, const String *string)
{
    return (window->width * TILE_WIDTH_PIXELS - Font_CalcStringWidth(font, string, 0)) / 2;
}

void BoxCompareGraphics_DrawLabels(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_ClearLabels(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawBattleStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_DrawMoves(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_CreateSprites(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_CreateMonIconSprites(BoxCompareGraphics *compareGraphics, u32 vramOffset);

void BoxCompareGraphics_DeleteSprites(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_UpdateMonIcon(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawMonName(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_CompareButtonTask(SysTask *unused, void *param);
