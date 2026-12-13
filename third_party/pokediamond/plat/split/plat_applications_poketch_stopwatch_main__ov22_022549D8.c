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

void Exit(void *appData)
{
    ((PoketchStopwatch *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchStopwatch *appData, enum StopwatchTask taskID)
{
    appData->previousTask = appData->state;

    if (appData->shouldExit == FALSE) {
        appData->state = taskID;
    } else {
        appData->state = STATE_SHUTDOWN;
        appData->shouldExit = FALSE;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchStopwatch *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchStopwatchGraphics_TaskIsNotActive(appData->graphics, STOPWATCH_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);

            if (appData->timerState.isActive) {
                ChangeState(appData, STATE_ACTIVE_TIMER);
            } else {
                ChangeState(appData, STATE_INACTIVE_TIMER);
            }
        }
        break;
    }

    return FALSE;
}

BOOL State_InactiveTimer(PoketchStopwatch *appData)
{
    switch (appData->subState) {
    case 0:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            appData->timerState.buttonSequence = 1;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            appData->subState++;
        }
        break;
    case 1:
        switch (appData->buttonState) {
        case BUTTON_MANAGER_STATE_DRAGGING:
            appData->timerState.buttonSequence = 0;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            appData->subState--;
            break;
        case BUTTON_MANAGER_STATE_TAP:
            appData->timerState.buttonSequence = 2;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            StartTimer(appData);
            ChangeState(appData, STATE_ACTIVE_TIMER);
            break;
        case BUTTON_MANAGER_STATE_TIMER0:
            appData->timerState.buttonSequence = 3;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            ChangeState(appData, STATE_BUTTON_HELD);
            break;
        }
        break;
    }

    return FALSE;
}

BOOL State_ActiveTimer(PoketchStopwatch *appData)
{
    switch (appData->subState) {
    case 0:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            appData->timerState.buttonSequence = 1;
            PauseTimer(appData);
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            appData->subState++;
        }
        break;
    case 1:
        switch (appData->buttonState) {
        case BUTTON_MANAGER_STATE_DRAGGING:
            appData->timerState.buttonSequence = 0;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            ChangeState(appData, STATE_INACTIVE_TIMER);
            break;
        case BUTTON_MANAGER_STATE_TAP:
            appData->timerState.buttonSequence = 0;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            ChangeState(appData, STATE_INACTIVE_TIMER);
            break;
        case BUTTON_MANAGER_STATE_TIMER0:
            appData->timerState.buttonSequence = 3;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            ChangeState(appData, STATE_BUTTON_HELD);
            break;
        }
        break;
    }

    return FALSE;
}

BOOL State_HoldingButton(PoketchStopwatch *appData)
{
    switch (appData->buttonState) {
    case BUTTON_MANAGER_STATE_TAP:
        if (appData->previousTask == STATE_INACTIVE_TIMER) {
            StartTimer(appData);
            appData->timerState.buttonSequence = 2;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            ChangeState(appData, STATE_ACTIVE_TIMER);
            break;
        }
    case BUTTON_MANAGER_STATE_DRAGGING:
        appData->timerState.buttonSequence = 0;
        PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
        ChangeState(appData, STATE_INACTIVE_TIMER);
        break;
    case BUTTON_MANAGER_STATE_TIMER1:
        appData->timerState.buttonSequence = 4;
        PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
        ChangeState(appData, STATE_RESET_TIMER);
        break;
    }

    return FALSE;
}

BOOL State_ResetSequence(PoketchStopwatch *appData)
{
    switch (appData->subState) {
    case 0:
        appData->resetSequenceTimer = 0;
        appData->subState++;
    case 1:
        if (++appData->resetSequenceTimer >= 90) {
            appData->timerState.buttonSequence = 5;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            appData->resetSequenceTimer = 0;
            appData->subState++;
        }
        break;
    case 2:
        if (++appData->resetSequenceTimer >= 60) {
            appData->timerState.buttonSequence = 6;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            ResetTimer(appData);
            appData->resetSequenceTimer = 0;
            appData->subState++;
        }
        break;
    case 3:
        if (PoketchStopwatchGraphics_TaskIsNotActive(appData->graphics, STOPWATCH_GRAPHICS_UPDATE)) {
            appData->timerState.buttonSequence = 0;
            PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_UPDATE);
            ChangeState(appData, STATE_INACTIVE_TIMER);
        }
        break;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchStopwatch *appData)
{
    switch (appData->subState) {
    case 0:
        appData->timerState.buttonSequence = 7;
        PoketchStopwatchGraphics_StartTask(appData->graphics, STOPWATCH_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchStopwatchGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

BOOL RegisterButtonCallback(PoketchStopwatch *appData);

void FreeButtonManager(PoketchStopwatch *appData);

void ButtonChanged(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void ResetTimer(PoketchStopwatch *appData);

void StartTimer(PoketchStopwatch *appData);

void PauseTimer(PoketchStopwatch *appData);

void CalcTimerValues(PoketchStopwatch *appData, TimerState *timerState);
