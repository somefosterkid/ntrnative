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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchPartyStatus *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchPartyStatus *appData);
void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchPartyStatus *appData, u32 newState);
BOOL State_LoadApp(PoketchPartyStatus *appData);
BOOL State_UpdateApp(PoketchPartyStatus *appData);
BOOL State_UnloadApp(PoketchPartyStatus *appData);
void GetPartyMonInfo(PartyStatus *data, Party *playerParty);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchPartyStatus *partyStatus = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchPartyStatus));

    if (partyStatus != NULL) {
        if (Init(partyStatus, poketchSys, bgConfig, appID)
            && SysTask_Start(Task_Main, partyStatus, 1) != NULL) {
            *appData = partyStatus;
            return TRUE;
        }

        Heap_Free(partyStatus);
    }

    return FALSE;
}

BOOL Init(PoketchPartyStatus *partyStatus, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    if (PartyStatusGraphics_New(&partyStatus->graphics, &partyStatus->partyData, bgConfig)) {
        partyStatus->state = STATE_LOAD_APP;
        partyStatus->subState = 0;
        partyStatus->shouldExit = FALSE;

        GetPartyMonInfo(&partyStatus->partyData, SaveData_GetParty(PoketchSystem_GetSaveData(poketchSys)));

        partyStatus->partyData.screenTouched = FALSE;
        partyStatus->partyData.screenTapped = FALSE;
        partyStatus->partyData.touchX = 0;
        partyStatus->partyData.touchY = 0;
        partyStatus->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

void Free(PoketchPartyStatus *appData)
{
    PartyStatusGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchPartyStatus *appData, u32 state);

BOOL State_LoadApp(PoketchPartyStatus *appData);

BOOL State_UpdateApp(PoketchPartyStatus *appData);

BOOL State_UnloadApp(PoketchPartyStatus *appData);

void GetPartyMonInfo(PartyStatus *data, Party *party);
