#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/calculator/graphics.h"
#include "applications/poketch/calculator/value.h"
#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"

#include "bg_window.h"
#include "heap.h"
#include "pokedex.h"
#include "pokemon.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

typedef struct PoketchCalculator {
    u8 state;
    u8 subState;
    u8 nextState;
    u8 shouldExit;
    u8 decimalActive;
    u8 unused;
    u16 pressedButton;
    enum CalculatorGraphicsTask nextGraphicsTask;
    PoketchButtonManager *buttonManager;
    PoketchSystem *poketchSys;
    CalculatorGraphics *graphics;
    CalculatorData calcData;
} PoketchCalculator;

typedef BOOL (*StateFunc)(PoketchCalculator *);

enum CalculatorState {
    STATE_LOAD_APP = 0,
    STATE_ENTER_OPERAND_1,
    STATE_ENTER_OPERATOR,
    STATE_ENTER_OPERAND_2,
    STATE_SHOW_RESULT,
    STATE_VALUE_ERROR,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

static BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
static BOOL Init(PoketchCalculator *appData, u32 appID, BgConfig *bgConfig);
void Free(PoketchCalculator *appData);
static void Exit(void *appData);
static void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchCalculator *appData, enum CalculatorState newState);
static BOOL State_LoadApp(PoketchCalculator *appData);
static BOOL State_EnterOperand1(PoketchCalculator *appData);
static BOOL State_EnterOperator(PoketchCalculator *appData);
static BOOL State_EnterOperand2(PoketchCalculator *appData);
static BOOL State_ShowResult(PoketchCalculator *appData);
static BOOL State_ShowValueError(PoketchCalculator *appData);
static BOOL State_UnloadApp(PoketchCalculator *appData);

static void ResetCalculatorState(PoketchCalculator *appData);
static BOOL EvaluateResult(PoketchCalculator *appData, u32 operator);
static void PlayResultSpeciesCry(PoketchCalculator *appData, const CalculatorValue *result);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchCalculator *appData, u32 appID, BgConfig *bgConfig);

void Free(PoketchCalculator *appData);

void Task_Main(SysTask *task, void *appData)
{
    static const StateFunc stateFuncs[] = {
        State_LoadApp,
        State_EnterOperand1,
        State_EnterOperator,
        State_EnterOperand2,
        State_ShowResult,
        State_ShowValueError,
        State_UnloadApp
    };

    PoketchCalculator *calculator = appData;

    if (calculator->shouldExit) {
        ChangeState(calculator, STATE_SHUTDOWN);
        calculator->shouldExit = FALSE;
    }

    if (calculator->state < NELEMS(stateFuncs)) {
        calculator->pressedButton = CALC_BUTTON_NULL;
        PoketechSystem_UpdateButtonManager(calculator->poketchSys, calculator->buttonManager);

        if (stateFuncs[calculator->state](calculator)) {
            Free(calculator);
            Heap_Free(calculator);
            SysTask_Done(task);
            PoketchSystem_NotifyAppUnloaded(calculator->poketchSys);
        }
    }
}

void Exit(void *appData);

void ChangeState(PoketchCalculator *appData, enum CalculatorState newState);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

BOOL State_LoadApp(PoketchCalculator *appData);

BOOL State_EnterOperand1(PoketchCalculator *appData);

BOOL State_EnterOperator(PoketchCalculator *appData);

BOOL State_EnterOperand2(PoketchCalculator *appData);

BOOL State_ShowResult(PoketchCalculator *appData);

BOOL State_ShowValueError(PoketchCalculator *appData);

void ResetCalculatorState(PoketchCalculator *appData);

BOOL EvaluateResult(PoketchCalculator *appData, u32 operator);

BOOL State_UnloadApp(PoketchCalculator *appData);

void PlayResultSpeciesCry(PoketchCalculator *appData, const CalculatorValue *result);
