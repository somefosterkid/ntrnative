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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchTrainerCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchTrainerCounter *appData);
void Exit(void *appData);
void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchTrainerCounter *appData, enum TrainerCounterState newState);
BOOL State_LoadApp(PoketchTrainerCounter *appData);
BOOL State_UpdateApp(PoketchTrainerCounter *appData);
BOOL State_UnloadApp(PoketchTrainerCounter *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchTrainerCounter *trainerCounter = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchTrainerCounter));

    if (trainerCounter != NULL) {
        if (Init(trainerCounter, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, trainerCounter, 1) != NULL) {
                *appData = trainerCounter;
                return TRUE;
            }
        }

        Heap_Free(trainerCounter);
    }

    return FALSE;
}

BOOL Init(PoketchTrainerCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchTrainerCounter *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void ChangeState(PoketchTrainerCounter *appData, enum TrainerCounterState newState);

BOOL State_LoadApp(PoketchTrainerCounter *appData);

BOOL State_UpdateApp(PoketchTrainerCounter *appData);

BOOL State_UnloadApp(PoketchTrainerCounter *appData);
