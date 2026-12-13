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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    PoketchColorChanger *colorChanger = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchColorChanger));

    if (colorChanger != NULL) {
        if (Init(colorChanger, poketchSys, bgConfig, appID)) {
            if (SysTask_Start(Task_Main, colorChanger, 1) != NULL) {
                *appData = colorChanger;
                return TRUE;
            }
        }

        Heap_Free(colorChanger);
    }

    return FALSE;
}

BOOL Init(PoketchColorChanger *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    appData->poketch = PoketchSystem_GetPoketchData(poketchSys);
    appData->colorData.color = Poketch_CurrentScreenColor(appData->poketch);
    appData->currentColor = appData->colorData.color;

    if (PoketchColorChangerGraphics_New(&appData->graphics, &appData->colorData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->poketchSys = poketchSys;
        return TRUE;
    }

    return FALSE;
}

void Free(PoketchColorChanger *appData)
{
    PoketchColorChangerGraphics_Free(appData->graphics);
    Heap_Free(appData);
}

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData);

void ChangeState(PoketchColorChanger *appData, enum ColorChangerState newState);

BOOL State_LoadApp(PoketchColorChanger *appData);

BOOL State_UpdateApp(PoketchColorChanger *appData);

BOOL CheckColorChanged(PoketchColorChanger *appData);

BOOL State_UnloadApp(PoketchColorChanger *appData);
