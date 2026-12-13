#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/backlight_toggle/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#define BACKLIGHT_BUTTON_ON  0
#define BACKLIGHT_BUTTON_OFF 1

typedef struct PoketchBacklightToggle {
    u8 state;
    u8 subState;
    u8 shouldExit;
    BacklightData backlight;
    BacklightToggleGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    u32 buttonState;
    u32 pressedButton;
} PoketchBacklightToggle;

typedef BOOL (*StateFunc)(PoketchBacklightToggle *);

enum BacklightToggleState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchBacklightToggle *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchBacklightToggle *appData);
static void Exit(void *appData);
static void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchBacklightToggle *appData, enum BacklightToggleState newState);
static BOOL State_LoadApp(PoketchBacklightToggle *appData);
static BOOL State_UpdateApp(PoketchBacklightToggle *appData);
static BOOL State_UnloadApp(PoketchBacklightToggle *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchBacklightToggle *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchBacklightToggle *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_UpdateApp,
        State_UnloadApp
    };

    PoketchBacklightToggle *backlightToggle = appData;

    if (backlightToggle->state < NELEMS(stateFuncs)) {
        PoketechSystem_UpdateButtonManager(backlightToggle->poketchSys, backlightToggle->buttonManager);

        if (stateFuncs[backlightToggle->state](backlightToggle)) {
            Free(backlightToggle);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(backlightToggle->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchBacklightToggle *appData, enum BacklightToggleState newState);

BOOL State_LoadApp(PoketchBacklightToggle *appData);

BOOL State_UpdateApp(PoketchBacklightToggle *appData);

BOOL State_UnloadApp(PoketchBacklightToggle *appData);
