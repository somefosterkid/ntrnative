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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchStopwatch *appData, BgConfig *bgConfig, u32 appID);
void Free(PoketchStopwatch *appData);
void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchStopwatch *appData, enum StopwatchTask newState);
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

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchStopwatch *stopwatch = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchStopwatch));

    if (stopwatch != NULL) {
        if (Init(stopwatch, bgConfig, appID)) {
            stopwatch->poketchSys = poketchSys;

            if (SysTask_Start(Task_Main, stopwatch, 1) != NULL) {
                *appData = stopwatch;
                return TRUE;
            }
        } else {
            Heap_Free(stopwatch);
            stopwatch = NULL;
        }
    }

    return FALSE;
}

BOOL Init(PoketchStopwatch *appData, BgConfig *bgConfig, u32 appID)
{
    appData->appID = appID;

    if (PoketchMemory_Read32(appID, &(appData->savedTimerValue), sizeof(appData->savedTimerValue))) {
        appData->startTimestamp = appData->savedTimerValue.startTimestamp;
        appData->pauseTimestamp = appData->savedTimerValue.pauseTimestamp;
        appData->timerState.hours = appData->savedTimerValue.hours;
        appData->timerState.minutes = appData->savedTimerValue.minutes;
        appData->timerState.seconds = appData->savedTimerValue.seconds;
        appData->timerState.subseconds = appData->savedTimerValue.subseconds;
        appData->timerState.isActive = appData->savedTimerValue.isActive;

        if (appData->timerState.isActive) {
            appData->timerState.buttonSequence = 2;
        } else {
            appData->timerState.buttonSequence = 0;
        }
    } else {
        ResetTimer(appData);
        appData->timerState.buttonSequence = 0;
    }

    if (PoketchStopwatchGraphics_New(&appData->graphics, &appData->timerState, bgConfig)) {
        appData->state = STOPWATCH_GRAPHICS_INIT;
        appData->subState = 0;
        appData->previousTask = appData->state;
        appData->shouldExit = FALSE;

        if (RegisterButtonCallback(appData)) {
            return TRUE;
        }
    }

    return FALSE;
}

void Free(PoketchStopwatch *appData)
{
    appData->savedTimerValue.startTimestamp = appData->startTimestamp;
    appData->savedTimerValue.pauseTimestamp = appData->pauseTimestamp;
    appData->savedTimerValue.hours = appData->timerState.hours;
    appData->savedTimerValue.minutes = appData->timerState.minutes;
    appData->savedTimerValue.seconds = appData->timerState.seconds;
    appData->savedTimerValue.subseconds = appData->timerState.subseconds;
    appData->savedTimerValue.isActive = appData->timerState.isActive;

    PoketchMemory_Write32(appData->appID, &(appData->savedTimerValue), sizeof(appData->savedTimerValue));

    FreeButtonManager(appData);
    PoketchStopwatchGraphics_Free(appData->graphics);

    Heap_Free(appData);
}

void Task_Main(SysTask *task, void *appData);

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
