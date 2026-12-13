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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchKitchenTimer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchKitchenTimer *appData);
static void Exit(void *appData);
static void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

static void ResetButtonPositions(PoketchKitchenTimer *appData);
static void UpdateButtonPosition(PoketchKitchenTimer *appData, u32 buttonID, BOOL isUp);
static void UpdateButtonDir(PoketchKitchenTimer *appData, u32 buttonID, enum ButtonDir buttonDir);
static void SaveTimerData(PoketchKitchenTimer *appData, KitchenTimerData *timer);
static void LoadTimerData(PoketchKitchenTimer *appData);
static void InitTimerData(PoketchKitchenTimer *appData);

void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchKitchenTimer *appData, enum KitchenTimerState newState);
static BOOL State_LoadApp(PoketchKitchenTimer *appData);
static BOOL State_EditTimer(PoketchKitchenTimer *appData);
static BOOL State_TimerRunning(PoketchKitchenTimer *appData);
static BOOL State_TimerPaused(PoketchKitchenTimer *appData);
static BOOL State_TimerSounding(PoketchKitchenTimer *appData);
static BOOL State_SoundingPaused(PoketchKitchenTimer *appData);
static BOOL State_UnloadApp(PoketchKitchenTimer *appData);

static u64 StartTimer(PoketchKitchenTimer *appData);
static void PauseTimer(PoketchKitchenTimer *appData);
static void ResumeTimer(PoketchKitchenTimer *appData);
static BOOL CheckTimerNotTickingDown(PoketchKitchenTimer *appData);
static BOOL UpdateElapsedTime(PoketchKitchenTimer *appData);
static void ResetTimer(PoketchKitchenTimer *appData);
static void UpdateDisplayDigits(PoketchKitchenTimer *appData, u64 totalSeconds);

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

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_EditTimer,
        State_TimerRunning,
        State_TimerPaused,
        State_TimerSounding,
        State_SoundingPaused,
        State_UnloadApp
    };

    PoketchKitchenTimer *kitchenTimer = appData;

    if (kitchenTimer->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(kitchenTimer->poketchSys, kitchenTimer->buttonManager);

        if (kitchenTimer->buttonUpdatePending) {
            PoketchKitchenTimerGraphics_StartTask(kitchenTimer->graphics, KITCHEN_TIMER_GRAPHICS_UPDATE_BUTTONS);
            kitchenTimer->buttonUpdatePending = FALSE;
        }

        if (stateFuncs[kitchenTimer->state](kitchenTimer)) {
            Free(kitchenTimer);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(kitchenTimer->poketchSys);
        }
    }
}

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
