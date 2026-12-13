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
static BOOL Init(PoketchAlarmClock *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchAlarmClock *appData);
static void Exit(void *appData);
static void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);
static void InitCurrentTime(AlarmClockData *clockData);

void Task_Main(SysTask *task, void *appData);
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

BOOL Init(PoketchAlarmClock *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void InitCurrentTime(AlarmClockData *clockData);

void Free(PoketchAlarmClock *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_EditingAlarm,
        State_AlarmSet,
        State_AlarmBlaring,
        State_UnloadApp
    };

    PoketchAlarmClock *alarmClock = appData;

    if (alarmClock->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(alarmClock->poketchSys, alarmClock->buttonManager);

        if (stateFuncs[alarmClock->state](alarmClock)) {
            Free(alarmClock);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(alarmClock->poketchSys);
        }
    }
}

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
