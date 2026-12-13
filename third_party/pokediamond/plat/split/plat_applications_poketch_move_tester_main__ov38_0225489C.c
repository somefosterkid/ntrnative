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

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchMoveTester *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void InitData(MoveTesterData *moveTesterData);
static void Free(PoketchMoveTester *appData);
static void Exit(void *appData);

static void ChangeState(PoketchMoveTester *appData, enum MoveTesterState newState);
static void Task_Main(SysTask *task, void *appData);
static BOOL State_LoadApp(PoketchMoveTester *appData);
static BOOL State_UpdateApp(PoketchMoveTester *appData);
static BOOL State_UnloadApp(PoketchMoveTester *appData);

void ButtonChanged(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

static u32 GetExclamationCount(u32 attackType, u32 defenderType1, u32 defenderType2);
static u32 GetTypeAfterShift(s32 type, s32 shift, BOOL isType2);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchMoveTester *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID)
{
    static const TouchScreenRect sHitTableMoveTester[] = {
        { .rect = { .top = 112, .bottom = 144, .left = 16, .right = 40 } },
        { .rect = { .top = 112, .bottom = 144, .left = 104, .right = 128 } },
        { .rect = { .top = 24, .bottom = 56, .left = 96, .right = 120 } },
        { .rect = { .top = 24, .bottom = 56, .left = 184, .right = 208 } },
        { .rect = { .top = 56, .bottom = 88, .left = 96, .right = 120 } },
        { .rect = { .top = 56, .bottom = 88, .left = 184, .right = 208 } },
    };

    appData->appID = appID;

    if (PoketchMemory_Read32(appID, &appData->moveTesterData, sizeof(appData->moveTesterData)) == FALSE) {
        InitData(&appData->moveTesterData);
    }

    if (PoketchMoveTesterGraphics_New(&(appData->graphics), &(appData->moveTesterData), bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->buttonManager = PoketchButtonManager_New(sHitTableMoveTester, NELEMS(sHitTableMoveTester), ButtonChanged, appData, HEAP_ID_POKETCH_APP);
        appData->buttonState = BUTTON_MANAGER_STATE_NULL;
        appData->poketchSys = poketchSys;

        return TRUE;
    }

    return FALSE;
}

void InitData(MoveTesterData *moveTesterData);

void Free(PoketchMoveTester *appData);

void Task_Main(SysTask *task, void *appData);

void ButtonChanged(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Exit(void *appData);

void ChangeState(PoketchMoveTester *appData, enum MoveTesterState newState);

BOOL State_LoadApp(PoketchMoveTester *appData);

BOOL State_UpdateApp(PoketchMoveTester *appData);

BOOL State_UnloadApp(PoketchMoveTester *appData);

u32 GetExclamationCount(u32 attackType, u32 defenderType1, u32 defenderType2);

u32 GetTypeAfterShift(s32 currentType, s32 shift, BOOL isType2);
