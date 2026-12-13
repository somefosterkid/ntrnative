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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchUnusedApp2 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static void Free(PoketchUnusedApp2 *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);
static void Task_Main(SysTask *task, void *appData);
static void Exit(void *appData);
static void ChangeState(PoketchUnusedApp2 *appData, u32 newState);
static BOOL State_LoadApp(PoketchUnusedApp2 *appData);
static BOOL State_UpdateApp(PoketchUnusedApp2 *appData);
static BOOL State_UnloadApp(PoketchUnusedApp2 *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchUnusedApp2 *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    if (PoketchUnusedApp2Graphics_New(&appData->graphics, &appData->data, bgConfig)) {
        static const TouchScreenRect sHitboxes[] = {
            { .rect = { .top = 16, .bottom = 64, .left = 16, .right = 64 } },
            { .rect = { .top = 16, .bottom = 64, .left = 160, .right = 208 } },
            { .rect = { .top = 72, .bottom = 120, .left = 16, .right = 64 } },
            { .rect = { .top = 72, .bottom = 120, .left = 160, .right = 208 } },
            { .rect = { .top = 128, .bottom = 176, .left = 16, .right = 64 } },
            { .rect = { .top = 128, .bottom = 176, .left = 160, .right = 208 } },
        };

        appData->state = 0;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->poketchSys = poketchSys;
        appData->buttonManager = PoketchButtonManager_New(sHitboxes, NELEMS(sHitboxes), ButtonCallback, appData, HEAP_ID_POKETCH_APP);
        appData->buttonState = 0;

        for (int i = 0; i < NUM_BUTTONS; i++) {
            appData->data.buttonUnlocked[i] = TRUE;
        }

        return TRUE;
    }

    return FALSE;
}

void Free(PoketchUnusedApp2 *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchUnusedApp2 *appData, u32 newState);

BOOL State_LoadApp(PoketchUnusedApp2 *appData);

BOOL State_UpdateApp(PoketchUnusedApp2 *appData);

BOOL State_UnloadApp(PoketchUnusedApp2 *appData);
