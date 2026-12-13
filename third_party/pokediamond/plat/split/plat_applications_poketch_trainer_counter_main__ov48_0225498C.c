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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchTrainerCounter *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchTrainerCounter *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchTrainerCounter *)appData)->shouldExit = TRUE;
}

void TouchCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData)
{
    PoketchTrainerCounter *trainerCounter = appData;

    trainerCounter->pressedIcon = buttonID;
    trainerCounter->buttonState = buttonState;
}

void ChangeState(PoketchTrainerCounter *appData, enum TrainerCounterState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchTrainerCounter *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchTrainerCounterGraphics_StartTask(appData->graphics, TRAINER_COUNTER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchTrainerCounterGraphics_TaskIsNotActive(appData->graphics, TRAINER_COUNTER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchTrainerCounter *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    enum Species activeSpecies;

    FieldSystem *fieldSystem = PoketchSystem_GetFieldSystem(appData->poketchSys);
    appData->chainData.activeChain = RadarChainRecords_GetActiveChain(fieldSystem);

    if (appData->chainData.activeChain == 0) {
        activeSpecies = SPECIES_NONE;
    } else {
        activeSpecies = GetRadarSpecies(fieldSystem);
    }

    if (activeSpecies != appData->chainData.activeSpecies) {
        appData->chainData.activeSpecies = activeSpecies;
        PoketchTrainerCounterGraphics_StartTask(appData->graphics, TRAINER_COUNTER_GRAPHICS_REFRESH);
        return FALSE;
    }

    if (PoketchTrainerCounterGraphics_TaskIsNotActive(appData->graphics, TRAINER_COUNTER_GRAPHICS_PLAY_CRY)) {
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            if (appData->pressedIcon < appData->chainData.bestChainsCount) {
                int pressedPosition = appData->pressedIcon;

                if (appData->chainData.bestChains[pressedPosition]) {
                    appData->chainData.pressedIcon = pressedPosition;
                    PoketchTrainerCounterGraphics_StartTask(appData->graphics, TRAINER_COUNTER_GRAPHICS_PLAY_CRY);
                }
            }

            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        }
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchTrainerCounter *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchTrainerCounterGraphics_StartTask(appData->graphics, TRAINER_COUNTER_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchTrainerCounterGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
