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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchFriendshipChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchFriendshipChecker *appData);
static void Exit(void *appData);
static u32 GetFriendshipLevel(u32 friendship);

static void ChangeState(PoketchFriendshipChecker *appData, enum FriendshipCheckerState newState);
void Task_Main(SysTask *task, void *appData);
static BOOL State_LoadApp(PoketchFriendshipChecker *appData);
static BOOL State_UpdateApp(PoketchFriendshipChecker *appData);
static BOOL State_UnloadApp(PoketchFriendshipChecker *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchFriendshipChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

u32 GetFriendshipLevel(u32 friendship);

void Free(PoketchFriendshipChecker *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp,
    };

    PoketchFriendshipChecker *friendshipChecker = appData;

    if (friendshipChecker->state < NELEMS(stateFuncs)) {
        if (stateFuncs[friendshipChecker->state](friendshipChecker)) {
            Free(friendshipChecker);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(friendshipChecker->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchFriendshipChecker *appData, enum FriendshipCheckerState newState);

BOOL State_LoadApp(PoketchFriendshipChecker *appData);

BOOL State_UpdateApp(PoketchFriendshipChecker *appData);

BOOL State_UnloadApp(PoketchFriendshipChecker *appData);
