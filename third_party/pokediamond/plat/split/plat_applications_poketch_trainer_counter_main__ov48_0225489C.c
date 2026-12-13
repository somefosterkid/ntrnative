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
BOOL Init(PoketchTrainerCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static void Free(PoketchTrainerCounter *appData);
static void Exit(void *appData);
void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchTrainerCounter *appData, enum TrainerCounterState newState);
static BOOL State_LoadApp(PoketchTrainerCounter *appData);
static BOOL State_UpdateApp(PoketchTrainerCounter *appData);
static BOOL State_UnloadApp(PoketchTrainerCounter *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchTrainerCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    static const TouchScreenRect sMonHitboxes[] = {
        { .rect = { .top = 62, .bottom = 98, .left = 88, .right = 136 } },
        { .rect = { .top = 78, .bottom = 114, .left = 152, .right = 200 } },
        { .rect = { .top = 86, .bottom = 122, .left = 24, .right = 72 } }
    };

    FieldSystem *fieldSystem = PoketchSystem_GetFieldSystem(poketchSys);
    appData->chainData.activeChain = RadarChainRecords_GetActiveChain(fieldSystem);

    if (appData->chainData.activeChain) {
        appData->chainData.activeSpecies = GetRadarSpecies(fieldSystem);
    } else {
        appData->chainData.activeSpecies = SPECIES_NONE;
    }

    for (int i = 0; i < NUM_RADAR_RECORDS; i++) {
        appData->chainData.bestChains[i] = RadarChainRecords_GetChainCount(fieldSystem, i);
        appData->chainData.bestChainSpecies[i] = RadarChainRecords_GetSpecies(fieldSystem, i);
    }

    appData->chainData.bestChainsCount = RadarChainRecords_GetNumFilledSlots(fieldSystem);

    if (PoketchTrainerCounterGraphics_New(&appData->graphics, &appData->chainData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->buttonManager = PoketchButtonManager_New(sMonHitboxes, NELEMS(sMonHitboxes), TouchCallback, appData, HEAP_ID_POKETCH_APP);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->pressedIcon = 0;
        appData->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

void Free(PoketchTrainerCounter *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void ChangeState(PoketchTrainerCounter *appData, enum TrainerCounterState newState);

BOOL State_LoadApp(PoketchTrainerCounter *appData);

BOOL State_UpdateApp(PoketchTrainerCounter *appData);

BOOL State_UnloadApp(PoketchTrainerCounter *appData);
