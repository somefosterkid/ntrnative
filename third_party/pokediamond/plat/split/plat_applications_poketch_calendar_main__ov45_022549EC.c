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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchCalendar *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchCalendar *appData);
static void Exit(void *appData);
static void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appID);
static void InitCalendarData(CalendarData *calendar, PoketchCalendar *appData, const RTCDate *date);

void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchCalendar *appData, enum CalendarState newState);
static BOOL State_LoadApp(PoketchCalendar *appData);
static BOOL State_UpdateApp(PoketchCalendar *appData);
static BOOL State_UnloadApp(PoketchCalendar *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchCalendar *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void InitCalendarData(CalendarData *calendar, PoketchCalendar *appData, const RTCDate *date);

void Free(PoketchCalendar *appData);

void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchCalendar *calendar = appData;

    if (calendar->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(calendar->poketchSys, calendar->buttonManager);

        if (stateFuncs[calendar->state](calendar)) {
            Free(calendar);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(calendar->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchCalendar *appData, enum CalendarState newState);

BOOL State_LoadApp(PoketchCalendar *appData);

BOOL State_UpdateApp(PoketchCalendar *appData);

BOOL State_UnloadApp(PoketchCalendar *appData);
