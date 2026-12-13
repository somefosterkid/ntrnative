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

void SetCurrentDayBoxPosition(PoketchAnimation_AnimatedSpriteData *boxSprite, u32 position)
{
    fx32 x = (((CALENDAR_CELL_WIDTH_TILES + 1) * (position % RTC_WEEK_MAX) + 5) * TILE_WIDTH_PIXELS) << FX32_SHIFT;
    fx32 y = (((CALENDAR_CELL_HEIGHT_TILES + 1) * (position / RTC_WEEK_MAX) + 6) * TILE_HEIGHT_PIXELS) << FX32_SHIFT;

    PoketchAnimation_SetSpritePosition(boxSprite, x, y);
}

void UnloadSprites(CalendarGraphics *graphics)
{
    PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->sprite);
    PoketchAnimation_FreeSpriteData(&graphics->spriteData);
}

extern const PoketchTask sCalendarTasks[4];

void PoketchCalendarGraphics_StartTask(CalendarGraphics *graphics, enum CalendarGraphicsTask taskID)
{
    PoketchTask_Start(sCalendarTasks, taskID, graphics, graphics->calendar, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchCalendarGraphics_TaskIsNotActive(CalendarGraphics *graphics, enum CalendarGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchCalendarGraphics_NoActiveTasks(CalendarGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    CalendarGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateCalendarCell(SysTask *task, void *taskMan);

void SetMarkedCells(CalendarGraphics *graphics, const CalendarData *calendar);

void UpdateCalendarCellBackground(BgConfig *bgConfig, u16 tileIdx, u32 calendarCell);

void DrawCalendarNumbers(CalendarGraphics *graphics, const CalendarData *calendar);

void DrawCurrentMonthNum(BgConfig *bgConfig, u32 month);

void DrawCalenderCellNum(BgConfig *bgConfig, u32 date, u32 calendarCell);
