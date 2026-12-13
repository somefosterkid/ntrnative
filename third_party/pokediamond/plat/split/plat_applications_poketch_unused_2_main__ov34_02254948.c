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

void Free(PoketchUnusedApp2 *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchUnusedApp2 *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchUnusedApp2 *appData, u32 newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = 2;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchUnusedApp2 *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchUnusedApp2Graphics_StartTask(appData->graphics, 0);
        appData->subState++;
        break;
    case 1:
        if (PoketchUnusedApp2Graphics_TaskIsNotActive(appData->graphics, 0)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, 1);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchUnusedApp2 *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, 2);
        return 0;
    }

    switch (appData->subState) {
    case 0:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            if (appData->data.buttonUnlocked[appData->pressedButton]) {
                appData->data.pressedButtonID = appData->pressedButton;
                PoketchUnusedApp2Graphics_StartTask(appData->graphics, 2);
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                appData->subState++;
            } else {
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
            }
        }
        break;
    case 1:
        if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
            PoketchUnusedApp2Graphics_StartTask(appData->graphics, 3);
            appData->subState = 0;
            break;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
            PoketchUnusedApp2Graphics_StartTask(appData->graphics, 3);
            appData->subState = 0;
            break;
        }
        break;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchUnusedApp2 *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchUnusedApp2Graphics_StartTask(appData->graphics, 1);
        appData->subState++;
        break;
    case 1:
        if (PoketchUnusedApp2Graphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
