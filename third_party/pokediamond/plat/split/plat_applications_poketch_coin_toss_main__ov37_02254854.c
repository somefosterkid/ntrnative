#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/coin_toss/graphics.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "math_util.h"
#include "poketch_memory.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct PoketchCoinToss {
    u8 state;
    u8 subState;
    u8 shouldExit;
    u32 appID;
    CoinTossResult coin;
    CoinTossGraphics *graphics;
    PoketchSystem *poketchSys;
} PoketchCoinToss;

typedef BOOL (*StateFunc)(PoketchCoinToss *);

enum CoinTossState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchCoinToss *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchCoinToss *appData);
void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchCoinToss *appData, enum CoinTossState newState);
BOOL State_LoadApp(PoketchCoinToss *appData);
BOOL State_UpdateApp(PoketchCoinToss *appData);
BOOL State_UnloadApp(PoketchCoinToss *appData);

BOOL CheckCoinTapped(void);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchCoinToss *coinToss = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchCoinToss));

    if (coinToss != NULL) {
        if (Init(coinToss, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, coinToss, 1) != NULL) {
                *appData = coinToss;
                return TRUE;
            }
        }

        Heap_Free(coinToss);
    }

    return FALSE;
}

BOOL Init(PoketchCoinToss *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    appData->appID = appID;

    if (!PoketchMemory_Read32(appID, &appData->coin, sizeof(appData->coin))) {
        appData->coin.isHeads = TRUE;
    }

    if (PoketchCoinTossGraphics_New(&appData->graphics, &appData->coin, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->poketchSys = poketchSys;
        return TRUE;
    }

    return FALSE;
}

void Free(PoketchCoinToss *appData)
{
    PoketchMemory_Write32(appData->appID, &appData->coin, sizeof(appData->coin));
    PoketchCoinTossGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchCoinToss *appData, enum CoinTossState newState);

BOOL State_LoadApp(PoketchCoinToss *appData);

BOOL State_UpdateApp(PoketchCoinToss *appData);

BOOL State_UnloadApp(PoketchCoinToss *appData);

BOOL CheckCoinTapped(void);
