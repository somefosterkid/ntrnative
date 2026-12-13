#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/friendship_checker/graphics.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "savedata.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchFriendshipChecker {
    u8 state;
    u8 subState;
    u8 shouldExit;
    FriendshipCheckerData friendshipCheckerData;
    FriendshipCheckerGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchFriendshipChecker;

typedef BOOL (*StateFunc)(PoketchFriendshipChecker *);

enum FriendshipCheckerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchFriendshipChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchFriendshipChecker *appData);
void Exit(void *appData);
u32 GetFriendshipLevel(u32 friendship);

void ChangeState(PoketchFriendshipChecker *appData, enum FriendshipCheckerState newState);
void Task_Main(SysTask *task, void *appData);
BOOL State_LoadApp(PoketchFriendshipChecker *appData);
BOOL State_UpdateApp(PoketchFriendshipChecker *appData);
BOOL State_UnloadApp(PoketchFriendshipChecker *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchFriendshipChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

u32 GetFriendshipLevel(u32 friendship);

void Free(PoketchFriendshipChecker *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchFriendshipChecker *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchFriendshipChecker *appData, enum FriendshipCheckerState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchFriendshipChecker *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchFriendshipCheckerGraphics_StartTask(appData->graphics, FRIENDSHIP_CHECKER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchFriendshipCheckerGraphics_TaskIsNotActive(appData->graphics, FRIENDSHIP_CHECKER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchFriendshipChecker *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    appData->friendshipCheckerData.screenHeld = PoketchSystem_GetDisplayHeldCoords(&appData->friendshipCheckerData.touchX, &appData->friendshipCheckerData.touchY);

    if (appData->friendshipCheckerData.screenHeld) {
        if (INSIDE_POKETCH_SCREEN(appData->friendshipCheckerData.touchX, appData->friendshipCheckerData.touchY)) {
            appData->friendshipCheckerData.screenTapped = TouchScreen_Tapped();
            return FALSE;
        }

        appData->friendshipCheckerData.screenHeld = FALSE;
    }

    appData->friendshipCheckerData.touchX = 0;
    appData->friendshipCheckerData.touchY = 0;
    appData->friendshipCheckerData.screenTapped = FALSE;

    return FALSE;
}

BOOL State_UnloadApp(PoketchFriendshipChecker *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchFriendshipCheckerGraphics_StartTask(appData->graphics, FRIENDSHIP_CHECKER_GRAPHICS_FREE);
        appData->subState++;
        break;

    case 1:
        if (PoketchFriendshipCheckerGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
