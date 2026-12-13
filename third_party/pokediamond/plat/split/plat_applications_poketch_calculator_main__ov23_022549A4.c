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

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchCalculator *appData, u32 appID, BgConfig *bgConfig);
void Free(PoketchCalculator *appData);
void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchCalculator *appData, enum CalculatorState newState);
BOOL State_LoadApp(PoketchCalculator *appData);
BOOL State_EnterOperand1(PoketchCalculator *appData);
BOOL State_EnterOperator(PoketchCalculator *appData);
BOOL State_EnterOperand2(PoketchCalculator *appData);
BOOL State_ShowResult(PoketchCalculator *appData);
BOOL State_ShowValueError(PoketchCalculator *appData);
BOOL State_UnloadApp(PoketchCalculator *appData);

void ResetCalculatorState(PoketchCalculator *appData);
BOOL EvaluateResult(PoketchCalculator *appData, u32 operator);
void PlayResultSpeciesCry(PoketchCalculator *appData, const CalculatorValue *result);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchCalculator *appData, u32 appID, BgConfig *bgConfig);

void Free(PoketchCalculator *appData);

void Task_Main(SysTask *task, void *appData);

void Exit(void *appData)
{
    ((PoketchCalculator *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchCalculator *appData, enum CalculatorState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->nextState = appData->state;
    appData->subState = 0;
}

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData)
{
    PoketchCalculator *calculator = appData;

    switch (touchState) {
    case BUTTON_TOUCH_RELEASED:
        calculator->calcData.pressedButton = buttonID;
        PoketchCalculatorGraphics_StartTask(calculator->graphics, CALCULATOR_GRAPHICS_RELEASE_BUTTON);
        break;
    case BUTTON_TOUCH_PRESSED:
        calculator->calcData.pressedButton = buttonID;
        PoketchCalculatorGraphics_StartTask(calculator->graphics, CALCULATOR_GRAPHICS_PRESS_BUTTON);
        break;
    }

    if (buttonState == BUTTON_MANAGER_STATE_TAP) {
        calculator->pressedButton = buttonID;
    }
}

BOOL State_LoadApp(PoketchCalculator *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchCalculatorGraphics_StartTask(appData->graphics, CALCULATOR_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, CALCULATOR_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_ENTER_OPERAND_1);
        }
        break;
    }

    return FALSE;
}

BOOL State_EnterOperand1(PoketchCalculator *appData)
{
    switch (appData->subState) {
    case 0:
        appData->nextGraphicsTask = -1;

        switch (appData->pressedButton) {
        case CALC_BUTTON_NULL:
            break;
        case CALC_BUTTON_CLEAR:
            ResetCalculatorState(appData);
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_CLEAR_OUTPUT;
            break;
        case CALC_BUTTON_DECIMAL:
            appData->decimalActive = TRUE;
            break;
        case CALC_BUTTON_PLUS:
        case CALC_BUTTON_MINUS:
        case CALC_BUTTON_DIVIDE:
        case CALC_BUTTON_TIMES:
            appData->calcData.pendingOperation = appData->pressedButton;
            appData->decimalActive = FALSE;
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_UDPATE_OP;
            appData->nextState = STATE_ENTER_OPERATOR;
            break;
        case CALC_BUTTON_EQUALS:
            PlayResultSpeciesCry(appData, appData->calcData.operand1);
            CalculatorValue_Clear(appData->calcData.operand1);
            break;
        default:
            if (appData->decimalActive) {
                if (CalculatorValue_AppendDecimalDigit(appData->calcData.operand1, appData->pressedButton)) {
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
                }
            } else {
                if (CalculatorValue_AppendDigit(appData->calcData.operand1, appData->pressedButton)) {
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
                }
            }
        }

        if (appData->nextGraphicsTask != -1) {
            PoketchCalculatorGraphics_StartTask(appData->graphics, appData->nextGraphicsTask);
            appData->subState++;
        } else if (appData->nextState != appData->state) {
            ChangeState(appData, appData->nextState);
        }
        break;
    case 1:
        if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, appData->nextGraphicsTask)) {
            if (appData->nextState != appData->state) {
                ChangeState(appData, appData->nextState);
            } else {
                appData->subState = 0;
            }
        }
        break;
    }

    return FALSE;
}

