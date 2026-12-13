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

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_UpdateCalendarCell(SysTask *task, void *taskMan);

static void SetMarkedCells(CalendarGraphics *graphics, const CalendarData *calendar);
static void UpdateCalendarCellBackground(BgConfig *bgConfig, u16 tileIdx, u32 calendarCell);
static void DrawCalendarNumbers(CalendarGraphics *graphics, const CalendarData *calendar);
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

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateCalendarCell(SysTask *task, void *taskMan);

void SetMarkedCells(CalendarGraphics *graphics, const CalendarData *calendar);

void UpdateCalendarCellBackground(BgConfig *bgConfig, u16 tileIdx, u32 calendarCell);

void DrawCalendarNumbers(CalendarGraphics *graphics, const CalendarData *calendar);

void DrawCurrentMonthNum(BgConfig *bgConfig, u32 month)
{
    static const u16 monthNumberTileIndices[12] = {
        0, 4, 8, 24, 28, 32, 48, 52, 56, 72, 76, 80
    };
    u32 tileIdx = monthNumberTileIndices[month - 1];

    for (int y = 0; y < 2; y++) {
        for (int x = 0; x < 4; x++) {
            Bg_FillTilemapRect(bgConfig, BG_LAYER_SUB_2, tileIdx + x, 12 + x, 2 + y, 1, 1, 0);
        }

        tileIdx += 12;
    }
}

void DrawCalenderCellNum(BgConfig *bgConfig, u32 date, u32 calendarCell)
{
    static const u16 tileIndices[2][10] = {
        { 96, 97, 98, 99, 100, 101, 102, 103, 104, 105 },
        { 120, 121, 122, 123, 124, 125, 126, 127, 128, 129 }
    };

    u32 cellX = 4 + 3 * (calendarCell % RTC_WEEK_MAX);
    u32 cellY = 5 + 3 * (calendarCell / RTC_WEEK_MAX);
    int isSunday = calendarCell % RTC_WEEK_MAX == 0;
    u32 tensDigit = date / 10;
    u32 onesDigit = date % 10;

    if (tensDigit) {
        Bg_FillTilemapRect(bgConfig, BG_LAYER_SUB_2, tileIndices[isSunday][tensDigit], cellX, cellY, 1, 1, 0);
        Bg_FillTilemapRect(bgConfig, BG_LAYER_SUB_2, tileIndices[isSunday][tensDigit] + 12, cellX, cellY + 1, 1, 1, 0);
    }

    Bg_FillTilemapRect(bgConfig, BG_LAYER_SUB_2, tileIndices[isSunday][onesDigit], cellX + 1, cellY, 1, 1, 0);
    Bg_FillTilemapRect(bgConfig, BG_LAYER_SUB_2, tileIndices[isSunday][onesDigit] + 12, cellX + 1, cellY + 1, 1, 1, 0);
}
