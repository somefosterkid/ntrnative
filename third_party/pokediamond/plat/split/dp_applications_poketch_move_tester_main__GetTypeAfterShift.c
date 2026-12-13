#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "constants/heap.h"
#include "generated/pokemon_types.h"

#include "applications/poketch/move_tester/graphics.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

/* D/P PoketchSystem_PlayCry takes no form */
void ov20_02252B48(u32 species);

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

u32 GetTypeAfterShift(s32 currentType, s32 shift, BOOL isType2)
{
    int index;

    for (index = 0; index < NELEMS(sMoveTesterTypeOrder); index++) {
        if (sMoveTesterTypeOrder[index] == currentType) {
            break;
        }
    }

    if (index == NELEMS(sMoveTesterTypeOrder)) {
        return (shift > 0) ? TYPE_NORMAL : TYPE_STEEL;
    }

    index += shift;

    if (index >= (int)(NELEMS(sMoveTesterTypeOrder))) {
        if (isType2) {
            return MOVE_TESTER_NONE_SELECTED;
        }

        index = 0;
    }

    if (index < 0) {
        if (isType2) {
            return MOVE_TESTER_NONE_SELECTED;
        }

        index = NELEMS(sMoveTesterTypeOrder) - 1;
    }

    return sMoveTesterTypeOrder[index];
}
