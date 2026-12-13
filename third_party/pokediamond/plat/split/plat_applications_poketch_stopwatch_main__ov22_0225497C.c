#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/stopwatch/graphics.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch_memory.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "timer.h"
#include "touch_screen.h"

typedef struct SavedTimerValue {
    BOOL isActive;
    u32 hours;
    u32 minutes;
    u32 seconds;
    u32 subseconds;
    u64 startTimestamp;
    u64 pauseTimestamp;
} SavedTimerValue;

typedef struct PoketchStopwatch {
    u8 state;
    u8 subState;
    u8 shouldExit;
    u8 previousTask;
    u8 buttonState;
    u16 resetSequenceTimer;
    u32 appID;
    u64 startTimestamp;
    u64 pauseTimestamp;
    TimerState timerState;
    SavedTimerValue savedTimerValue;
    PoketchButtonManager *buttonManager;
    PoketchStopwatchGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchStopwatch;

typedef BOOL (*StateFunc)(PoketchStopwatch *);

enum StopwatchTask {
    STATE_LOAD_APP = 0,
    STATE_INACTIVE_TIMER,
    STATE_ACTIVE_TIMER,
    STATE_BUTTON_HELD,
    STATE_RESET_TIMER,
    STATE_SHUTDOWN
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchStopwatch *appData, BgConfig *bgConfig, u32 appID);
void Free(PoketchStopwatch *appData);
static void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchStopwatch *appData, enum StopwatchTask newState);
static BOOL State_LoadApp(PoketchStopwatch *appData);
static BOOL State_InactiveTimer(PoketchStopwatch *appData);
static BOOL State_ActiveTimer(PoketchStopwatch *appData);
static BOOL State_HoldingButton(PoketchStopwatch *appData);
static BOOL State_ResetSequence(PoketchStopwatch *appData);
static BOOL State_UnloadApp(PoketchStopwatch *appData);

static BOOL RegisterButtonCallback(PoketchStopwatch *appData);
static void FreeButtonManager(PoketchStopwatch *appData);
static void ButtonChanged(u32 buttonID, u32 buttonState, u32 touchState, void *appData);
static void ResetTimer(PoketchStopwatch *appData);
static void StartTimer(PoketchStopwatch *appData);
static void PauseTimer(PoketchStopwatch *appData);
void CalcTimerValues(PoketchStopwatch *appData, TimerState *timerState);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchStopwatch *appData, BgConfig *bgConfig, u32 appID);

void Free(PoketchStopwatch *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_InactiveTimer,
        State_ActiveTimer,
        State_HoldingButton,
        State_ResetSequence,
        State_UnloadApp
    };

    PoketchStopwatch *stopwatch = appData;

    if (stopwatch->state < NELEMS(stateFuncs)) {
        if (stopwatch->shouldExit && (stopwatch->state != STATE_SHUTDOWN)) {
            ChangeState(stopwatch, STATE_SHUTDOWN);
            stopwatch->shouldExit = FALSE;
        }

        PoketechSystem_UpdateButtonManager(stopwatch->poketchSys, stopwatch->buttonManager);
        CalcTimerValues(stopwatch, &stopwatch->timerState);

        if (stateFuncs[stopwatch->state](stopwatch)) {
            Free(stopwatch);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(stopwatch->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchStopwatch *appData, enum StopwatchTask taskID);

BOOL State_LoadApp(PoketchStopwatch *appData);

BOOL State_InactiveTimer(PoketchStopwatch *appData);

BOOL State_ActiveTimer(PoketchStopwatch *appData);

BOOL State_HoldingButton(PoketchStopwatch *appData);

BOOL State_ResetSequence(PoketchStopwatch *appData);

BOOL State_UnloadApp(PoketchStopwatch *appData);

BOOL RegisterButtonCallback(PoketchStopwatch *appData);

void FreeButtonManager(PoketchStopwatch *appData);

void ButtonChanged(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void ResetTimer(PoketchStopwatch *appData);

void StartTimer(PoketchStopwatch *appData);

void PauseTimer(PoketchStopwatch *appData);

void CalcTimerValues(PoketchStopwatch *appData, TimerState *timerState);
