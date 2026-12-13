#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/unused/2/graphics.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#include "res/sound/pl_sound_data.naix"

typedef struct PoketchUnusedApp2 {
    u8 state;
    u8 subState;
    u8 shouldExit;
    Unused2Data data;
    UnusedApp2Graphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    u32 buttonState;
    u32 pressedButton;
} PoketchUnusedApp2;

typedef BOOL (*StateFunc)(PoketchUnusedApp2 *);

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchUnusedApp2 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchUnusedApp2 *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);
void Task_Main(SysTask *task, void *appData);
void Exit(void *appData);
void ChangeState(PoketchUnusedApp2 *appData, u32 newState);
BOOL State_LoadApp(PoketchUnusedApp2 *appData);
BOOL State_UpdateApp(PoketchUnusedApp2 *appData);
BOOL State_UnloadApp(PoketchUnusedApp2 *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchUnusedApp2 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchUnusedApp2 *appData)
{
    if (appData->buttonManager) {
        PoketchButtonManager_Free(appData->buttonManager);
    }

    PoketchUnusedApp2Graphics_Free(appData->graphics);
    Heap_Free(appData);
}

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData)
{
    PoketchUnusedApp2 *unusedApp = appData;

    unusedApp->buttonState = buttonState;
    unusedApp->pressedButton = buttonID;
}

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchUnusedApp2 *appData, u32 newState);

BOOL State_LoadApp(PoketchUnusedApp2 *appData);

BOOL State_UpdateApp(PoketchUnusedApp2 *appData);

BOOL State_UnloadApp(PoketchUnusedApp2 *appData);
