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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchFriendshipChecker *friendshipChecker = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchFriendshipChecker));

    if (friendshipChecker != NULL) {
        if (Init(friendshipChecker, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, friendshipChecker, 1) != NULL) {
                *appData = friendshipChecker;
                return TRUE;
            }
        }

        Heap_Free(friendshipChecker);
    }

    return FALSE;
}

BOOL Init(PoketchFriendshipChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    if (PoketchFriendshipCheckerGraphics_New(&appData->graphics, &appData->friendshipCheckerData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->poketchSys = poketchSys;

        Party *party = SaveData_GetParty(SaveData_Ptr());
        Pokemon *mon;
        int friendshipLevel;
        int slot;

        slot = 0;
        appData->friendshipCheckerData.monCount = Party_GetCurrentCount(party);

        for (int i = 0; i < appData->friendshipCheckerData.monCount; i++) {
            mon = Party_GetPokemonBySlotIndex(party, i);

            if (Pokemon_GetValue(mon, MON_DATA_IS_EGG, NULL) == 0) {
                appData->friendshipCheckerData.party[slot].species = Pokemon_GetValue(mon, MON_DATA_SPECIES, NULL);
                appData->friendshipCheckerData.party[slot].form = Pokemon_GetValue(mon, MON_DATA_FORM, NULL);
                appData->friendshipCheckerData.party[slot].spriteIdx = BoxPokemon_IconSpriteIndex((const BoxPokemon *)mon);
                friendshipLevel = GetFriendshipLevel(Pokemon_GetValue(mon, MON_DATA_FRIENDSHIP, NULL));

                switch (friendshipLevel) {
                case 0:
                case 1:
                case 2:
                    appData->friendshipCheckerData.party[slot].friendship = FRIENDSHIP_HATE;
                    appData->friendshipCheckerData.party[slot].intensity = 3 - friendshipLevel;
                    break;
                case 3:
                default:
                    appData->friendshipCheckerData.party[slot].friendship = FRIENDSHIP_NEUTRAL;
                    appData->friendshipCheckerData.party[slot].intensity = 0;
                    break;
                case 4:
                case 5:
                case 6:
                    appData->friendshipCheckerData.party[slot].friendship = FRIENDSHIP_LIKE;
                    appData->friendshipCheckerData.party[slot].intensity = -(3 - friendshipLevel);
                    break;
                }

                slot++;
            }
        }

        appData->friendshipCheckerData.monCount = slot;
        appData->friendshipCheckerData.screenHeld = FALSE;
        appData->friendshipCheckerData.screenTapped = FALSE;
        appData->friendshipCheckerData.touchX = 0;
        appData->friendshipCheckerData.touchY = 0;

        return TRUE;
    }

    return FALSE;
}

u32 GetFriendshipLevel(u32 friendship);

void Free(PoketchFriendshipChecker *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchFriendshipChecker *appData, enum FriendshipCheckerState newState);

BOOL State_LoadApp(PoketchFriendshipChecker *appData);

BOOL State_UpdateApp(PoketchFriendshipChecker *appData);

BOOL State_UnloadApp(PoketchFriendshipChecker *appData);
