#include "applications/poketch/calendar/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"

#define MARKED_CELL_TILE_IDX   143
#define UNMARKED_CELL_TILE_IDX 131

static void SetupSprites(CalendarGraphics *graphics, const CalendarData *calendar);
static void SetCurrentDayBoxPosition(PoketchAnimation_AnimatedSpriteData *sprite, u32 position);
static void UnloadSprites(CalendarGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_UpdateCalendarCell(SysTask *task, void *taskMan);

void SetMarkedCells(CalendarGraphics *graphics, const CalendarData *calendar);
static void UpdateCalendarCellBackground(BgConfig *bgConfig, u16 tileIdx, u32 calendarCell);
void DrawCalendarNumbers(CalendarGraphics *graphics, const CalendarData *calendar);
static void DrawCurrentMonthNum(BgConfig *bgConfig, u32 month);
static void DrawCalenderCellNum(BgConfig *bgConfig, u32 date, u32 calendarCell);

BOOL PoketchCalendarGraphics_New(CalendarGraphics **dest, const CalendarData *calendar, BgConfig *bgConfig);

void PoketchCalendarGraphics_Free(CalendarGraphics *graphics);

void SetupSprites(CalendarGraphics *graphics, const CalendarData *calendar);

void SetCurrentDayBoxPosition(PoketchAnimation_AnimatedSpriteData *boxSprite, u32 position);

void UnloadSprites(CalendarGraphics *graphics);

extern const PoketchTask sCalendarTasks[4];

void PoketchCalendarGraphics_StartTask(CalendarGraphics *graphics, enum CalendarGraphicsTask taskID);

BOOL PoketchCalendarGraphics_TaskIsNotActive(CalendarGraphics *graphics, enum CalendarGraphicsTask taskID);

BOOL PoketchCalendarGraphics_NoActiveTasks(CalendarGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan)
{
    static const BgTemplate layer2BgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x7000,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 2,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    static const BgTemplate layer3BgTemplate = {
        .x = 0,
        .y = 0,
        .bufferSize = 0x800,
        .baseTile = 0,
        .screenSize = BG_SCREEN_SIZE_256x256,
        .colorMode = GX_BG_COLORMODE_16,
        .screenBase = GX_BG_SCRBASE_0x7800,
        .charBase = GX_BG_CHARBASE_0x00000,
        .bgExtPltt = GX_BG_EXTPLTT_01,
        .priority = 3,
        .areaOver = 0,
        .mosaic = FALSE,
    };
    CalendarGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const CalendarData *calendar = PoketchTask_GetConstTaskData(taskMan);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &layer2BgTemplate, BG_TYPE_STATIC);
    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_3, &layer3BgTemplate, BG_TYPE_STATIC);

    SetMarkedCells(graphics, calendar);
    DrawCalendarNumbers(graphics, calendar);

    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, calendar_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_3, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    PoketchGraphics_LoadActivePalette(0, 0);

    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_3);

    GXSDispCnt dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3);
    EndTask(taskMan);
}

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateCalendarCell(SysTask *task, void *taskMan);

void SetMarkedCells(CalendarGraphics *graphics, const CalendarData *calendar);

void UpdateCalendarCellBackground(BgConfig *bgConfig, u16 tileIdx, u32 calendarCell);

void DrawCalendarNumbers(CalendarGraphics *graphics, const CalendarData *calendar);

void DrawCurrentMonthNum(BgConfig *bgConfig, u32 month);

void DrawCalenderCellNum(BgConfig *bgConfig, u32 date, u32 calendarCell);
