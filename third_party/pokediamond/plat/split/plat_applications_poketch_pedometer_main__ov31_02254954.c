#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/pedometer/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchPedometer {
    u8 state;
    u8 subState;
    u8 shouldExit;
    PedometerData pedometerData;
    PedometerGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    enum ButtonManagerState buttonState;
    Poketch *poketch;
} PoketchPedometer;

typedef BOOL (*StateFunc)(PoketchPedometer *);

enum PedometerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchPedometer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchPedometer *appData);
void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchPedometer *appData, enum PedometerState newState);
BOOL State_LoadApp(PoketchPedometer *appData);
BOOL State_UpdateApp(PoketchPedometer *appData);
BOOL State_UnloadApp(PoketchPedometer *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchPedometer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Free(PoketchPedometer *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchPedometer *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchPedometer *appData, enum PedometerState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchPedometer *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchPedometerGraphics_TaskIsNotActive(appData->graphics, PEDOMETER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchPedometer *appData)
{
    PedometerData *pedometerData = &appData->pedometerData;

    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            pedometerData->buttonPosition = PEDOMETER_BUTTON_PRESSED;
            PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_UPDATE_BUTTON);
            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            appData->subState++;
            break;
        }

        if (PoketchSystem_PedometerUpdated(appData->poketchSys)) {
            pedometerData->steps = Poketch_StepCount(appData->poketch);
            PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_UPDATE_VALUE);
            break;
        }
        break;
    case 1:
        if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
            pedometerData->buttonPosition = PEDOMETER_BUTTON_UNPRESSED;

            PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_UPDATE_BUTTON);

            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            appData->subState = 0;
            break;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
            pedometerData->buttonPosition = PEDOMETER_BUTTON_UNPRESSED;
            pedometerData->steps = 0;

            Poketch_SetStepCount(appData->poketch, 0);

            PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_UPDATE_BUTTON);
            PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_UPDATE_VALUE);

            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            appData->subState = 0;
            break;
        }
        break;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchPedometer *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchPedometerGraphics_StartTask(appData->graphics, PEDOMETER_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchPedometerGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
