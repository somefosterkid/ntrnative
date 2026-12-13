#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/kitchen_timer/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch_memory.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "timer.h"
#include "touch_screen.h"

#include "res/sound/pl_sound_data.naix"

#define BUTTON_START             0
#define BUTTON_STOP              1
#define BUTTON_RESET             2
#define BUTTON_MINUTES_TENS_UP   3
#define BUTTON_MINUTES_ONES_UP   4
#define BUTTON_MINUTES_TENS_DOWN 5
#define BUTTON_MINUTES_ONES_DOWN 6
#define BUTTON_SECONDS_TENS_UP   7
#define BUTTON_SECONDS_ONES_UP   8
#define BUTTON_SECONDS_TENS_DOWN 9
#define BUTTON_SECONDS_ONES_DOWN 10

typedef struct KitchenTimerData {
    KitchenTimerDisplay display;
    BOOL buttonUnpressed[NUM_STATE_BUTTONS];
    u64 startTimestamp;
    u64 pauseTimestamp;
    u64 elapsedTime;
    u64 setSeconds;
    BOOL isTickingDown;
    int savedState;
} KitchenTimerData;

typedef struct PoketchKitchenTimer {
    u8 state;
    u8 subState;
    u8 unused;
    u8 shouldExit;
    u32 appID;
    KitchenTimerGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    u32 pressedButton;
    u32 buttonState;
    u64 unused2[5];
    BOOL buttonUpdatePending;
    KitchenTimerData timer;
} PoketchKitchenTimer;

typedef BOOL (*StateFunc)(PoketchKitchenTimer *);

enum KitchenTimerState {
    STATE_LOAD_APP = 0,
    STATE_EDIT_TIMER,
    STATE_TIMER_RUNNING,
    STATE_TIMER_PAUSED,
    STATE_TIMER_SOUNDING,
    STATE_SOUNDING_PAUSED,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchKitchenTimer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchKitchenTimer *appData);
void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void ResetButtonPositions(PoketchKitchenTimer *appData);
void UpdateButtonPosition(PoketchKitchenTimer *appData, u32 buttonID, BOOL isUp);
void UpdateButtonDir(PoketchKitchenTimer *appData, u32 buttonID, enum ButtonDir buttonDir);
void SaveTimerData(PoketchKitchenTimer *appData, KitchenTimerData *timer);
void LoadTimerData(PoketchKitchenTimer *appData);
void InitTimerData(PoketchKitchenTimer *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchKitchenTimer *appData, enum KitchenTimerState newState);
BOOL State_LoadApp(PoketchKitchenTimer *appData);
BOOL State_EditTimer(PoketchKitchenTimer *appData);
BOOL State_TimerRunning(PoketchKitchenTimer *appData);
BOOL State_TimerPaused(PoketchKitchenTimer *appData);
BOOL State_TimerSounding(PoketchKitchenTimer *appData);
BOOL State_SoundingPaused(PoketchKitchenTimer *appData);
BOOL State_UnloadApp(PoketchKitchenTimer *appData);

u64 StartTimer(PoketchKitchenTimer *appData);
void PauseTimer(PoketchKitchenTimer *appData);
void ResumeTimer(PoketchKitchenTimer *appData);
BOOL CheckTimerNotTickingDown(PoketchKitchenTimer *appData);
BOOL UpdateElapsedTime(PoketchKitchenTimer *appData);
void ResetTimer(PoketchKitchenTimer *appData);
void UpdateDisplayDigits(PoketchKitchenTimer *appData, u64 totalSeconds);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void ResetButtonPositions(PoketchKitchenTimer *appData);

void UpdateButtonPosition(PoketchKitchenTimer *appData, u32 buttonID, BOOL isUp);

void UpdateButtonDir(PoketchKitchenTimer *appData, u32 buttonID, enum ButtonDir buttonDir);

void SaveTimerData(PoketchKitchenTimer *appData, KitchenTimerData *timer);

void LoadTimerData(PoketchKitchenTimer *appData);

void InitTimerData(PoketchKitchenTimer *appData);

BOOL Init(PoketchKitchenTimer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchKitchenTimer *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchKitchenTimer *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchKitchenTimer *appData, enum KitchenTimerState newState)
{
    u32 oldState = appData->state;

    if (appData->shouldExit) {
        newState = STATE_SHUTDOWN;
    }

    appData->state = newState;

    if (newState != STATE_LOAD_APP && newState != STATE_SHUTDOWN) {
        appData->timer.savedState = oldState;
    }

    switch (newState) {
    case STATE_EDIT_TIMER:
        appData->timer.display.editingActive = TRUE;
        appData->timer.display.handPositions = 0;
        break;
    case STATE_TIMER_RUNNING:
        appData->timer.display.editingActive = FALSE;
        appData->timer.display.handPositions = 1;
        break;
    case STATE_TIMER_PAUSED:
        appData->timer.display.editingActive = FALSE;
        appData->timer.display.handPositions = 1;
        break;
    case STATE_TIMER_SOUNDING:
        appData->timer.display.editingActive = FALSE;
        appData->timer.display.handPositions = 2;
        break;
    case STATE_SOUNDING_PAUSED:
        appData->timer.display.editingActive = FALSE;
        appData->timer.display.handPositions = 3;
        break;
    case STATE_SHUTDOWN:
        appData->timer.savedState = oldState;
        break;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchKitchenTimer *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchKitchenTimerGraphics_TaskIsNotActive(appData->graphics, KITCHEN_TIMER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, appData->timer.savedState);
        }
        break;
    }

    return FALSE;
}

