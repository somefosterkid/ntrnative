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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchBacklightToggle *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchBacklightToggle *appData);
void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchBacklightToggle *appData, enum BacklightToggleState newState);
BOOL State_LoadApp(PoketchBacklightToggle *appData);
BOOL State_UpdateApp(PoketchBacklightToggle *appData);
BOOL State_UnloadApp(PoketchBacklightToggle *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchBacklightToggle *backlightToggle = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchBacklightToggle));

    if (backlightToggle != NULL) {
        if (Init(backlightToggle, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, backlightToggle, 1) != NULL) {
                *appData = backlightToggle;
                return TRUE;
            }
        }

        Heap_Free(backlightToggle);
    }

    return FALSE;
}

BOOL Init(PoketchBacklightToggle *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchBacklightToggle *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchBacklightToggle *appData, enum BacklightToggleState newState);

BOOL State_LoadApp(PoketchBacklightToggle *appData);

BOOL State_UpdateApp(PoketchBacklightToggle *appData);

BOOL State_UnloadApp(PoketchBacklightToggle *appData);
