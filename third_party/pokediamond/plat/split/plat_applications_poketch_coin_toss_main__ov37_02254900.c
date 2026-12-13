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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchCoinToss *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchCoinToss *appData);
static void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchCoinToss *appData, enum CoinTossState newState);
static BOOL State_LoadApp(PoketchCoinToss *appData);
static BOOL State_UpdateApp(PoketchCoinToss *appData);
static BOOL State_UnloadApp(PoketchCoinToss *appData);

static BOOL CheckCoinTapped(void);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchCoinToss *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchCoinToss *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchCoinToss *coinToss = appData;

    if (coinToss->state < NELEMS(stateFuncs)) {
        if (stateFuncs[coinToss->state](coinToss)) {
            Free(coinToss);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(coinToss->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchCoinToss *appData, enum CoinTossState newState);

BOOL State_LoadApp(PoketchCoinToss *appData);

BOOL State_UpdateApp(PoketchCoinToss *appData);

BOOL State_UnloadApp(PoketchCoinToss *appData);

BOOL CheckCoinTapped(void);
