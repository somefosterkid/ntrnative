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
#include "dpcall/ReleaseMonLock.h"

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
static void Free(PoketchPartyStatus *appData);
static void Exit(void *appData);

static void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchPartyStatus *appData, u32 newState);
static BOOL State_LoadApp(PoketchPartyStatus *appData);
static BOOL State_UpdateApp(PoketchPartyStatus *appData);
static BOOL State_UnloadApp(PoketchPartyStatus *appData);
void GetPartyMonInfo(PartyStatus *data, Party *playerParty);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchPartyStatus *partyStatus, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchPartyStatus *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchPartyStatus *appData, u32 state);

BOOL State_LoadApp(PoketchPartyStatus *appData);

BOOL State_UpdateApp(PoketchPartyStatus *appData);

BOOL State_UnloadApp(PoketchPartyStatus *appData);

void GetPartyMonInfo(PartyStatus *data, Party *party)
{
    Pokemon *mon;
    BOOL decrypted;

    data->partyCount = Party_GetCurrentCount(party);

    for (int i = 0; i < data->partyCount; i++) {
        mon = Party_GetPokemonBySlotIndex(party, i);
        decrypted = Pokemon_EnterDecryptionContext(mon);

        data->mons[i].iconSpriteIndex = BoxPokemon_IconSpriteIndex((const BoxPokemon *)mon);
        data->mons[i].species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
        data->mons[i].currentHp = Pokemon_GetValue(mon, 0xa2, NULL);
        data->mons[i].maxHp = Pokemon_GetValue(mon, 0xa3, NULL);
        data->mons[i].heldItem = Pokemon_GetValue(mon, MON_DATA_HELD_ITEM, NULL);
        data->mons[i].hasStatus = Pokemon_GetValue(mon, 0x9f, NULL) != 0;
        data->mons[i].isEgg = Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL);
        data->mons[i].form = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);

        ReleaseMonLock(mon, decrypted);
    }
}
