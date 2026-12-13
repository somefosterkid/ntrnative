#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/roulette/graphics.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#include "res/sound/pl_sound_data.naix"

#define ROULETTE_BUTTON_START 0
#define ROULETTE_BUTTON_STOP  1
#define ROULETTE_BUTTON_CLEAR 2

typedef struct Poketch_Roulette {
    u8 state;
    u8 subState;
    u8 shouldExit;
    u8 currentlyDrawing;
    RouletteData rouletteData;
    RouletteGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    enum ButtonManagerState buttonState;
    u32 button;
} PoketchRoulette;

typedef BOOL (*StateFunc)(PoketchRoulette *);

enum RouletteState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchRoulette *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static void Free(PoketchRoulette *appData);
static void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchRoulette *appData, enum RouletteState newState);
static BOOL State_LoadApp(PoketchRoulette *appData);
static BOOL State_UpdateApp(PoketchRoulette *appData);
static BOOL State_UnloadApp(PoketchRoulette *appData);

static BOOL GetTouchStartPosition(PoketchRoulette *appData);
static BOOL GetTouchContinuePosition(PoketchRoulette *appData);
static void UpdatePixelsOnPath(PoketchRoulette *appData, u32 x, u32 y, u32 endX, u32 endY);
void ClearPixelArray(RouletteData *rouletteData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchRoulette *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    static const TouchScreenRect sButtonHitboxes[] = {
        { .rect = { .top = 34, .bottom = 66, .left = 167, .right = 207 } },
        { .rect = { .top = 80, .bottom = 112, .left = 167, .right = 207 } },
        { .rect = { .top = 126, .bottom = 158, .left = 167, .right = 207 } }
    };

    appData->rouletteData.appID = appID;
    appData->rouletteData.playButtonPressed = FALSE;
    appData->rouletteData.stopButtonPressed = TRUE;
    appData->rouletteData.clearButtonPressed = FALSE;

    if (PoketchRouletteGraphics_New(&appData->graphics, &appData->rouletteData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->currentlyDrawing = FALSE;

        ClearPixelArray(&appData->rouletteData);

        appData->buttonManager = PoketchButtonManager_New(sButtonHitboxes, NELEMS(sButtonHitboxes), ButtonCallback, appData, HEAP_ID_POKETCH_APP);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

void Free(PoketchRoulette *appData);

void Task_Main(SysTask *task, void *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Exit(void *appData);

void ChangeState(PoketchRoulette *appData, enum RouletteState newState);

BOOL State_LoadApp(PoketchRoulette *appData);

BOOL State_UpdateApp(PoketchRoulette *appData);

BOOL GetTouchStartPosition(PoketchRoulette *appData);

BOOL GetTouchContinuePosition(PoketchRoulette *appData);

void UpdatePixelsOnPath(PoketchRoulette *appData, u32 x, u32 y, u32 endX, u32 endY);

BOOL State_UnloadApp(PoketchRoulette *appData);

void ClearPixelArray(RouletteData *rouletteData);