BOOL State_EnterOperator(PoketchCalculator *appData)
{
    switch (appData->subState) {
    case 0:
        appData->nextGraphicsTask = -1;

        switch (appData->pressedButton) {
        case CALC_BUTTON_NULL:
            break;
        case CALC_BUTTON_CLEAR:
            ResetCalculatorState(appData);
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_CLEAR_OUTPUT;
            appData->nextState = STATE_ENTER_OPERAND_1;
            break;
        case CALC_BUTTON_DECIMAL:
            CalculatorValue_Clear(appData->calcData.operand2);
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_2;
            appData->decimalActive = TRUE;
            appData->nextState = STATE_ENTER_OPERAND_2;
            break;
        case CALC_BUTTON_PLUS:
        case CALC_BUTTON_MINUS:
        case CALC_BUTTON_DIVIDE:
        case CALC_BUTTON_TIMES:
            appData->calcData.pendingOperation = appData->pressedButton;
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_UDPATE_OP;
            break;
        case CALC_BUTTON_EQUALS:
            CalculatorValue_CopyPointer(appData->calcData.operand2, appData->calcData.operand1);

            if (EvaluateResult(appData, appData->calcData.pendingOperation)) {
                PlayResultSpeciesCry(appData, appData->calcData.result);
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_RESULT;
                appData->nextState = STATE_SHOW_RESULT;
            } else {
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_INVALID_VALUE;
                appData->nextState = STATE_VALUE_ERROR;
            }
            break;
        default:
            CalculatorValue_Clear(appData->calcData.operand2);

            if (CalculatorValue_AppendDigit(appData->calcData.operand2, appData->pressedButton)) {
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_2;
                appData->nextState = STATE_ENTER_OPERAND_2;
            }
            break;
        }

        if (appData->nextGraphicsTask != -1) {
            PoketchCalculatorGraphics_StartTask(appData->graphics, appData->nextGraphicsTask);
            appData->subState++;
        } else if (appData->nextState != appData->state) {
            ChangeState(appData, appData->nextState);
        }
        break;
    case 1:
        if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, appData->nextGraphicsTask)) {
            if (appData->nextState != appData->state) {
                ChangeState(appData, appData->nextState);
            } else {
                appData->subState = 0;
            }
        }
        break;
    }

    return FALSE;
}

BOOL State_EnterOperand2(PoketchCalculator *appData)
{
    switch (appData->subState) {
    case 0:
        appData->nextGraphicsTask = -1;

        switch (appData->pressedButton) {
        case CALC_BUTTON_NULL:
            break;
        case CALC_BUTTON_CLEAR:
            ResetCalculatorState(appData);
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_CLEAR_OUTPUT;
            appData->nextState = STATE_ENTER_OPERAND_1;
            break;
        case CALC_BUTTON_DECIMAL:
            appData->decimalActive = TRUE;
            break;
        case CALC_BUTTON_PLUS:
        case CALC_BUTTON_MINUS:
        case CALC_BUTTON_DIVIDE:
        case CALC_BUTTON_TIMES:
            if (EvaluateResult(appData, appData->calcData.pendingOperation)) {
                appData->calcData.pendingOperation = appData->pressedButton;
                appData->decimalActive = FALSE;
                CalculatorValue_CopyPointer(appData->calcData.operand1, appData->calcData.result);
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_RESULT_AND_OP;
                appData->nextState = STATE_ENTER_OPERATOR;
            } else {
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_INVALID_VALUE;
                appData->nextState = STATE_VALUE_ERROR;
            }
            break;
        case CALC_BUTTON_EQUALS:
            if (EvaluateResult(appData, appData->calcData.pendingOperation)) {
                PlayResultSpeciesCry(appData, appData->calcData.result);
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_RESULT;
                appData->decimalActive = FALSE;
                appData->nextState = STATE_SHOW_RESULT;
            } else {
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_INVALID_VALUE;
                appData->nextState = STATE_VALUE_ERROR;
            }
            break;
        default:
            if (appData->decimalActive) {
                if (CalculatorValue_AppendDecimalDigit(appData->calcData.operand2, appData->pressedButton)) {
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_2;
                }
            } else {
                if (CalculatorValue_AppendDigit(appData->calcData.operand2, appData->pressedButton)) {
                    appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_2;
                }
            }
            break;
        }

        if (appData->nextGraphicsTask != -1) {
            PoketchCalculatorGraphics_StartTask(appData->graphics, appData->nextGraphicsTask);
            appData->subState++;
        } else if (appData->nextState != appData->state) {
            ChangeState(appData, appData->nextState);
        }
        break;
    case 1:
        if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, appData->nextGraphicsTask)) {
            if (appData->nextState != appData->state) {
                ChangeState(appData, appData->nextState);
            } else {
                appData->subState = 0;
            }
        }
        break;
    }

    return FALSE;
}

