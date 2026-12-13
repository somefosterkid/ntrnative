#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/color_changer/graphics.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchColorChanger {
    u8 state;
    u8 subState;
    u8 shouldExit;
    u8 currentColor;
    ColorChangerData colorData;
    ColorChangerGraphics *graphics;
    PoketchSystem *poketchSys;
    Poketch *poketch;
} PoketchColorChanger;

typedef BOOL (*StateFunc)(PoketchColorChanger *);

enum ColorChangerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchColorChanger *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchColorChanger *appData);
void Exit(void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchColorChanger *appData, enum ColorChangerState newState);
BOOL State_LoadApp(PoketchColorChanger *appData);
BOOL State_UpdateApp(PoketchColorChanger *appData);
BOOL State_UnloadApp(PoketchColorChanger *appData);

BOOL CheckColorChanged(PoketchColorChanger *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchColorChanger *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchColorChanger *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchColorChanger *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchColorChanger *appData, enum ColorChangerState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchColorChanger *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchColorChangerGraphics_StartTask(appData->graphics, COLOR_CHANGER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchColorChanger_TaskIsNotActive(appData->graphics, COLOR_CHANGER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchColorChanger *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (CheckColorChanged(appData)) {
            PoketchColorChangerGraphics_StartTask(appData->graphics, COLOR_CHANGER_GRAPHICS_UPDATE_COLOR);
            appData->subState++;
        }
        break;
    case 1:
        if (PoketchColorChanger_TaskIsNotActive(appData->graphics, COLOR_CHANGER_GRAPHICS_UPDATE_COLOR)) {
            appData->subState = 0;
        }
        break;
    }

    return FALSE;
}

BOOL CheckColorChanged(PoketchColorChanger *appData)
{
    if (!PoketechSystem_IsRunningTask(appData->poketchSys)) {
        u32 x, y;

        if (TouchScreen_GetHoldState(&x, &y)) {
            if (136 <= y && y < 160 && 48 <= x && x < 184) {
                u32 newColor = (x - 48) / COLOR_SLIDER_WIDTH;

                if (newColor >= POKETCH_SCREEN_COLOR_MAX) {
                    newColor = POKETCH_SCREEN_COLOR_MAX - 1;
                }

                if (newColor != appData->currentColor) {
                    appData->colorData.color = newColor;
                    appData->currentColor = newColor;
                    Poketch_SetScreenColor(appData->poketch, newColor);
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchColorChanger *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchColorChangerGraphics_StartTask(appData->graphics, COLOR_CHANGER_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchColorChangerGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
