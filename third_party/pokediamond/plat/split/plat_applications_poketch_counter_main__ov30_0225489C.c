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
BOOL Init(PoketchCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static void Free(PoketchCounter *appData);
static void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchCounter *appData, enum CounterState newState);
static BOOL State_LoadApp(PoketchCounter *appData);
static BOOL State_UpdateApp(PoketchCounter *appData);
static BOOL State_UnloadApp(PoketchCounter *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    static const TouchScreenRect sButtonHitBox[] = {
        { .rect = { .top = 100, .bottom = 156, .left = 82, .right = 146 } },
    };

    appData->counterData.buttonPosition = COUNTER_BUTTON_UNPRESSED;

    if (PoketchMemory_Read32(appID, &appData->counterData.value, sizeof(u32)) == FALSE) {
        appData->counterData.value = 0;
    }

    appData->appID = appID;

    if (PoketchCounterGraphics_New(&appData->graphics, &appData->counterData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->buttonManager = PoketchButtonManager_New(sButtonHitBox, NELEMS(sButtonHitBox), ButtonCallback, appData, HEAP_ID_POKETCH_APP);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->poketchSys = poketchSys;

        return TRUE;
    }
    return FALSE;
}

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Free(PoketchCounter *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchCounter *appData, enum CounterState newState);

BOOL State_LoadApp(PoketchCounter *appData);

BOOL State_UpdateApp(PoketchCounter *appData);

BOOL State_UnloadApp(PoketchCounter *appData);
