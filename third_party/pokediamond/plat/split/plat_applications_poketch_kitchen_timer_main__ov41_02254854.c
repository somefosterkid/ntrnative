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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchKitchenTimer *kitchenTimer = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchKitchenTimer));

    if (kitchenTimer != NULL) {
        if (Init(kitchenTimer, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, kitchenTimer, 1) != NULL) {
                *appData = kitchenTimer;
                return TRUE;
            }
        }

        Heap_Free(kitchenTimer);
    }

    return FALSE;
}

void ResetButtonPositions(PoketchKitchenTimer *appData)
{
    for (int i = 0; i < NUM_STATE_BUTTONS; i++) {
        appData->timer.buttonUnpressed[i] = TRUE;
        appData->timer.display.buttonPressed[i] = BUTTON_UP;
    }

    appData->buttonUpdatePending = TRUE;
}

void UpdateButtonPosition(PoketchKitchenTimer *appData, u32 buttonID, BOOL isUp)
{
    appData->timer.buttonUnpressed[buttonID] = isUp;
    appData->timer.display.buttonPressed[buttonID] = isUp ? BUTTON_UP : BUTTON_DOWN;
    appData->buttonUpdatePending = TRUE;
}

void UpdateButtonDir(PoketchKitchenTimer *appData, u32 buttonID, enum ButtonDir buttonDir)
{
    if (appData->timer.buttonUnpressed[buttonID]) {
        appData->timer.display.buttonPressed[buttonID] = buttonDir;
        appData->buttonUpdatePending = TRUE;
    }
}

void SaveTimerData(PoketchKitchenTimer *appData, KitchenTimerData *timer)
{
    timer->display.beatingHandPosition = PoketchKitchenTimerGraphics_GetBeatingHandsPosition(appData->graphics);
    PoketchMemory_Write32(appData->appID, timer, sizeof(KitchenTimerData));
}

void LoadTimerData(PoketchKitchenTimer *appData)
{
    if (PoketchMemory_Read32(appData->appID, &appData->timer, sizeof(KitchenTimerData))) {
        if (appData->timer.savedState == STATE_TIMER_RUNNING) {
            UpdateElapsedTime(appData);

            if (CheckTimerNotTickingDown(appData)) {
                appData->timer.savedState = STATE_TIMER_SOUNDING;
                appData->timer.display.editingActive = FALSE;
                appData->timer.display.handPositions = 2;
            }
        }
    } else {
        InitTimerData(appData);
    }
}

void InitTimerData(PoketchKitchenTimer *appData)
{
    appData->timer.savedState = STATE_EDIT_TIMER;
    appData->timer.display.minutesTensDigit = 0;
    appData->timer.display.minutesOnesDigit = 0;
    appData->timer.display.secondsTensDigit = 0;
    appData->timer.display.secondsOnesDigit = 0;
    appData->timer.display.editingActive = TRUE;
    appData->timer.display.handPositions = 0;
    appData->timer.display.beatingHandPosition = 0;

    ResetButtonPositions(appData);
    UpdateButtonPosition(appData, BUTTON_STOP, FALSE);
}

BOOL Init(PoketchKitchenTimer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchKitchenTimer *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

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
