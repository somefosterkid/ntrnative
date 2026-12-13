#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "constants/pokemon.h"

#include "applications/poketch/matchup_checker/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"
#include "overlay005/daycare.h"

#include "bg_window.h"
#include "heap.h"
#include "party.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#include "res/sound/pl_sound_data.naix"

#define BUTTON_CHECK_MATCHUP    0
#define BUTTON_CHANGE_LEFT_MON  1
#define BUTTON_CHANGE_RIGHT_MON 2

typedef struct PoketchMatchupChecker {
    u8 state;
    u8 subState;
    u8 shouldExit;
    MatchupCheckerData matchupData;
    MatchupCheckerGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    u16 pressedButton;
    u16 buttonState;
    BoxPokemon *pokemon[MAX_PARTY_SIZE];
    BoxPokemon *boxMonPair[2];
} PoketchMatchupChecker;

typedef BOOL (*StateFunc)(PoketchMatchupChecker *);

enum MatchupCheckerState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchMatchupChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchMatchupChecker *appData);
void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchMatchupChecker *appData, enum MatchupCheckerState newState);
BOOL State_LoadApp(PoketchMatchupChecker *appData);
BOOL State_UpdateApp(PoketchMatchupChecker *appData);
BOOL State_UnloadApp(PoketchMatchupChecker *appData);

BOOL UpdateLeftMon(PoketchMatchupChecker *appData);
BOOL UpdateRightMon(PoketchMatchupChecker *appData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchMatchupChecker *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchMatchupChecker *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchMatchupChecker *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchMatchupChecker *appData, enum MatchupCheckerState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchMatchupChecker *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchMatchupCheckerGraphics_TaskIsNotActive(appData->graphics, MATCHUP_CHECKER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchMatchupChecker *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            switch (appData->pressedButton) {
            case BUTTON_CHANGE_LEFT_MON:
                if (UpdateLeftMon(appData)) {
                    PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_UPDATE_LEFT);
                    appData->subState = 1;
                }
                break;
            case BUTTON_CHANGE_RIGHT_MON:
                if (UpdateRightMon(appData)) {
                    PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_UPDATE_RIGHT);
                    appData->subState = 1;
                }
                break;
            case BUTTON_CHECK_MATCHUP:
                if (appData->matchupData.partySize > 1) {
                    PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_PRESS_BUTTON);
                    appData->subState = 2;
                } else {
                    PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                }
                break;
            }

            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        }
        break;
    case 1:
        if (PoketchMatchupCheckerGraphics_NoActiveTasks(appData->graphics)) {
            appData->subState = 0;
        }
        break;
    case 2:
        if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
            PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_RELEASE_BUTTON);
            appData->subState = 0;
            break;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
            appData->boxMonPair[0] = appData->pokemon[appData->matchupData.leftMonIdx];
            appData->boxMonPair[1] = appData->pokemon[appData->matchupData.rightMonIdx];
            appData->matchupData.compatibility = BoxMon_GetPairDaycareCompatibilityLevel(appData->boxMonPair);
            PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_RELEASE_BUTTON);
            PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_CHECK_MATCHUP);
            appData->subState++;
        }
        break;
    case 3:
        if (PoketchMatchupCheckerGraphics_TaskIsNotActive(appData->graphics, MATCHUP_CHECKER_GRAPHICS_CHECK_MATCHUP)) {
            appData->subState = 0;
        }
    }

    return FALSE;
}

BOOL UpdateLeftMon(PoketchMatchupChecker *appData)
{
    if (appData->matchupData.partySize > 2) {
        do {
            if (++appData->matchupData.leftMonIdx >= appData->matchupData.partySize) {
                appData->matchupData.leftMonIdx = 0;
            }
        } while (appData->matchupData.leftMonIdx == appData->matchupData.rightMonIdx);

        return TRUE;
    }

    return FALSE;
}

BOOL UpdateRightMon(PoketchMatchupChecker *appData)
{
    if (appData->matchupData.partySize > 2) {
        do {
            if (++appData->matchupData.rightMonIdx >= appData->matchupData.partySize) {
                appData->matchupData.rightMonIdx = 0;
            }
        } while (appData->matchupData.rightMonIdx == appData->matchupData.leftMonIdx);

        return TRUE;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchMatchupChecker *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchMatchupCheckerGraphics_StartTask(appData->graphics, MATCHUP_CHECKER_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchMatchupCheckerGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}
