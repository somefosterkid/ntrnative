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
BOOL Init(PoketchCalculator *appData, u32 appID, BgConfig *bgConfig);
static void Free(PoketchCalculator *appData);
static void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

static void Task_Main(SysTask *task, void *appData);
static void ChangeState(PoketchCalculator *appData, enum CalculatorState newState);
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

BOOL Init(PoketchCalculator *appData, u32 appID, BgConfig *bgConfig)
{
    // clang-format off
    static const TouchScreenRect sButtonHitboxes[] = {
        { .rect = { .top = 144, .bottom = 175, .left =  32, .right =  95 } }, // 0
        { .rect = { .top = 112, .bottom = 143, .left =  32, .right =  63 } }, // 1
        { .rect = { .top = 112, .bottom = 143, .left =  64, .right =  95 } }, // 2
        { .rect = { .top = 112, .bottom = 143, .left =  96, .right = 127 } }, // 3
        { .rect = { .top =  80, .bottom = 111, .left =  32, .right =  63 } }, // 4
        { .rect = { .top =  80, .bottom = 111, .left =  64, .right =  95 } }, // 5
        { .rect = { .top =  80, .bottom = 111, .left =  96, .right = 127 } }, // 6
        { .rect = { .top =  48, .bottom =  79, .left =  32, .right =  63 } }, // 7
        { .rect = { .top =  48, .bottom =  79, .left =  64, .right =  95 } }, // 8
        { .rect = { .top =  48, .bottom =  79, .left =  96, .right = 127 } }, // 9
        { .rect = { .top = 144, .bottom = 175, .left =  96, .right = 127 } }, // decimal point
        { .rect = { .top =  80, .bottom = 111, .left = 160, .right = 191 } },
        { .rect = { .top =  80, .bottom = 111, .left = 128, .right = 159 } },
        { .rect = { .top = 112, .bottom = 143, .left = 128, .right = 159 } }, // times
        { .rect = { .top = 112, .bottom = 143, .left = 160, .right = 191 } }, // divide
        { .rect = { .top = 144, .bottom = 175, .left = 128, .right = 191 } }, // equals
        { .rect = { .top =  48, .bottom =  79, .left = 128, .right = 191 } }, // clear
    };
    // clang-format on

    if (PoketchCalculatorGraphics_New(&appData->graphics, &appData->calcData, bgConfig)) {
        appData->state = STATE_LOAD_APP;
        appData->subState = 0;
        appData->shouldExit = FALSE;
        appData->nextState = 0;
        appData->decimalActive = FALSE;
        appData->pressedButton = CALC_BUTTON_NULL;
        appData->nextGraphicsTask = -1;

        CalculatorValue_New(&appData->calcData.operand1, CALCULATOR_MAX_DIGITS);
        CalculatorValue_New(&appData->calcData.operand2, CALCULATOR_MAX_DIGITS);
        CalculatorValue_New(&appData->calcData.result, CALCULATOR_MAX_DIGITS);

        if ((appData->calcData.operand1 == NULL) || (appData->calcData.operand2 == NULL) || (appData->calcData.result == NULL)) {
            return FALSE;
        }

        appData->buttonManager = PoketchButtonManager_New(sButtonHitboxes, NUM_BUTTONS, ButtonCallback, appData, HEAP_ID_POKETCH_APP);

        if (appData->buttonManager == NULL) {
            return FALSE;
        }
    }

    return TRUE;
}

void Free(PoketchCalculator *appData);

void Task_Main(SysTask *task, void *appData);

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