BOOL State_EditTimer(PoketchKitchenTimer *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    if (!PoketchKitchenTimerGraphics_NoActiveTasks(appData->graphics)) {
        return FALSE;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH && appData->pressedButton <= BUTTON_RESET) {
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        switch (appData->pressedButton) {
        case BUTTON_RESET:
            ResetTimer(appData);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
            break;
        case BUTTON_START:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);

            if (StartTimer(appData)) {
                UpdateButtonPosition(appData, BUTTON_START, FALSE);
                UpdateButtonPosition(appData, BUTTON_STOP, TRUE);
                PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_START_TIMER);
                ChangeState(appData, STATE_TIMER_RUNNING);
            }
            break;
        case BUTTON_STOP:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
            break;
        }

        return FALSE;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH || appData->buttonState == BUTTON_MANAGER_STATE_REPEAT) {
        KitchenTimerDisplay *display = &appData->timer.display;

        switch (appData->pressedButton) {
        case BUTTON_MINUTES_TENS_UP:
            if (++display->minutesTensDigit > 9) {
                display->minutesTensDigit = 0;
            }
            break;
        case BUTTON_MINUTES_ONES_UP:
            if (++display->minutesOnesDigit > 9) {
                display->minutesOnesDigit = 0;
            }
            break;
        case BUTTON_MINUTES_TENS_DOWN:
            if (--display->minutesTensDigit < 0) {
                display->minutesTensDigit = 9;
            }
            break;
        case BUTTON_MINUTES_ONES_DOWN:
            if (--display->minutesOnesDigit < 0) {
                display->minutesOnesDigit = 9;
            }
            break;
        case BUTTON_SECONDS_TENS_UP:
            if (++display->secondsTensDigit > 5) {
                display->secondsTensDigit = 0;
            }
            break;
        case BUTTON_SECONDS_ONES_UP:
            if (++display->secondsOnesDigit > 9) {
                display->secondsOnesDigit = 0;
            }
            break;
        case BUTTON_SECONDS_TENS_DOWN:
            if (--display->secondsTensDigit < 0) {
                display->secondsTensDigit = 5;
            }
            break;
        case BUTTON_SECONDS_ONES_DOWN:
            if (--display->secondsOnesDigit < 0) {
                display->secondsOnesDigit = 9;
            }
            break;
        }

        PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
    }

    return FALSE;
}

BOOL State_TimerRunning(PoketchKitchenTimer *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    if (UpdateElapsedTime(appData)) {
        PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);

        if (CheckTimerNotTickingDown(appData)) {
            UpdateButtonPosition(appData, BUTTON_START, FALSE);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_BEAT_HANDS);
            ChangeState(appData, STATE_TIMER_SOUNDING);
            return FALSE;
        }
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        switch (appData->pressedButton) {
        case BUTTON_START:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
            break;
        case BUTTON_STOP:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
            UpdateButtonPosition(appData, BUTTON_STOP, FALSE);
            UpdateButtonPosition(appData, BUTTON_START, TRUE);
            PauseTimer(appData);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_BUTTONS);
            ChangeState(appData, STATE_TIMER_PAUSED);
            break;
        case BUTTON_RESET:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
            UpdateButtonPosition(appData, BUTTON_START, TRUE);
            UpdateButtonPosition(appData, BUTTON_STOP, FALSE);
            ResetTimer(appData);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_BUTTONS);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_RESET_TIMER);
            ChangeState(appData, STATE_EDIT_TIMER);
            break;
        }
    }

    return FALSE;
}

BOOL State_TimerPaused(PoketchKitchenTimer *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        switch (appData->pressedButton) {
        case BUTTON_START:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
            UpdateButtonPosition(appData, BUTTON_STOP, TRUE);
            UpdateButtonPosition(appData, BUTTON_START, FALSE);
            ResumeTimer(appData);
            ChangeState(appData, STATE_TIMER_RUNNING);
            break;
        case BUTTON_STOP:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
            break;
        case BUTTON_RESET:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
            UpdateButtonPosition(appData, BUTTON_START, TRUE);
            UpdateButtonPosition(appData, BUTTON_STOP, FALSE);
            ResetTimer(appData);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_BUTTONS);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_RESET_TIMER);
            ChangeState(appData, STATE_EDIT_TIMER);
            break;
        }
    }

    return FALSE;
}

