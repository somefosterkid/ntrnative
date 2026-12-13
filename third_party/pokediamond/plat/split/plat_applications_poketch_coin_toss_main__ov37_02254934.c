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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchCoinToss *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchCoinToss *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchCoinToss *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchCoinToss *appData, enum CoinTossState newState)
{
    if (!appData->shouldExit) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchCoinToss *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchCoinTossGraphics_StartTask(appData->graphics, COIN_TOSS_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchCoinTossGraphics_TaskIsNotActive(appData->graphics, COIN_TOSS_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchCoinToss *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
    }

    switch (appData->subState) {
    case 0:
        if (CheckCoinTapped()) {
            appData->coin.isHeads = MTRNG_Next() % 2;
            PoketchCoinTossGraphics_StartTask(appData->graphics, COIN_TOSS_GRAPHICS_TOSS_COIN);
            appData->subState++;
        }
        break;
    case 1:
        if (PoketchCoinTossGraphics_TaskIsNotActive(appData->graphics, COIN_TOSS_GRAPHICS_TOSS_COIN)) {
            appData->subState = 0;
        }
        break;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchCoinToss *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchCoinTossGraphics_StartTask(appData->graphics, COIN_TOSS_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchCoinTossGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

BOOL CheckCoinTapped(void)
{
    u32 x, y;

    if (PoketchSystem_GetDisplayTappedCoords(&x, &y)) {
        x = (COIN_REST_POSITION_X - x) * (COIN_REST_POSITION_X - x);
        y = (COIN_REST_POSITION_Y - y) * (COIN_REST_POSITION_Y - y);

        if (x + y < COIN_RADIUS * COIN_RADIUS) {
            return TRUE;
        }
    }

    return FALSE;
}
