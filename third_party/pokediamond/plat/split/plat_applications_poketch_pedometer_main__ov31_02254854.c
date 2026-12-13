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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchPedometer *pedometer = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchPedometer));

    if (pedometer != NULL) {
        if (Init(pedometer, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, pedometer, 1) != NULL) {
                *appData = pedometer;
                return TRUE;
            }
        }

        Heap_Free(pedometer);
    }

    return FALSE;
}

BOOL Init(PoketchPedometer *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Free(PoketchPedometer *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchPedometer *appData, enum PedometerState newState);

BOOL State_LoadApp(PoketchPedometer *appData);

BOOL State_UpdateApp(PoketchPedometer *appData);

BOOL State_UnloadApp(PoketchPedometer *appData);
