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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchPedometer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static void Free(PoketchPedometer *appData);
static void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchPedometer *appData, enum PedometerState newState);
static BOOL State_LoadApp(PoketchPedometer *appData);
static BOOL State_UpdateApp(PoketchPedometer *appData);
static BOOL State_UnloadApp(PoketchPedometer *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchPedometer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    static const TouchScreenRect buttonHitBox[] = {
        { .rect = { .top = 100, .bottom = 156, .left = 82, .right = 146 } },
    };

    appData->poketchSys = poketchSys;
    appData->poketch = PoketchSystem_GetPoketchData(poketchSys);
    appData->pedometerData.buttonPosition = PEDOMETER_BUTTON_UNPRESSED;
    appData->pedometerData.steps = Poketch_StepCount(appData->poketch);

    if (PoketchPedometerGraphics_New(&appData->graphics, &appData->pedometerData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->buttonManager = PoketchButtonManager_New(buttonHitBox, NELEMS(buttonHitBox), ButtonCallback, appData, HEAP_ID_POKETCH_APP);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;

        return TRUE;
    }

    return FALSE;
}

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Free(PoketchPedometer *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchPedometer *appData, enum PedometerState newState);

BOOL State_LoadApp(PoketchPedometer *appData);

BOOL State_UpdateApp(PoketchPedometer *appData);

BOOL State_UnloadApp(PoketchPedometer *appData);
