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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchPartyStatus *partyStatus, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchPartyStatus *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchPartyStatus *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchPartyStatus *appData, u32 state)
{
    if (appData->shouldExit == FALSE) {
        appData->state = state;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchPartyStatus *appData)
{
    switch (appData->subState) {
    case 0:
        PartyStatusGraphics_StartTask(appData->graphics, PARTY_STATUS_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PartyStatusGraphics_TaskIsNotActive(appData->graphics, PARTY_STATUS_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchPartyStatus *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    if (PartyStatusGraphics_TaskIsNotActive(appData->graphics, 2)) {
        appData->partyData.screenTouched = PoketchSystem_GetDisplayHeldCoords(&appData->partyData.touchX, &appData->partyData.touchY);

        if (appData->partyData.screenTouched) {
            appData->partyData.screenTapped = TouchScreen_Tapped();

            if (appData->partyData.screenTapped) {
                u32 slot = PoketchPartyStatusGraphics_CheckTouchingMon(appData->partyData.touchX, appData->partyData.touchY, appData->partyData.partyCount);

                if (slot >= appData->partyData.partyCount) { // Tapped the screen but not any mon icons
                    GetPartyMonInfo(&appData->partyData, SaveData_GetParty(PoketchSystem_GetSaveData(appData->poketchSys)));
                    PartyStatusGraphics_StartTask(appData->graphics, PARTY_STATUS_GRAPHICS_REFRESH);
                }
            }

            return FALSE;
        }
    }

    appData->partyData.touchX = 0;
    appData->partyData.touchY = 0;
    appData->partyData.screenTapped = FALSE;

    return FALSE;
}

BOOL State_UnloadApp(PoketchPartyStatus *appData)
{
    switch (appData->subState) {
    case 0:
        PartyStatusGraphics_StartTask(appData->graphics, PARTY_STATUS_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PartyStatusGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

void GetPartyMonInfo(PartyStatus *data, Party *party);
