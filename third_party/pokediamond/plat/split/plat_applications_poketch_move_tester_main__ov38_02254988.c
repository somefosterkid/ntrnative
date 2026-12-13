#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "constants/heap.h"
#include "generated/pokemon_types.h"

#include "applications/poketch/move_tester/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "poketch_memory.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchMoveTester {
    u8 state;
    u8 subState;
    u8 shouldExit;
    u32 appID;
    MoveTesterData moveTesterData;
    PoketchMoveTesterGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    u32 buttonState;
} PoketchMoveTester;

typedef BOOL (*StateFunc)(PoketchMoveTester *);

enum MoveTesterState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

#define X(__d) MT_##__d##_X
#define ______ X(1_0)

enum MoveTesterMatchup {
    MT_1_0_X = 0, // Regularly effective  1.0x
    MT_2_0_X = 1, // Super effective      2.0x
    MT_0_5_X = -1, // Not very effective   0.5x
    MT_0_0_X = -10, // Not effective        0.0x
};

// clang-format off
extern const s8 sMoveTesterTypeChart[NUM_POKEMON_TYPES][NUM_POKEMON_TYPES];
// clang-format on

#undef X
#undef ______

// This table is the order in which the types are displayed in the Move Tester app. It's only used for the order visually and has no relevance for the order of the above table.
extern const u8 sMoveTesterTypeOrder[17];

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchMoveTester *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void InitData(MoveTesterData *moveTesterData);
void Free(PoketchMoveTester *appData);
void Exit(void *appData);

void ChangeState(PoketchMoveTester *appData, enum MoveTesterState newState);
void Task_Main(SysTask *task, void *appData);
BOOL State_LoadApp(PoketchMoveTester *appData);
BOOL State_UpdateApp(PoketchMoveTester *appData);
BOOL State_UnloadApp(PoketchMoveTester *appData);

void ButtonChanged(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

u32 GetExclamationCount(u32 attackType, u32 defenderType1, u32 defenderType2);
u32 GetTypeAfterShift(s32 type, s32 shift, BOOL isType2);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchMoveTester *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void InitData(MoveTesterData *moveTesterData);

void Free(PoketchMoveTester *appData);

void Task_Main(SysTask *task, void *appData);

void ButtonChanged(u32 buttonID, u32 buttonState, u32 touchState, void *appData)
{
    PoketchMoveTester *moveTester = appData;

    moveTester->moveTesterData.lastButtonPressed = buttonID;
    moveTester->buttonState = buttonState;
}

void Exit(void *appData)
{
    PoketchMoveTester *moveTester = appData;
    moveTester->shouldExit = TRUE;
}

void ChangeState(PoketchMoveTester *appData, enum MoveTesterState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchMoveTester *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchMoveTesterGraphics_TaskIsNotActive(appData->graphics, MOVE_TESTER_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchMoveTester *appData)
{
    if (appData->shouldExit) {
        if (PoketchMoveTesterGraphics_NoActiveTasks(appData->graphics)) {
            ChangeState(appData, STATE_SHUTDOWN);
        }

        return FALSE;
    }

    switch (appData->subState) {
    case 0:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_BUTTON_PRESSED);
            appData->subState++;
        }
        break;
    case 1:
        if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
            PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_BUTTON_RELEASED);
            appData->subState = 0;
            break;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
            switch (appData->moveTesterData.lastButtonPressed) {
            case 0:
                appData->moveTesterData.attackType = GetTypeAfterShift(appData->moveTesterData.attackType, -1, FALSE);
                break;
            case 1:
                appData->moveTesterData.attackType = GetTypeAfterShift(appData->moveTesterData.attackType, 1, FALSE);
                break;
            case 2:
                appData->moveTesterData.defenderType1 = GetTypeAfterShift(appData->moveTesterData.defenderType1, -1, FALSE);
                break;
            case 3:
                appData->moveTesterData.defenderType1 = GetTypeAfterShift(appData->moveTesterData.defenderType1, 1, FALSE);
                break;
            case 4:
                appData->moveTesterData.defenderType2 = GetTypeAfterShift(appData->moveTesterData.defenderType2, -1, TRUE);
                break;
            case 5:
                appData->moveTesterData.defenderType2 = GetTypeAfterShift(appData->moveTesterData.defenderType2, 1, TRUE);
                break;
            }

            appData->moveTesterData.exclamCount = GetExclamationCount(appData->moveTesterData.attackType, appData->moveTesterData.defenderType1, appData->moveTesterData.defenderType2);
            PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_BUTTON_RELEASED);
            PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_UPDATE);
            appData->subState++;
            break;
        }
        break;
    case 2:
        if (PoketchMoveTesterGraphics_NoActiveTasks(appData->graphics)) {
            appData->subState = 0;
        }
        break;
    }

    return FALSE;
}

BOOL State_UnloadApp(PoketchMoveTester *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchMoveTesterGraphics_StartTask(appData->graphics, MOVE_TESTER_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchMoveTesterGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

u32 GetExclamationCount(u32 attackType, u32 defenderType1, u32 defenderType2)
{
    if ((sMoveTesterTypeChart[attackType][defenderType1] == MT_0_0_X) || ((defenderType2 != MOVE_TESTER_NONE_SELECTED) && (sMoveTesterTypeChart[attackType][defenderType2] == MT_0_0_X))) {
        return 0;
    } else {
        u32 exclamationCount = 3;

        exclamationCount += sMoveTesterTypeChart[attackType][defenderType1];

        if ((defenderType2 != MOVE_TESTER_NONE_SELECTED) && (defenderType2 != defenderType1)) {
            exclamationCount += sMoveTesterTypeChart[attackType][defenderType2];
        }

        return exclamationCount;
    }
}

u32 GetTypeAfterShift(s32 currentType, s32 shift, BOOL isType2);
