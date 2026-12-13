#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/trainer_counter/graphics.h"
#include "field/field_system_decl.h"
#include "overlay006/radar_chain_records.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchTrainerCounter {
    u8 state;
    u8 subState;
    u8 shouldExit;
    TrainerCounterData chainData;
    TrainerCounterGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    enum ButtonManagerState buttonState;
    u32 pressedIcon;
} PoketchTrainerCounter;

typedef BOOL (*StateFunc)(PoketchTrainerCounter *);

enum TrainerCounterState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchTrainerCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchTrainerCounter *appData);
static void Exit(void *appData);
static void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchTrainerCounter *appData, enum TrainerCounterState newState);
static BOOL State_LoadApp(PoketchTrainerCounter *appData);
static BOOL State_UpdateApp(PoketchTrainerCounter *appData);
static BOOL State_UnloadApp(PoketchTrainerCounter *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchTrainerCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchTrainerCounter *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchTrainerCounter *trainerCounter = appData;

    if (trainerCounter->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(trainerCounter->poketchSys, trainerCounter->buttonManager);

        if (stateFuncs[trainerCounter->state](trainerCounter)) {
            Free(trainerCounter);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(trainerCounter->poketchSys);
        }
    }
}

void Exit(void *appData);

void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void ChangeState(PoketchTrainerCounter *appData, enum TrainerCounterState newState);

BOOL State_LoadApp(PoketchTrainerCounter *appData);

BOOL State_UpdateApp(PoketchTrainerCounter *appData);

BOOL State_UnloadApp(PoketchTrainerCounter *appData);
