#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "constants/pokemon.h"

#include "applications/poketch/matchup_checker/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"
#include "overlay005/daycare.h"

#include "bg_window.h"
#include "heap.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#include "res/sound/pl_sound_data.naix"

#define BUTTON_CHECK_MATCHUP    0
#define BUTTON_CHANGE_LEFT_MON  1
#define BUTTON_CHANGE_RIGHT_MON 2

typedef struct PoketchMatchupChecker {
    u8 state;
    u8 subState;
    u8 shouldExit;
    MatchupCheckerData matchupData;
    MatchupCheckerGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    u16 pressedButton;
    u16 buttonState;
    BoxPokemon *pokemon[MAX_PARTY_SIZE];
    BoxPokemon *boxMonPair[2];
} PoketchMatchupChecker;

typedef BOOL (*StateFunc)(PoketchMatchupChecker *);

enum MatchupCheckerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchMatchupChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchMatchupChecker *appData);
static void Exit(void *appData);
static void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchMatchupChecker *appData, enum MatchupCheckerState newState);
static BOOL State_LoadApp(PoketchMatchupChecker *appData);
static BOOL State_UpdateApp(PoketchMatchupChecker *appData);
static BOOL State_UnloadApp(PoketchMatchupChecker *appData);

static BOOL UpdateLeftMon(PoketchMatchupChecker *appData);
static BOOL UpdateRightMon(PoketchMatchupChecker *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchMatchupChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchMatchupChecker *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp,
    };

    PoketchMatchupChecker *matchupChecker = appData;

    if (matchupChecker->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(matchupChecker->poketchSys, matchupChecker->buttonManager);

        if (stateFuncs[matchupChecker->state](matchupChecker)) {
            Free(matchupChecker);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(matchupChecker->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchMatchupChecker *appData, enum MatchupCheckerState newState);

BOOL State_LoadApp(PoketchMatchupChecker *appData);

BOOL State_UpdateApp(PoketchMatchupChecker *appData);

BOOL UpdateLeftMon(PoketchMatchupChecker *appData);

BOOL UpdateRightMon(PoketchMatchupChecker *appData);

BOOL State_UnloadApp(PoketchMatchupChecker *appData);