BOOL State_TimerSounding(PoketchKitchenTimer *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        switch (appData->pressedButton) {
        case BUTTON_START:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
            break;
        case BUTTON_STOP:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
            UpdateButtonPosition(appData, BUTTON_START, TRUE);
            UpdateButtonPosition(appData, BUTTON_STOP, FALSE);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_STOP_HANDS);
            ChangeState(appData, STATE_SOUNDING_PAUSED);
            appData->subState++;
            break;
        case BUTTON_RESET:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
            UpdateButtonPosition(appData, BUTTON_START, TRUE);
            UpdateButtonPosition(appData, BUTTON_STOP, FALSE);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_STOP_HANDS);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_RESET_TIMER);
            ChangeState(appData, STATE_EDIT_TIMER);
            break;
        }
    }

    return FALSE;
}

BOOL State_SoundingPaused(PoketchKitchenTimer *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        switch (appData->pressedButton) {
        case BUTTON_START:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
            UpdateButtonPosition(appData, BUTTON_START, FALSE);
            UpdateButtonPosition(appData, BUTTON_STOP, TRUE);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_BEAT_HANDS);
            ChangeState(appData, STATE_TIMER_SOUNDING);
            break;
        case BUTTON_STOP:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
            break;
        case BUTTON_RESET:
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
            UpdateButtonPosition(appData, BUTTON_START, TRUE);
            UpdateButtonPosition(appData, BUTTON_STOP, FALSE);
            ResetTimer(appData);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_STOP_HANDS);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_BUTTONS);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_DIGITS);
            PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_RESET_TIMER);
            ChangeState(appData, STATE_EDIT_TIMER);
            break;
        }
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchKitchenTimer *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchKitchenTimerGraphics_StartTask(appData->graphics, KITCHEN_TIMER_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchKitchenTimerGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

u64 StartTimer(PoketchKitchenTimer *appData)
{
    KitchenTimerDisplay *display = &appData->timer.display;

    appData->timer.startTimestamp = Timer_GetCurrentTimestamp();
    appData->timer.pauseTimestamp = 0;
    appData->timer.isTickingDown = TRUE;
    appData->timer.elapsedTime = 0;
    appData->timer.setSeconds = (display->minutesTensDigit * 10 + display->minutesOnesDigit) * 60 + (display->secondsTensDigit * 10 + display->secondsOnesDigit);

    UpdateDisplayDigits(appData, appData->timer.setSeconds);

    return appData->timer.setSeconds;
}

void PauseTimer(PoketchKitchenTimer *appData)
{
    appData->timer.isTickingDown = FALSE;
    appData->timer.pauseTimestamp = Timer_GetCurrentTimestamp();
}

void ResumeTimer(PoketchKitchenTimer *appData)
{
    appData->timer.startTimestamp += Timer_GetCurrentTimestamp() - appData->timer.pauseTimestamp;
    appData->timer.isTickingDown = TRUE;
}

BOOL CheckTimerNotTickingDown(PoketchKitchenTimer *appData)
{
    return !appData->timer.isTickingDown;
}

BOOL UpdateElapsedTime(PoketchKitchenTimer *appData)
{
    if (appData->timer.isTickingDown) {
        u64 elapsedTime = Timer_TicksToSeconds(Timer_GetCurrentTimestamp() - appData->timer.startTimestamp);

        if (elapsedTime >= appData->timer.setSeconds) {
            ResetTimer(appData);
            return TRUE;
        } else if (elapsedTime != appData->timer.elapsedTime) {
            UpdateDisplayDigits(appData, appData->timer.setSeconds - elapsedTime);
            appData->timer.elapsedTime = elapsedTime;
            return TRUE;
        }

        return FALSE;
    }

    return FALSE;
}

void ResetTimer(PoketchKitchenTimer *appData)
{
    appData->timer.isTickingDown = FALSE;
    appData->timer.display.minutesTensDigit = 0;
    appData->timer.display.minutesOnesDigit = 0;
    appData->timer.display.secondsTensDigit = 0;
    appData->timer.display.secondsOnesDigit = 0;
}

void UpdateDisplayDigits(PoketchKitchenTimer *appData, u64 totalSeconds)
{
    CP_SetDiv64_32(totalSeconds, 60);

    u32 minutes = CP_GetDivResult64();
    u32 remainingSeconds = CP_GetDivRemainder64();

    CP_SetDiv32_32(minutes, 10);

    appData->timer.display.minutesTensDigit = CP_GetDivResult32();
    appData->timer.display.minutesOnesDigit = CP_GetDivRemainder32();

    CP_SetDiv32_32(remainingSeconds, 10);

    appData->timer.display.secondsTensDigit = CP_GetDivResult32();
    appData->timer.display.secondsOnesDigit = CP_GetDivRemainder32();
}
