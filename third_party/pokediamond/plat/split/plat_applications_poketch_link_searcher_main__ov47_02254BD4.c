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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchLinkSearcher *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static void Free(PoketchLinkSearcher *appData);
static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchLinkSearcher *appData, enum LinkSearcherState newState);
static BOOL State_LoadApp(PoketchLinkSearcher *appData);
static BOOL State_OnIntroScreen(PoketchLinkSearcher *appData);
static BOOL State_ShowResults(PoketchLinkSearcher *appData);
static BOOL State_UnusableError(PoketchLinkSearcher *appData);
static BOOL State_DontMoveError(PoketchLinkSearcher *appData);
static BOOL State_UnloadApp(PoketchLinkSearcher *appData);

static BOOL CheckPlayerMoving(PoketchLinkSearcher *appData);
BOOL ScreenIsPressed(PoketchLinkSearcher *appData);
BOOL UpdateLinkSearchResults(PoketchLinkSearcher *appData);
static void UpdateCommState(PoketchLinkSearcher *appData);
static void StartLinkSearch(PoketchLinkSearcher *appData);
static BOOL LinkResultsReady(PoketchLinkSearcher *appData);
static void StopLinkSearch(PoketchLinkSearcher *appData);
static BOOL CommStateIdle(PoketchLinkSearcher *appData);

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

BOOL ScreenIsPressed(PoketchLinkSearcher *appData)
{
    if (!PoketechSystem_IsRunningTask(appData->poketchSys)) {
        u32 x, y;

        if (TouchScreen_GetTapState(&x, &y)) {
            if (INSIDE_POKETCH_SCREEN(x, y)) {
                return TRUE;
            }
        }
    }

    return FALSE;
}

BOOL UpdateLinkSearchResults(PoketchLinkSearcher *appData)
{
    static const u8 sUnionRoomLinkIDs[] = {
        9, 13, 7, 18, 26
    };
    static const u8 sUndergroundIDs[] = {
        10
    };
    static const u8 sColosseumIDs[] = {
        1, 2, 3, 4, 5
    };
    static const u8 sOtherLinksLinkIDs[] = {
        0, 6, 8, 11, 12, 14, 16, 27, 28, 30, 31, 32
    };
    static const struct {
        const u8 *linkIDs;
        u32 numElems;
    } linkTypes[] = {
        { sUnionRoomLinkIDs, NELEMS(sUnionRoomLinkIDs) },
        { sUndergroundIDs, NELEMS(sUndergroundIDs) },
        { sColosseumIDs, NELEMS(sColosseumIDs) },
        { sOtherLinksLinkIDs, NELEMS(sOtherLinksLinkIDs) }
    };
    int i;
    BOOL updated = FALSE;

    for (i = 0; i < NELEMS(linkTypes); i++) {
        int j, hits;

        for (j = 0, hits = 0; j < linkTypes[i].numElems; j++) {
            hits += sub_02034120(linkTypes[i].linkIDs[j]);
        }

        if (hits != appData->results.results[i]) {
            appData->results.results[i] = hits;
            updated = TRUE;
        }
    }

    return updated;
}

void UpdateCommState(PoketchLinkSearcher *appData);

void StartLinkSearch(PoketchLinkSearcher *appData);

BOOL LinkResultsReady(PoketchLinkSearcher *appData);

void StopLinkSearch(PoketchLinkSearcher *appData);

BOOL CommStateIdle(PoketchLinkSearcher *appData);
