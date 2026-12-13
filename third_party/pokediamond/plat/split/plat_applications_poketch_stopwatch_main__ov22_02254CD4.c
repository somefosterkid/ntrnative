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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchStopwatch *appData, BgConfig *bgConfig, u32 appID);

void Free(PoketchStopwatch *appData);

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

void FreeButtonManager(PoketchStopwatch *appData)
{
    PoketchButtonManager_Free(appData->buttonManager);
}

void ButtonChanged(u32 buttonID, u32 buttonState, u32 touchState, void *appData)
{
    PoketchStopwatch *stopwatch = appData;
    stopwatch->buttonState = buttonState;
}

void ResetTimer(PoketchStopwatch *appData)
{
    appData->timerState.isActive = FALSE;
    appData->timerState.isReset = TRUE;
    appData->timerState.subseconds = 0;
    appData->timerState.seconds = 0;
    appData->timerState.minutes = 0;
    appData->timerState.hours = 0;
    appData->startTimestamp = 0;
    appData->pauseTimestamp = 0;
}

void StartTimer(PoketchStopwatch *appData)
{
    if (appData->startTimestamp) {
        appData->startTimestamp += Timer_GetCurrentTimestamp() - appData->pauseTimestamp;
    } else {
        appData->startTimestamp = Timer_GetCurrentTimestamp();
    }

    appData->timerState.isActive = TRUE;
    appData->timerState.isReset = FALSE;
}

void PauseTimer(PoketchStopwatch *appData)
{
    appData->pauseTimestamp = Timer_GetCurrentTimestamp();
    appData->timerState.isActive = FALSE;
}

void CalcTimerValues(PoketchStopwatch *appData, TimerState *timerState)
{
    if (timerState->isActive) {
        u64 remainingTime, milliseconds, elapsedTime;

        elapsedTime = Timer_GetCurrentTimestamp() - appData->startTimestamp;

        CP_SetDiv64_32(Timer_TicksToMilliSeconds(elapsedTime), 1000);

        remainingTime = CP_GetDivResult64();
        milliseconds = CP_GetDivRemainder64();

        CP_SetDiv64_32(milliseconds, 10);
        timerState->subseconds = CP_GetDivResult32();

        CP_SetDiv64_32(remainingTime, 60);

        remainingTime = CP_GetDivResult64();
        timerState->seconds = CP_GetDivRemainder32();

        CP_SetDiv64_32(remainingTime, 60);

        remainingTime = CP_GetDivResult64();
        timerState->minutes = CP_GetDivRemainder32();

        if (remainingTime >= 24) {
            CP_SetDiv64_32(remainingTime, 24);
            remainingTime = CP_GetDivRemainder32();
        }

        timerState->hours = remainingTime;
    }
}
