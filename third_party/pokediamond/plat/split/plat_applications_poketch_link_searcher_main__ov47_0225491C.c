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

void Exit(void *appData)
{
    ((PoketchLinkSearcher *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchLinkSearcher *appData, enum LinkSearcherState newState)
{
    if (!appData->shouldExit) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchLinkSearcher *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchLinkSearcherGraphics_TaskIsNotActive(appData->graphics, LINK_SEARCHER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_INTRO_SCREEN);
        }
        break;
    }

    return FALSE;
}

BOOL State_OnIntroScreen(PoketchLinkSearcher *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    if (appData->subState == 0 && ScreenIsPressed(appData)) {
        if (CommStateIdle(appData)) {
            FieldSystem *fieldSystem = PoketchSystem_GetFieldSystem(appData->poketchSys);

            PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_SEARCHING);

            if (MapHeader_IsPokemonCenter2(fieldSystem->location->mapHeaderID)) {
                ChangeState(appData, STATE_UNUSABLE_ERROR);
            } else {
                ChangeState(appData, STATE_SHOW_RESULTS);
            }
        } else {
            PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
        }
    }

    return FALSE;
}

BOOL State_ShowResults(PoketchLinkSearcher *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        StartLinkSearch(appData);
        appData->subStateTimer = 0;
        appData->subState++;
        break;
    case 1:
        if (CheckPlayerMoving(appData)) {
            ChangeState(appData, STATE_DONT_MOVE_ERROR);
            return FALSE;
        }

        if (appData->subStateTimer < 60) {
            appData->subStateTimer++;
        }

        if (LinkResultsReady(appData) && appData->subStateTimer >= 60) {
            UpdateLinkSearchResults(appData);
            PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_RESULTS);
            appData->subStateTimer = 0;
            appData->subState++;
        }
        break;
    case 2:
        if (CheckPlayerMoving(appData) || ScreenIsPressed(appData)) {
            StopLinkSearch(appData);
            PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_INTRO);
            ChangeState(appData, STATE_INTRO_SCREEN);
            return FALSE;
        }

        if (++appData->subStateTimer >= 30) {
            appData->subStateTimer = 0;

            if (UpdateLinkSearchResults(appData)) {
                PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_RESULTS);
            }
        }
        break;
    }

    return FALSE;
}

BOOL CheckPlayerMoving(PoketchLinkSearcher *appData)
{
    if (PoketechSystem_IsRunningTask(appData->poketchSys)) {
        return TRUE;
    }

    if (PoketchSystem_IsPlayerMoving(appData->poketchSys)) {
        return TRUE;
    }

    return FALSE;
}

BOOL State_UnusableError(PoketchLinkSearcher *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        appData->subStateTimer = 0;
        appData->subState++;
    case 1:
        if (++appData->subStateTimer >= 60) {
            PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_UNUSABLE);
            appData->subState++;
        }
        break;
    case 2:
        if (ScreenIsPressed(appData)) {
            PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_INTRO);
            ChangeState(appData, STATE_INTRO_SCREEN);
        }
        break;
    }

    return FALSE;
}

BOOL State_DontMoveError(PoketchLinkSearcher *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        StopLinkSearch(appData);
        PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_DONT_MOVE);
        appData->subState++;
        break;
    case 1:
        if (ScreenIsPressed(appData)) {
            PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_INTRO);
            ChangeState(appData, STATE_INTRO_SCREEN);
        }
        break;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchLinkSearcher *appData)
{
    switch (appData->subState) {
    case 0:
        StopLinkSearch(appData);
        appData->subState++;
    case 1:
        if (CommStateIdle(appData)) {
            PoketchLinkSearcherGraphics_StartTask(appData->graphics, LINK_SEARCHER_GRAPHICS_FREE);
            appData->subState++;
        }
        break;
    case 2:
        if (PoketchLinkSearcherGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

BOOL ScreenIsPressed(PoketchLinkSearcher *appData);

BOOL UpdateLinkSearchResults(PoketchLinkSearcher *appData);

void UpdateCommState(PoketchLinkSearcher *appData);

void StartLinkSearch(PoketchLinkSearcher *appData);

BOOL LinkResultsReady(PoketchLinkSearcher *appData);

void StopLinkSearch(PoketchLinkSearcher *appData);

BOOL CommStateIdle(PoketchLinkSearcher *appData);
