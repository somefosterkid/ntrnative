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
static void BoxCompareGraphics_InitWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_RemoveWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_DrawPage(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_ClearPage(BoxCompareGraphics *compareGraphics, int compareMode);
static void BoxCompareGraphics_CreateBattleStatsWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_RemoveBattleStatsWindows(BoxCompareGraphics *compareGraphics);
void BoxCompareGraphics_DrawContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
void BoxCompareGraphics_HideContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot);
static void BoxCompareGraphics_CreateMovesWindows(BoxCompareGraphics *compareGraphics);
static void BoxCompareGraphics_RemoveMovesWindows(BoxCompareGraphics *compareGraphics);
static inline u32 GetCenteredTextX(Window *window, u32 font, const String *string);
static void BoxCompareGraphics_DrawLabels(BoxCompareGraphics *compareGraphics);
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

void BoxCompareGraphics_InitWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_RemoveWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawPage(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_ClearPage(BoxCompareGraphics *compareGraphics, int compareMode);

void BoxCompareGraphics_CreateBattleStatsWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_RemoveBattleStatsWindows(BoxCompareGraphics *compareGraphics);

void BoxCompareGraphics_DrawContestStats(BoxCompareGraphics *compareGraphics, int compareMonSlot)
{
#define AXIS_START_X(cornerX) ((CONTEST_CHART_CENTER_X << FX32_SHIFT) + (((((cornerX) - CONTEST_CHART_CENTER_X) << FX32_SHIFT) * 10) / 100))
#define AXIS_START_Y(cornerY) ((CONTEST_CHART_CENTER_Y << FX32_SHIFT) + (((((cornerY) - CONTEST_CHART_CENTER_Y) << FX32_SHIFT) * 10) / 100))

    static const struct {
        fx32 startX;
        fx32 startY;
        fx32 endX;
        fx32 endY;
    } axes[] = {
        { AXIS_START_X(128), AXIS_START_Y(438), 128 << FX32_SHIFT, 438 << FX32_SHIFT },
        { AXIS_START_X(172), AXIS_START_Y(470), 172 << FX32_SHIFT, 470 << FX32_SHIFT },
        { AXIS_START_X(155), AXIS_START_Y(520), 155 << FX32_SHIFT, 520 << FX32_SHIFT },
        { AXIS_START_X(100), AXIS_START_Y(520), 100 << FX32_SHIFT, 520 << FX32_SHIFT },
        { AXIS_START_X(84), AXIS_START_Y(470), 84 << FX32_SHIFT, 470 << FX32_SHIFT },
    };

    const PCCompareMon *compareMon;
    BOOL isMonUnderCursor, isSelectedSlot, hasMon;

    compareMon = BoxApp_GetCompareMonFrom(compareGraphics->boxApp, compareMonSlot);
    isMonUnderCursor = BoxApp_IsMonUnderCursor(compareGraphics->boxApp);
    isSelectedSlot = BoxApp_GetCompareMonSlot(compareGraphics->boxApp) == compareMonSlot;
    hasMon = BoxApp_CompareSlotHasMon(compareGraphics->boxApp, compareMonSlot);

    if (((isMonUnderCursor == TRUE && isSelectedSlot == TRUE) || (isSelectedSlot == FALSE && hasMon == TRUE)) && compareMon->isEgg == FALSE) {
        int i;
        VecFx32 pos;
        const u16 *contestStat = &compareMon->cool;

        pos.z = 0;

        for (i = 0; i < CONTEST_TYPE_MAX; i++) {
            pos.x = axes[i].startX + (((axes[i].endX - axes[i].startX) / 256) * (int)(*contestStat));
            pos.y = axes[i].startY + (((axes[i].endY - axes[i].startY) / 256) * (int)(*contestStat));
            Sprite_SetPosition(compareGraphics->contestStatSprites[compareMonSlot][i], &pos);
            BoxGraphics_SetSpritePriority(compareGraphics->contestStatSprites[compareMonSlot][i], 0);
            BoxGraphics_SetSpritePriority(compareGraphics->contestStatSprites[compareMonSlot ^ 1][i], 1);
            Sprite_SetDrawFlag(compareGraphics->contestStatSprites[compareMonSlot][i], TRUE);
            contestStat++;
        }
    } else {
        BoxCompareGraphics_HideContestStats(compareGraphics, compareMonSlot);
    }

#undef AXIS_START_X
#undef AXIS_START_Y
}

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
