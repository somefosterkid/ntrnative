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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchMatchupChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchMatchupChecker *appData);
void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchMatchupChecker *appData, enum MatchupCheckerState newState);
BOOL State_LoadApp(PoketchMatchupChecker *appData);
BOOL State_UpdateApp(PoketchMatchupChecker *appData);
BOOL State_UnloadApp(PoketchMatchupChecker *appData);

BOOL UpdateLeftMon(PoketchMatchupChecker *appData);
BOOL UpdateRightMon(PoketchMatchupChecker *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchMatchupChecker *matchupChecker = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchMatchupChecker));

    if (matchupChecker != NULL) {
        if (Init(matchupChecker, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, matchupChecker, 1) != NULL) {
                *appData = matchupChecker;
                return TRUE;
            }
        }

        Heap_Free(matchupChecker);
    }

    return FALSE;
}

BOOL Init(PoketchMatchupChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchMatchupChecker *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchMatchupChecker *appData, enum MatchupCheckerState newState);

BOOL State_LoadApp(PoketchMatchupChecker *appData);

BOOL State_UpdateApp(PoketchMatchupChecker *appData);

BOOL UpdateLeftMon(PoketchMatchupChecker *appData);

BOOL UpdateRightMon(PoketchMatchupChecker *appData);

BOOL State_UnloadApp(PoketchMatchupChecker *appData);
