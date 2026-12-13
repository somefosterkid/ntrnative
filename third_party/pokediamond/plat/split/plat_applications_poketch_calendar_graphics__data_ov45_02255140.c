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

const PoketchTask sCalendarTasks[] = {
    { CALENDAR_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { CALENDAR_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { CALENDAR_GRAPHICS_UPDATE, Task_UpdateCalendarCell, 0 },
    { 0 }
};

void PoketchCalendarGraphics_StartTask(CalendarGraphics *graphics, enum CalendarGraphicsTask taskID);

BOOL PoketchCalendarGraphics_TaskIsNotActive(CalendarGraphics *graphics, enum CalendarGraphicsTask taskID);

BOOL PoketchCalendarGraphics_NoActiveTasks(CalendarGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateCalendarCell(SysTask *task, void *taskMan);

void SetMarkedCells(CalendarGraphics *graphics, const CalendarData *calendar);

void UpdateCalendarCellBackground(BgConfig *bgConfig, u16 tileIdx, u32 calendarCell);

void DrawCalendarNumbers(CalendarGraphics *graphics, const CalendarData *calendar);

void DrawCurrentMonthNum(BgConfig *bgConfig, u32 month);

void DrawCalenderCellNum(BgConfig *bgConfig, u32 date, u32 calendarCell);
