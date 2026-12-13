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

void BoxCompareGraphics_DrawSlotHighlight(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_ShowPageLayer(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_InitWindows(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_RemoveWindows(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_DrawPage(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_ClearPage(BoxCompareGraphics *compareGraphics, int compareMode);
void BoxCompareGraphics_CreateBattleStatsWindows(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_RemoveBattleStatsWindows(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_DrawContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
void BoxCompareGraphics_HideContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
void BoxCompareGraphics_CreateMovesWindows(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_RemoveMovesWindows(BoxCompareGraphics *compareGraphics);
static inline u32 GetCenteredTextX(Window *window, u32 font, const String *string);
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

BOOL BoxCompareGraphics_Init(BoxCompareGraphics **outCompareGraphics, BoxGraphics *boxGraphics, const BoxApplication *boxApp, BgConfig *bgConfig, SpriteList *spriteList, MessageLoader *msgLoader);

void BoxCompareGraphics_Free(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_LoadGraphics(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_UpdateSlotTabs(BoxCompareGraphics *compareGraphics, BOOL isSwitching)
{
    if (compareGraphics != NULL) {
        int slot = BoxApp_GetCompareMonSlot(compareGraphics->boxApp);

        if (isSwitching) {
            Sprite_SetAnim(compareGraphics->slotTabSprites[slot ^ 1], 2);
            Sprite_SetAnim(compareGraphics->slotTabSprites[slot], 0);
        } else {
            Sprite_SetAnim(compareGraphics->slotTabSprites[slot ^ 1], 1);
            Sprite_SetAnim(compareGraphics->slotTabSprites[slot], 0);
        }

        BoxCompareGraphics_DrawSlotHighlight(compareGraphics);
    }
}

void BoxCompareGraphics_RefreshSelectedSlot(BoxCompareGraphics *compareGraphics)
{
    BoxCompareGraphics_UpdateMonIcon(compareGraphics);

    if (compareGraphics != NULL) {
        int compareMonSlot = BoxApp_GetCompareMonSlot(compareGraphics->boxApp);

        BoxCompareGraphics_DrawMonName(compareGraphics, compareMonSlot);

        switch (BoxApp_GetCompareMode(compareGraphics->boxApp)) {
        case COMPARE_BATTLE_STATS:
            BoxCompareGraphics_DrawBattleStats(compareGraphics, compareMonSlot);
            break;
        case COMPARE_CONTEST_STATS:
            BoxCompareGraphics_DrawContestStats(compareGraphics, compareMonSlot);
            break;
        case COMPARE_MOVES:
            BoxCompareGraphics_DrawMoves(compareGraphics, compareMonSlot);
            break;
        }
    }
}

BOOL BoxCompareGraphics_ReturnTrue(BoxCompareGraphics *compareGraphics)
{
    return TRUE;
}

void BoxCompareGraphics_StartPageChange(BoxCompareGraphics *compareGraphics)
{
    if (compareGraphics != NULL) {
        compareGraphics->modeTransitionState = COMPARE_PAGE_CHANGE_STATE_SHOW_LAYER;
        BoxCompareGraphics_ClearPage(compareGraphics, compareGraphics->shownCompareMode);
        Bg_CopyTilemapBufferToVRAM(compareGraphics->bgConfig, BG_LAYER_SUB_0);
    }
}

BOOL BoxCompareGraphics_IsPageChangeDone(BoxCompareGraphics *compareGraphics)
{
    if (compareGraphics != NULL) {
        switch (compareGraphics->modeTransitionState) {
        case COMPARE_PAGE_CHANGE_STATE_SHOW_LAYER:
            BoxCompareGraphics_ShowPageLayer(compareGraphics);
            compareGraphics->modeTransitionState++;
            break;
        case COMPARE_PAGE_CHANGE_STATE_DRAW_PAGE:
            BoxCompareGraphics_DrawLabels(compareGraphics);
            BoxCompareGraphics_DrawPage(compareGraphics);
            Bg_CopyTilemapBufferToVRAM(compareGraphics->bgConfig, BG_LAYER_SUB_0);
            compareGraphics->modeTransitionState++;
            break;
        case COMPARE_PAGE_CHANGE_STATE_DONE:
            return TRUE;
        }
        return FALSE;
    } else {
        return TRUE;
    }
}

void BoxCompareGraphics_DrawSlotHighlight(BoxCompareGraphics *compareGraphics)
{
    NNSG2dScreenData *screenData = (BoxApp_GetCompareMonSlot(compareGraphics->boxApp) == 0) ? compareGraphics->slot0HighlightScreenData : compareGraphics->slot1HighlightScreenData;

    Bg_CopyToTilemapRect(compareGraphics->bgConfig, BG_LAYER_MAIN_2, 0, 0, 6, 32, screenData->rawData, 0, 0, 32, 32);
    Bg_CopyToTilemapRect(compareGraphics->bgConfig, BG_LAYER_MAIN_2, 26, 0, 6, 32, screenData->rawData, 26, 0, 32, 32);
    Bg_CopyTilemapBufferToVRAM(compareGraphics->bgConfig, BG_LAYER_MAIN_2);
}

void BoxCompareGraphics_ShowPageLayer(BoxCompareGraphics *compareGraphics)
{
    switch (BoxApp_GetCompareMode(compareGraphics->boxApp)) {
    case COMPARE_BATTLE_STATS:
        Bg_ToggleLayer(BG_LAYER_SUB_1, TRUE);
        Bg_ToggleLayer(BG_LAYER_SUB_2, FALSE);
        Bg_ToggleLayer(BG_LAYER_SUB_3, FALSE);
        break;
    case COMPARE_CONTEST_STATS:
        Bg_ToggleLayer(BG_LAYER_SUB_2, TRUE);
        Bg_ToggleLayer(BG_LAYER_SUB_1, FALSE);
        Bg_ToggleLayer(BG_LAYER_SUB_3, FALSE);
        break;
    case COMPARE_MOVES:
        Bg_ToggleLayer(BG_LAYER_SUB_3, TRUE);
        Bg_ToggleLayer(BG_LAYER_SUB_1, FALSE);
        Bg_ToggleLayer(BG_LAYER_SUB_2, FALSE);
        break;
    }
}

void BoxCompareGraphics_InitWindows(BoxCompareGraphics *compareGraphics);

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
