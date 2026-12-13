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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchBacklightToggle *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchBacklightToggle *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchBacklightToggle *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchBacklightToggle *appData, enum BacklightToggleState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchBacklightToggle *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchBacklightToggleGraphics_StartTask(appData->graphics, BACKLIGHT_TOGGLE_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchBacklighToggleGraphics_TaskIsNotActive(appData->graphics, BACKLIGHT_TOGGLE_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchBacklightToggle *appData)
{
    BacklightData *backlight = &appData->backlight;

    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            if ((appData->pressedButton == BACKLIGHT_BUTTON_ON && appData->backlight.isOn == FALSE) || (appData->pressedButton == BACKLIGHT_BUTTON_OFF && appData->backlight.isOn == TRUE)) {
                appData->backlight.isOn ^= 1;
                PoketchBacklightToggleGraphics_StartTask(appData->graphics, BACKLIGHT_TOGGLE_GRAPHICS_UPDATE_SWITCH);
            }

            appData->subState++;
            break;
        }
        break;
    case 1:
        if (PoketchBacklighToggleGraphics_TaskIsNotActive(appData->graphics, BACKLIGHT_TOGGLE_GRAPHICS_UPDATE_SWITCH)) {
            appData->subState = 0;
        }
        break;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchBacklightToggle *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchBacklightToggleGraphics_StartTask(appData->graphics, BACKLIGHT_TOGGLE_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchBacklightToggle_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
