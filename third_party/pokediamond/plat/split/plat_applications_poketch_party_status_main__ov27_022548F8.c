#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/party_status/graphics.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchPartyStatus {
    u8 state;
    u8 subState;
    u8 shouldExit;
    PartyStatus partyData;
    PartyStatusGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchPartyStatus;

typedef BOOL (*StateFunc)(PoketchPartyStatus *);

enum PartyStatusState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchPartyStatus *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchPartyStatus *appData);
static void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchPartyStatus *appData, u32 newState);
static BOOL State_LoadApp(PoketchPartyStatus *appData);
static BOOL State_UpdateApp(PoketchPartyStatus *appData);
static BOOL State_UnloadApp(PoketchPartyStatus *appData);
static void GetPartyMonInfo(PartyStatus *data, Party *playerParty);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchPartyStatus *partyStatus, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchPartyStatus *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchPartyStatus *data = appData;

    if (data->state < NELEMS(stateFuncs)) {
        if (stateFuncs[data->state](data)) {
            Free(data);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(data->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchPartyStatus *appData, u32 state);

BOOL State_LoadApp(PoketchPartyStatus *appData);

BOOL State_UpdateApp(PoketchPartyStatus *appData);

BOOL State_UnloadApp(PoketchPartyStatus *appData);

void GetPartyMonInfo(PartyStatus *data, Party *party);
