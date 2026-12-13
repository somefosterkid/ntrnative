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
const s8 sMoveTesterTypeChart[NUM_POKEMON_TYPES][NUM_POKEMON_TYPES] = 
{ //                                                                                Defending Type
                    //  Normal Fighting Flying  Poison  Ground  Rock    Bug    Ghost    Steel   Mystery Fire    Water   Grass  Electric Psychic Ice     Dragon  Dark
  // Attacking Type  
    [TYPE_NORMAL]   = { ______, ______, ______, ______, ______, X(0_5), ______, X(0_0), X(0_5), ______, ______, ______, ______, ______, ______, ______, ______, ______ },
    [TYPE_FIGHTING] = { X(2_0), ______, X(0_5), X(0_5), ______, X(2_0), X(0_5), X(0_0), X(2_0), ______, ______, ______, ______, ______, X(0_5), X(2_0), ______, X(2_0) },
    [TYPE_FLYING]   = { ______, X(2_0), ______, ______, ______, X(0_5), X(2_0), ______, X(0_5), ______, ______, ______, X(2_0), X(0_5), ______, ______, ______, ______ },
    [TYPE_POISON]   = { ______, ______, ______, X(0_5), X(0_5), X(0_5), ______, X(0_5), X(0_0), ______, ______, ______, X(2_0), ______, ______, ______, ______, ______ },
    [TYPE_GROUND]   = { ______, ______, X(0_0), X(2_0), ______, X(2_0), X(0_5), ______, X(2_0), ______, X(2_0), ______, X(0_5), X(2_0), ______, ______, ______, ______ },
    [TYPE_ROCK]     = { ______, X(0_5), X(2_0), ______, X(0_5), ______, X(2_0), ______, X(0_5), ______, X(2_0), ______, ______, ______, ______, X(2_0), ______, ______ },
    [TYPE_BUG]      = { ______, X(0_5), X(0_5), X(0_5), ______, ______, ______, X(0_5), X(0_5), ______, X(0_5), ______, X(2_0), ______, X(2_0), ______, ______, X(2_0) },
    [TYPE_GHOST]    = { X(0_0), ______, ______, ______, ______, ______, ______, X(2_0), X(0_5), ______, ______, ______, ______, ______, X(2_0), ______, ______, X(0_5) },
    [TYPE_STEEL]    = { ______, ______, ______, ______, ______, X(2_0), ______, ______, X(0_5), ______, X(0_5), X(0_5), ______, X(0_5), ______, X(2_0), ______, ______ },
    [TYPE_MYSTERY]  = { ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______, ______ },
    [TYPE_FIRE]     = { ______, ______, ______, ______, ______, X(0_5), X(2_0), ______, X(2_0), ______, X(0_5), X(0_5), X(2_0), ______, ______, X(2_0), X(0_5), ______ },
    [TYPE_WATER]    = { ______, ______, ______, ______, X(2_0), X(2_0), ______, ______, ______, ______, X(2_0), X(0_5), X(0_5), ______, ______, ______, X(0_5), ______ },
    [TYPE_GRASS]    = { ______, ______, X(0_5), X(0_5), X(2_0), X(2_0), X(0_5), ______, X(0_5), ______, X(0_5), X(2_0), X(0_5), ______, ______, ______, X(0_5), ______ },
    [TYPE_ELECTRIC] = { ______, ______, X(2_0), ______, X(0_0), ______, ______, ______, ______, ______, ______, X(2_0), X(0_5), X(0_5), ______, ______, X(0_5), ______ },
    [TYPE_PSYCHIC]  = { ______, X(2_0), ______, X(2_0), ______, ______, ______, ______, X(0_5), ______, ______, ______, ______, ______, X(0_5), ______, ______, X(0_0) },
    [TYPE_ICE]      = { ______, ______, X(2_0), ______, X(2_0), ______, ______, ______, X(0_5), ______, X(0_5), X(0_5), X(2_0), ______, ______, X(0_5), X(2_0), ______ },
    [TYPE_DRAGON]   = { ______, ______, ______, ______, ______, ______, ______, ______, X(0_5), ______, ______, ______, ______, ______, ______, ______, X(2_0), ______ },
    [TYPE_DARK]     = { ______, X(0_5), ______, ______, ______, ______, ______, X(2_0), X(0_5), ______, ______, ______, ______, ______, X(2_0), ______, ______, X(0_5) }
};
// clang-format on

#undef X
#undef ______

// This table is the order in which the types are displayed in the Move Tester app. It's only used for the order visually and has no relevance for the order of the above table.
extern const u8 sMoveTesterTypeOrder[17];

void NitroStaticInit(void);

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

void ButtonChanged(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Exit(void *appData);

void ChangeState(PoketchMoveTester *appData, enum MoveTesterState newState);

BOOL State_LoadApp(PoketchMoveTester *appData);

BOOL State_UpdateApp(PoketchMoveTester *appData);

BOOL State_UnloadApp(PoketchMoveTester *appData);

u32 GetExclamationCount(u32 attackType, u32 defenderType1, u32 defenderType2);

u32 GetTypeAfterShift(s32 currentType, s32 shift, BOOL isType2);
