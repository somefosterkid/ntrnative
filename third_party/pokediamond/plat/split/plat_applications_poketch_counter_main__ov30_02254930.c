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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchCounter *appData);
static void Exit(void *appData);
static void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchCounter *appData, enum CounterState newState);
static BOOL State_LoadApp(PoketchCounter *appData);
static BOOL State_UpdateApp(PoketchCounter *appData);
static BOOL State_UnloadApp(PoketchCounter *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Free(PoketchCounter *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchCounter *counter = appData;

    if (counter->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(counter->poketchSys, counter->buttonManager);

        if (stateFuncs[counter->state](counter)) {
            Free(counter);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(counter->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchCounter *appData, enum CounterState newState);

BOOL State_LoadApp(PoketchCounter *appData);

BOOL State_UpdateApp(PoketchCounter *appData);

BOOL State_UnloadApp(PoketchCounter *appData);
