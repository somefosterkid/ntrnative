#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/link_searcher/graphics.h"
#include "applications/poketch/poketch_system.h"
#include "field/field_system.h"

#include "bg_window.h"
#include "comm_manager.h"
#include "communication_system.h"
#include "heap.h"
#include "map_header.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"
#include "unk_02033200.h"

#include "res/sound/pl_sound_data.naix"

#define COMM_STATE_IDLE      0
#define COMM_STATE_SEARCHING 1
#define COMM_STATE_CONNECTED 2
#define COMM_STATE_CLOSE     3

typedef struct PoketchLinkSearcher {
    u8 state;
    u8 subState;
    u8 shouldExit;
    LinkResults results;
    LinkSearcherGraphics *graphics;
    PoketchSystem *poketchSys;
    u32 subStateTimer;
    u8 commState;
    u8 killCommSys;
} PoketchLinkSearcher;

typedef BOOL (*StateFunc)(PoketchLinkSearcher *);

enum LinkSearcherState {
    STATE_LOAD_APP = 0,
    STATE_INTRO_SCREEN,
    STATE_SHOW_RESULTS,
    STATE_UNUSABLE_ERROR,
    STATE_DONT_MOVE_ERROR,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchLinkSearcher *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchLinkSearcher *appData);
void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchLinkSearcher *appData, enum LinkSearcherState newState);
BOOL State_LoadApp(PoketchLinkSearcher *appData);
BOOL State_OnIntroScreen(PoketchLinkSearcher *appData);
BOOL State_ShowResults(PoketchLinkSearcher *appData);
BOOL State_UnusableError(PoketchLinkSearcher *appData);
BOOL State_DontMoveError(PoketchLinkSearcher *appData);
BOOL State_UnloadApp(PoketchLinkSearcher *appData);

BOOL CheckPlayerMoving(PoketchLinkSearcher *appData);
BOOL ScreenIsPressed(PoketchLinkSearcher *appData);
BOOL UpdateLinkSearchResults(PoketchLinkSearcher *appData);
void UpdateCommState(PoketchLinkSearcher *appData);
void StartLinkSearch(PoketchLinkSearcher *appData);
BOOL LinkResultsReady(PoketchLinkSearcher *appData);
void StopLinkSearch(PoketchLinkSearcher *appData);
BOOL CommStateIdle(PoketchLinkSearcher *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchLinkSearcher *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchLinkSearcher *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchLinkSearcher *appData, enum LinkSearcherState newState);

BOOL State_LoadApp(PoketchLinkSearcher *appData);

BOOL State_OnIntroScreen(PoketchLinkSearcher *appData);

BOOL State_ShowResults(PoketchLinkSearcher *appData);

BOOL CheckPlayerMoving(PoketchLinkSearcher *appData);

BOOL State_UnusableError(PoketchLinkSearcher *appData);

BOOL State_DontMoveError(PoketchLinkSearcher *appData);

BOOL State_UnloadApp(PoketchLinkSearcher *appData);

BOOL ScreenIsPressed(PoketchLinkSearcher *appData);

BOOL UpdateLinkSearchResults(PoketchLinkSearcher *appData);

void UpdateCommState(PoketchLinkSearcher *appData)
{
    switch (appData->commState) {
    case COMM_STATE_IDLE:
        break;
    case COMM_STATE_SEARCHING:
        if (CommManager_IsPoketchSearching()) {
            appData->commState = COMM_STATE_CONNECTED;
        }
        break;
    case COMM_STATE_CONNECTED:
        if (appData->killCommSys) {
            CommManager_EndPoketchLinkSearch();
            appData->killCommSys = FALSE;
            appData->commState = COMM_STATE_CLOSE;
        }
        break;
    case COMM_STATE_CLOSE:
        if (!CommSys_IsInitialized()) {
            appData->commState = COMM_STATE_IDLE;
        }
        break;
    }
}

void StartLinkSearch(PoketchLinkSearcher *appData)
{
    if (appData->commState == COMM_STATE_IDLE) {
        CommManager_InitializePoketchLinkSearch(PoketchSystem_GetSaveData(appData->poketchSys));
        appData->commState = COMM_STATE_SEARCHING;
    }
}

BOOL LinkResultsReady(PoketchLinkSearcher *appData)
{
    return appData->commState == COMM_STATE_CONNECTED;
}

void StopLinkSearch(PoketchLinkSearcher *appData)
{
    appData->killCommSys = TRUE;
}

BOOL CommStateIdle(PoketchLinkSearcher *appData)
{
    return appData->commState == COMM_STATE_IDLE;
}
