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

void BoxCompareGraphics_ClearLabels(BoxCompareGraphics *compareGraphics)
{
    Window *window = &compareGraphics->windows[COMPARE_WINDOW_LABELS];

    Window_FillTilemap(window, 0);
    Window_LoadTiles(window);
}

void BoxCompareGraphics_DrawBattleStats(BoxCompareGraphics *compareGraphics, int compareMonSlot)
{
    Window *window;
    const PCCompareMon *compareMon;
    BOOL isMonUnderCursor, isSelectedSlot, hasMon;

    window = &compareGraphics->windows[COMPARE_WINDOW_SLOT_0_STATS + compareMonSlot];
    compareMon = BoxApp_GetCompareMonFrom(compareGraphics->boxApp, compareMonSlot);
    isMonUnderCursor = BoxApp_IsMonUnderCursor(compareGraphics->boxApp);
    isSelectedSlot = BoxApp_GetCompareMonSlot(compareGraphics->boxApp) == compareMonSlot;
    hasMon = BoxApp_CompareSlotHasMon(compareGraphics->boxApp, compareMonSlot);

    Window_FillTilemap(window, 0);

    if ((isMonUnderCursor == TRUE && isSelectedSlot == TRUE) || (isSelectedSlot == FALSE && hasMon == TRUE)) {
        if (compareMon->isEgg == FALSE) {
            // stats points at the position of the level field in PCCompareMon and the fields after level (the six stats) can be cycled through, this relies on struct layout.
            const u16 *stats = &compareMon->level;

            Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, compareMon->nature, GetCenteredTextX(window, 0, compareMon->nature), 0, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_COMPARE, NULL);

            for (int i = 0; i < COMPARE_NUM_LEVEL_AND_STATS; i++) {
                String_FormatInt(compareGraphics->boxDisplayText, stats[i], 3, PADDING_MODE_NONE, CHARSET_MODE_EN);
                Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, compareGraphics->boxDisplayText, GetCenteredTextX(window, 0, compareGraphics->boxDisplayText), (1 + i) * 16, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_COMPARE, NULL);
            }
        } else {
            MessageLoader_GetString(compareGraphics->boxMessagesLoader, BoxText_QuestionMarks, compareGraphics->boxDisplayText);

            for (int i = 0; i < COMPARE_NUM_STATS_ROWS; i++) {
                Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, compareGraphics->boxDisplayText, GetCenteredTextX(window, 0, compareGraphics->boxDisplayText), i * 16, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_COMPARE, NULL);
            }
        }
    }

    Window_LoadTiles(window);
}

void BoxCompareGraphics_DrawMoves(BoxCompareGraphics *compareGraphics, int compareMonSlot)
{
    Window *window;
    const PCCompareMon *compareMon;
    BOOL isMonUnderCursor, isSelectedSlot, hasMon;

    window = &compareGraphics->windows[COMPARE_WINDOW_SLOT_0_MOVES + compareMonSlot];
    compareMon = BoxApp_GetCompareMonFrom(compareGraphics->boxApp, compareMonSlot);
    isMonUnderCursor = BoxApp_IsMonUnderCursor(compareGraphics->boxApp);
    isSelectedSlot = BoxApp_GetCompareMonSlot(compareGraphics->boxApp) == compareMonSlot;
    hasMon = BoxApp_CompareSlotHasMon(compareGraphics->boxApp, compareMonSlot);

    Window_FillTilemap(window, 0);

    if ((isMonUnderCursor == TRUE && isSelectedSlot == TRUE) || (isSelectedSlot == FALSE && hasMon == TRUE)) {
        int i;

        if (compareMon->isEgg == FALSE) {
            for (i = 0; i < LEARNED_MOVES_MAX; i++) {
                if (compareMon->moves[i]) {
                    MessageLoader_GetString(compareGraphics->moveNamesLoader, compareMon->moves[i], compareGraphics->boxDisplayText);
                    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, compareGraphics->boxDisplayText, GetCenteredTextX(window, 0, compareGraphics->boxDisplayText), 4 + 24 * i, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_COMPARE, NULL);
                }
            }
        } else {
            MessageLoader_GetString(compareGraphics->boxMessagesLoader, BoxText_QuestionMarks, compareGraphics->boxDisplayText);

            for (i = 0; i < LEARNED_MOVES_MAX; i++) {
                Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, compareGraphics->boxDisplayText, GetCenteredTextX(window, 0, compareGraphics->boxDisplayText), 4 + 24 * i, TEXT_SPEED_NO_TRANSFER, BOX_TEXT_COLOR_COMPARE, NULL);
            }
        }
    }

    Window_LoadTiles(window);
}

void BoxCompareGraphics_CreateSprites(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_CreateMonIconSprites(BoxCompareGraphics *compareGraphics, u32 vramOffset);

void BoxCompareGraphics_DeleteSprites(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_UpdateMonIcon(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawMonName(BoxCompareGraphics *compareGraphics, int compareMonSlot);

void BoxCompareGraphics_CompareButtonTask(SysTask *unused, void *param);
