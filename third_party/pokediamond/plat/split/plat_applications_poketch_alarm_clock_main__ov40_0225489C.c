#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/alarm_clock/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch.h"
#include "rtc.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#include "res/sound/pl_sound_data.naix"

#define BUTTON_SET_ALARM   0
#define BUTTON_EDIT_ALARM  1
#define BUTTON_HOUR_UP     2
#define BUTTON_HOUR_DOWN   3
#define BUTTON_MINUTE_UP   4
#define BUTTON_MINUTE_DOWN 5

typedef struct PoketchAlarmClock {
    u8 state;
    u8 subState;
    u8 shouldExit;
    AlarmClockData clockData;
    AlarmClockGraphics *graphics;
    PoketchSystem *poketchSys;
    Poketch *poketch;
    PoketchButtonManager *buttonManager;
    u32 pressedButton;
    u32 buttonState;
    RTCTime currentTime;
    BOOL alwaysFalse;
    BOOL currentTimeLoaded;
} PoketchAlarmClock;

typedef BOOL (*StateFunc)(PoketchAlarmClock *);

enum AlarmClockState {
    STATE_LOAD_APP = 0,
    STATE_EDITING_ALARM,
    STATE_ALARM_SET,
    STATE_ALARM_BLARING,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchAlarmClock *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static void Free(PoketchAlarmClock *appData);
static void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);
void InitCurrentTime(AlarmClockData *clockData);

static void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchAlarmClock *appData, enum AlarmClockState newState);
static BOOL State_LoadApp(PoketchAlarmClock *appData);
static BOOL State_EditingAlarm(PoketchAlarmClock *appData);
static BOOL State_AlarmSet(PoketchAlarmClock *appData);
static BOOL State_AlarmBlaring(PoketchAlarmClock *appData);
static BOOL State_UnloadApp(PoketchAlarmClock *appData);

static BOOL AlwaysFalse(PoketchAlarmClock *appData);
static void UpdateCurrentTime(PoketchAlarmClock *appData);
static BOOL GetCurrentTime(PoketchAlarmClock *appData, u32 *hour, u32 *minute);
static BOOL ActivateAlarm(AlarmClockData *clockData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchAlarmClock *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    static const TouchScreenRect sButtonHitBoxes[] = {
        [BUTTON_SET_ALARM] = { .rect = { .top = 72, .bottom = 104, .left = 176, .right = 208 } },
        [BUTTON_EDIT_ALARM] = { .rect = { .top = 104, .bottom = 136, .left = 176, .right = 208 } },
        [BUTTON_HOUR_UP] = { .rect = { .top = 112, .bottom = 128, .left = 64, .right = 80 } },
        [BUTTON_HOUR_DOWN] = { .rect = { .top = 160, .bottom = 176, .left = 64, .right = 80 } },
        [BUTTON_MINUTE_UP] = { .rect = { .top = 112, .bottom = 128, .left = 112, .right = 128 } },
        [BUTTON_MINUTE_DOWN] = { .rect = { .top = 160, .bottom = 176, .left = 112, .right = 128 } },
    };

    appData->poketch = PoketchSystem_GetPoketchData(poketchSys);
    appData->clockData.alarmSet = Poketch_IsAlarmSet(appData->poketch);

    u32 hour, minute;
    Poketch_AlarmTime(appData->poketch, &hour, &minute);

    appData->clockData.alarmHour = hour;
    appData->clockData.alarmMinute = minute;

    InitCurrentTime(&appData->clockData);

    if (PoketchAlarmClockGraphics_New(&appData->graphics, &appData->clockData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->buttonManager = PoketchButtonManager_New(sButtonHitBoxes, NELEMS(sButtonHitBoxes), ButtonCallback, appData, HEAP_ID_POKETCH_APP);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        PoketchButtonManager_SetRepeatTime(appData->buttonManager, 2, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, 3, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, 4, 4);
        PoketchButtonManager_SetRepeatTime(appData->buttonManager, 5, 4);

        appData->alwaysFalse = FALSE;
        appData->currentTimeLoaded = FALSE;
        appData->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

void InitCurrentTime(AlarmClockData *clockData);

void Free(PoketchAlarmClock *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchAlarmClock *appData, enum AlarmClockState newState);

BOOL State_LoadApp(PoketchAlarmClock *appData);

BOOL State_EditingAlarm(PoketchAlarmClock *appData);

BOOL State_AlarmSet(PoketchAlarmClock *appData);

BOOL State_AlarmBlaring(PoketchAlarmClock *appData);

BOOL AlwaysFalse(PoketchAlarmClock *appData);

void UpdateCurrentTime(PoketchAlarmClock *appData);

BOOL GetCurrentTime(PoketchAlarmClock *appData, u32 *hour, u32 *minute);

BOOL State_UnloadApp(PoketchAlarmClock *appData);

BOOL ActivateAlarm(AlarmClockData *clockData);
