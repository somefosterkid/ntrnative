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

void BoxCompareGraphics_Free(BoxCompareGraphics *compareGraphics)
{
    if (compareGraphics != NULL) {
        Heap_Free(compareGraphics->slot0HighlightScreenBuffer);
        Heap_Free(compareGraphics->slot1HighlightScreenBuffer);
        MessageLoader_Free(compareGraphics->moveNamesLoader);
        BoxCompareGraphics_DeleteSprites(compareGraphics);
        BoxCompareGraphics_RemoveWindows(compareGraphics);
        String_Free(compareGraphics->boxDisplayText);
        Heap_Free(compareGraphics);
    }
}

void BoxCompareGraphics_LoadGraphics(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_UpdateSlotTabs(BoxCompareGraphics *compareGraphics, BOOL isSwitching);

void BoxCompareGraphics_RefreshSelectedSlot(BoxCompareGraphics *compareGraphics);

BOOL BoxCompareGraphics_ReturnTrue(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_StartPageChange(BoxCompareGraphics *compareGraphics);

BOOL BoxCompareGraphics_IsPageChangeDone(BoxCompareGraphics *compareGraphics);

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