BOOL State_ShowResult(PoketchCalculator *appData)
{
    switch (appData->subState) {
    case 0:
        appData->nextGraphicsTask = -1;

        switch (appData->pressedButton) {
        case CALC_BUTTON_NULL:
            break;
        case CALC_BUTTON_CLEAR:
            ResetCalculatorState(appData);
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_CLEAR_OUTPUT;
            appData->nextState = STATE_ENTER_OPERAND_1;
            break;
        case CALC_BUTTON_DECIMAL:
            ResetCalculatorState(appData);
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
            appData->decimalActive = TRUE;
            appData->nextState = STATE_ENTER_OPERAND_1;
            break;
        case CALC_BUTTON_PLUS:
        case CALC_BUTTON_MINUS:
        case CALC_BUTTON_DIVIDE:
        case CALC_BUTTON_TIMES:
            appData->calcData.pendingOperation = appData->pressedButton;
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_UDPATE_OP;
            appData->decimalActive = FALSE;
            CalculatorValue_CopyPointer(appData->calcData.operand1, appData->calcData.result);
            appData->nextState = STATE_ENTER_OPERATOR;
            break;
        case CALC_BUTTON_EQUALS:
            CalculatorValue_CopyPointer(appData->calcData.operand1, appData->calcData.result);

            if (EvaluateResult(appData, appData->calcData.pendingOperation)) {
                PlayResultSpeciesCry(appData, appData->calcData.result);
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_RESULT;
                appData->decimalActive = FALSE;
            } else {
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_INVALID_VALUE;
                appData->nextState = STATE_VALUE_ERROR;
            }
            break;
        default:
            CalculatorValue_Clear(appData->calcData.operand1);

            if (CalculatorValue_AppendDigit(appData->calcData.operand1, appData->pressedButton)) {
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
            }

            appData->nextState = STATE_ENTER_OPERAND_1;
            break;
        }

        if (appData->nextGraphicsTask != -1) {
            PoketchCalculatorGraphics_StartTask(appData->graphics, appData->nextGraphicsTask);
            appData->subState++;
        } else if (appData->nextState != appData->state) {
            ChangeState(appData, appData->nextState);
        }
        break;
    case 1:
        if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, appData->nextGraphicsTask)) {
            if (appData->nextState != appData->state) {
                ChangeState(appData, appData->nextState);
            } else {
                appData->subState = 0;
            }
        }
        break;
    }

    return FALSE;
}

BOOL State_ShowValueError(PoketchCalculator *appData)
{
    switch (appData->subState) {
    case 0:
        appData->nextGraphicsTask = -1;

        switch (appData->pressedButton) {
        case CALC_BUTTON_NULL:
            break;
        case CALC_BUTTON_CLEAR:
            ResetCalculatorState(appData);
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
            appData->nextState = STATE_ENTER_OPERAND_1;
            break;
        case CALC_BUTTON_DECIMAL:
            ResetCalculatorState(appData);
            appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
            appData->decimalActive = TRUE;
            appData->nextState = STATE_ENTER_OPERAND_1;
            break;
        case CALC_BUTTON_PLUS:
        case CALC_BUTTON_MINUS:
        case CALC_BUTTON_DIVIDE:
        case CALC_BUTTON_TIMES:
        case CALC_BUTTON_EQUALS:
            break;
        default:
            ResetCalculatorState(appData);

            if (CalculatorValue_AppendDigit(appData->calcData.operand1, appData->pressedButton)) {
                appData->nextGraphicsTask = CALCULATOR_GRAPHICS_OPERAND_1;
            }

            appData->nextState = STATE_ENTER_OPERAND_1;
            break;
        }

        if (appData->nextGraphicsTask != -1) {
            PoketchCalculatorGraphics_StartTask(appData->graphics, appData->nextGraphicsTask);
            appData->subState++;
        } else if (appData->nextState != appData->state) {
            ChangeState(appData, appData->nextState);
        }
        break;
    case 1:
        if (PoketchCalculatorGraphics_TaskIsNotActive(appData->graphics, appData->nextGraphicsTask)) {
            if (appData->nextState != appData->state) {
                ChangeState(appData, appData->nextState);
            } else {
                appData->subState = 0;
            }
        }
        break;
    }

    return FALSE;
}

void ResetCalculatorState(PoketchCalculator *appData)
{
    CalculatorValue_Clear(appData->calcData.operand1);
    CalculatorValue_Clear(appData->calcData.operand2);
    CalculatorValue_Clear(appData->calcData.result);

    appData->calcData.pendingOperation = CALC_BUTTON_NULL;
    appData->decimalActive = FALSE;
}

BOOL EvaluateResult(PoketchCalculator *appData, u32 operator)
{
    switch (operator) {
    case CALC_BUTTON_PLUS:
        CalculatorValue_Add(appData->calcData.operand1, appData->calcData.operand2, appData->calcData.result);
        break;
    case CALC_BUTTON_MINUS:
        CalculatorValue_Subtract(appData->calcData.operand1, appData->calcData.operand2, appData->calcData.result);
        break;
    case CALC_BUTTON_TIMES:
        CalculatorValue_Multiply(appData->calcData.operand1, appData->calcData.operand2, appData->calcData.result);
        break;
    case CALC_BUTTON_DIVIDE:
        CalculatorValue_Divide(appData->calcData.operand1, appData->calcData.operand2, appData->calcData.result);
        break;
    }

    return CalculatorValue_CanBeDisplayed(appData->calcData.result, CALCULATOR_MAX_DIGITS);
}

BOOL State_UnloadApp(PoketchCalculator *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchCalculatorGraphics_StartTask(appData->graphics, CALCULATOR_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchCalculatorGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

void PlayResultSpeciesCry(PoketchCalculator *appData, const CalculatorValue *result);
