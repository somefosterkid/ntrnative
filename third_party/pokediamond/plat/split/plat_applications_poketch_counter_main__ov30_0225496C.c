#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/counter/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch_memory.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchCounter {
    u8 state;
    u8 subState;
    u8 shouldExit;
    u32 appID;
    CounterData counterData;
    CounterGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    enum ButtonManagerState buttonState;
} PoketchCounter;

typedef BOOL (*StateFunc)(PoketchCounter *);

enum CounterState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchCounter *appData);
void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchCounter *appData, enum CounterState newState);
BOOL State_LoadApp(PoketchCounter *appData);
BOOL State_UpdateApp(PoketchCounter *appData);
BOOL State_UnloadApp(PoketchCounter *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Free(PoketchCounter *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchCounter *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchCounter *appData, enum CounterState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchCounter *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchCounterGraphics_TaskIsNotActive(appData->graphics, COUNTER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchCounter *appData)
{
    CounterData *counterState = &appData->counterData;

    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            counterState->buttonPosition = COUNTER_BUTTON_PRESSED;
            PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_UPDATE_BUTTON);
            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            appData->subState++;
        }
        break;
    case 1:
        if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
            counterState->buttonPosition = COUNTER_BUTTON_UNPRESSED;
            PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_UPDATE_BUTTON);
            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            appData->subState = 0;
            break;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
            counterState->buttonPosition = COUNTER_BUTTON_UNPRESSED;

            if (++counterState->value > 9999) {
                counterState->value = 0;
            }

            PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_UPDATE_BUTTON);
            PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_UPDATE_VALUE);
            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            appData->subState = 0;
            break;
        }
        break;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchCounter *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchCounterGraphics_StartTask(appData->graphics, COUNTER_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchCounterGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
