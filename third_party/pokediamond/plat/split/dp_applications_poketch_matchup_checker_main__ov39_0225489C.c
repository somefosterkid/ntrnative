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

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL ov39_0225489C(PoketchMatchupChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

extern const TouchScreenRect sHitboxes[3];

BOOL ov39_0225489C(PoketchMatchupChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    Party *party = SaveData_GetParty(PoketchSystem_GetSaveData(poketchSys));
    int i;

    appData->matchupData.partySize = Party_GetCurrentCount(party);

    for (i = 0; i < appData->matchupData.partySize; i++) {
        Pokemon *mon = Party_GetPokemonBySlotIndex(party, i);

        appData->matchupData.spriteIndices[i] = BoxPokemon_IconSpriteIndex((const BoxPokemon *)mon);
        appData->matchupData.species[i] = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
        appData->matchupData.forms[i] = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);
        appData->pokemon[i] = (BoxPokemon *)mon;
    }

    appData->matchupData.leftMonIdx = 0;
    appData->matchupData.rightMonIdx = appData->matchupData.partySize > 1 ? 1 : 0;

    if (PoketchMatchupCheckerGraphics_New(&appData->graphics, &appData->matchupData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->buttonManager = PoketchButtonManager_New(sHitboxes, NELEMS(sHitboxes), ButtonCallback, appData, HEAP_ID_POKETCH_APP);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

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
