#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/calendar/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch.h"
#include "rtc.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

// clang-format off
#define DAY_HITBOX(x, y) { .rect = { \
    .top =    ((5 + (CALENDAR_CELL_WIDTH_TILES  + 1) * x) * TILE_WIDTH_PIXELS), \
    .bottom = ((5 + (CALENDAR_CELL_WIDTH_TILES  + 1) * x + CALENDAR_CELL_WIDTH_TILES) * TILE_WIDTH_PIXELS), \
    .left =   ((4 + (CALENDAR_CELL_HEIGHT_TILES + 1) * y) * TILE_HEIGHT_PIXELS), \
    .right =  ((4 + (CALENDAR_CELL_HEIGHT_TILES + 1) * y + CALENDAR_CELL_HEIGHT_TILES) * TILE_HEIGHT_PIXELS) } }
// clang-format on

typedef struct PoketchCalendar {
    u8 state;
    u8 subState;
    u8 shouldExit;
    CalendarData calendar;
    CalendarGraphics *graphics;
    PoketchSystem *poketchSys;
    Poketch *poketch;
    PoketchButtonManager *buttonManager;
    u32 buttonState;
    u32 touchedCell;
    u32 firstDayPosition;
    u32 lastDayPosition;
} PoketchCalendar;

typedef BOOL (*StateFunc)(PoketchCalendar *);

enum CalendarState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchCalendar *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchCalendar *appData);
void Exit(void *appData);
void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appID);
void InitCalendarData(CalendarData *calendar, PoketchCalendar *appData, const RTCDate *date);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchCalendar *appData, enum CalendarState newState);
BOOL State_LoadApp(PoketchCalendar *appData);
BOOL State_UpdateApp(PoketchCalendar *appData);
BOOL State_UnloadApp(PoketchCalendar *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchCalendar *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void InitCalendarData(CalendarData *calendar, PoketchCalendar *appData, const RTCDate *date);

void Free(PoketchCalendar *appData);

void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchCalendar *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchCalendar *appData, enum CalendarState newState)
{
    if (!appData->shouldExit) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchCalendar *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchCalendarGraphics_StartTask(appData->graphics, CALENDAR_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchCalendarGraphics_TaskIsNotActive(appData->graphics, CALENDAR_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchCalendar *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            appData->buttonState = BUTTON_MANAGER_STATE_NULL;

            if (appData->touchedCell >= appData->firstDayPosition && appData->touchedCell <= appData->lastDayPosition) {
                int dayIndex = (appData->touchedCell - appData->firstDayPosition);

                if (Poketch_CalendarMarked(appData->poketch, appData->calendar.month, dayIndex + 1)) {
                    Poketch_ClearCalendarMark(appData->poketch, appData->calendar.month, dayIndex + 1);
                } else {
                    Poketch_SetCalendarMark(appData->poketch, appData->calendar.month, dayIndex + 1);
                }

                appData->calendar.days[dayIndex].isMarked ^= 1;
                appData->calendar.updatedIndex = dayIndex;
                PoketchCalendarGraphics_StartTask(appData->graphics, CALENDAR_GRAPHICS_UPDATE);
                appData->subState++;
            }
        }
        break;
    case 1:
        if (PoketchCalendarGraphics_TaskIsNotActive(appData->graphics, CALENDAR_GRAPHICS_UPDATE)) {
            appData->subState = 0;
        }
        break;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchCalendar *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchCalendarGraphics_StartTask(appData->graphics, CALENDAR_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchCalendarGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
