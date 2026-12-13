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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define MARKED_CELL_TILE_IDX   143
#define UNMARKED_CELL_TILE_IDX 131

void SetupSprites(CalendarGraphics *graphics, const CalendarData *calendar);
void SetCurrentDayBoxPosition(PoketchAnimation_AnimatedSpriteData *sprite, u32 position);
void UnloadSprites(CalendarGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_UpdateCalendarCell(SysTask *task, void *taskMan);

void SetMarkedCells(CalendarGraphics *graphics, const CalendarData *calendar);
void UpdateCalendarCellBackground(BgConfig *bgConfig, u16 tileIdx, u32 calendarCell);
void DrawCalendarNumbers(CalendarGraphics *graphics, const CalendarData *calendar);
void DrawCurrentMonthNum(BgConfig *bgConfig, u32 month);
void DrawCalenderCellNum(BgConfig *bgConfig, u32 date, u32 calendarCell);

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

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    CalendarGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_3);

    EndTask(taskMan);
}

void Task_UpdateCalendarCell(SysTask *task, void *taskMan)
{
    CalendarGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const CalendarData *calendar = PoketchTask_GetConstTaskData(taskMan);
    u32 tileIdx = (calendar->days[calendar->updatedIndex].isMarked) ? MARKED_CELL_TILE_IDX : UNMARKED_CELL_TILE_IDX;

    UpdateCalendarCellBackground(graphics->bgConfig, tileIdx, calendar->days[calendar->updatedIndex].calendarCell);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_3);
    EndTask(taskMan);
}

void SetMarkedCells(CalendarGraphics *graphics, const CalendarData *calendar)
{
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, calendar_NSCR_lz, graphics->bgConfig, BG_LAYER_SUB_3, 0, 0, TRUE, HEAP_ID_POKETCH_APP);

    for (u32 i = 0; i < calendar->daysInMonth; i++) {
        if (calendar->days[i].isMarked) {
            UpdateCalendarCellBackground(graphics->bgConfig, MARKED_CELL_TILE_IDX, calendar->days[i].calendarCell);
        }
    }
}

void UpdateCalendarCellBackground(BgConfig *bgConfig, u16 tileIdx, u32 calendarCell)
{
    u32 x = 4 + (CALENDAR_CELL_WIDTH_TILES + 1) * (calendarCell % RTC_WEEK_MAX);
    u32 y = 5 + (CALENDAR_CELL_HEIGHT_TILES + 1) * (calendarCell / RTC_WEEK_MAX);

    Bg_FillTilemapRect(bgConfig, BG_LAYER_SUB_3, tileIdx, x, y, CALENDAR_CELL_WIDTH_TILES, CALENDAR_CELL_HEIGHT_TILES, 0);
}

void DrawCalendarNumbers(CalendarGraphics *graphics, const CalendarData *calendar)
{
    Bg_FillTilemapRect(graphics->bgConfig, BG_LAYER_SUB_2, 130, 0, 0, 32, 32, 0);
    DrawCurrentMonthNum(graphics->bgConfig, calendar->month);

    for (u32 i = 0; i < calendar->daysInMonth; i++) {
        DrawCalenderCellNum(graphics->bgConfig, i + 1, calendar->days[i].calendarCell);
    }
}

void DrawCurrentMonthNum(BgConfig *bgConfig, u32 month);

void DrawCalenderCellNum(BgConfig *bgConfig, u32 date, u32 calendarCell);
