#include <nitro.h>
/* nitro/sinit.h: the .sinit entry stays in the overlay's own sinit object */

#include "applications/poketch/poketch_button.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/roulette/graphics.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "touch_screen.h"

#include "res/sound/pl_sound_data.naix"

#define ROULETTE_BUTTON_START 0
#define ROULETTE_BUTTON_STOP  1
#define ROULETTE_BUTTON_CLEAR 2

typedef struct Poketch_Roulette {
    u8 state;
    u8 subState;
    u8 shouldExit;
    u8 currentlyDrawing;
    RouletteData rouletteData;
    RouletteGraphics *graphics;
    PoketchSystem *poketchSys;
    PoketchButtonManager *buttonManager;
    enum ButtonManagerState buttonState;
    u32 button;
} PoketchRoulette;

typedef BOOL (*StateFunc)(PoketchRoulette *);

enum RouletteState {
    STATE_LOAD_APP = 0,
    STATE_UPDATE_LOOP,
    STATE_SHUTDOWN,
};

static void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
BOOL Init(PoketchRoulette *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);
void Free(PoketchRoulette *appData);
void Exit(void *appData);
void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData);

void Task_Main(SysTask *task, void *appData);
void ChangeState(PoketchRoulette *appData, enum RouletteState newState);
BOOL State_LoadApp(PoketchRoulette *appData);
BOOL State_UpdateApp(PoketchRoulette *appData);
BOOL State_UnloadApp(PoketchRoulette *appData);

BOOL GetTouchStartPosition(PoketchRoulette *appData);
BOOL GetTouchContinuePosition(PoketchRoulette *appData);
void UpdatePixelsOnPath(PoketchRoulette *appData, u32 x, u32 y, u32 endX, u32 endY);
void ClearPixelArray(RouletteData *rouletteData);

void NitroStaticInit(void);

BOOL New(void **appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

BOOL Init(PoketchRoulette *appData, PoketchSystem *poketchSys, BgConfig *bgConfig, u32 appID);

void Free(PoketchRoulette *appData);

void Task_Main(SysTask *task, void *appData);

void ButtonCallback(u32 buttonID, u32 buttonState, u32 touchState, void *appData)
{
    PoketchRoulette *roulette = appData;

    roulette->buttonState = buttonState;
    roulette->button = buttonID;
}

void Exit(void *appData)
{
    ((PoketchRoulette *)appData)->shouldExit = TRUE;
}

void ChangeState(PoketchRoulette *appData, enum RouletteState newState)
{
    if (appData->shouldExit == FALSE) {
        appData->state = newState;
    } else {
        appData->state = STATE_SHUTDOWN;
    }

    appData->subState = 0;
}

BOOL State_LoadApp(PoketchRoulette *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_INIT);
        appData->subState++;
        break;
    case 1:
        if (PoketchRouletteGraphics_TaskIsNotActive(appData->graphics, ROULETTE_GRAPHICS_INIT)) {
            PoketchSystem_NotifyAppLoaded(appData->poketchSys);
            ChangeState(appData, STATE_UPDATE_LOOP);
        }
        break;
    }

    return FALSE;
}

BOOL State_UpdateApp(PoketchRoulette *appData)
{
    if (appData->shouldExit) {
        ChangeState(appData, STATE_SHUTDOWN);
    }

    switch (appData->subState) {
    case 0:
        if (PoketechSystem_IsRunningTask(appData->poketchSys)) {
            break;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            switch (appData->button) {
            case ROULETTE_BUTTON_START:
                appData->rouletteData.playButtonPressed = TRUE;
                appData->rouletteData.stopButtonPressed = FALSE;
                appData->rouletteData.clearButtonPressed = TRUE;
                PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
                PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_RUN_SPINNER);
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                appData->subState = 1;
                break;
            case ROULETTE_BUTTON_STOP:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                break;
            case ROULETTE_BUTTON_CLEAR:
                appData->rouletteData.clearButtonPressed = TRUE;
                PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                appData->subState = 3;
                break;
            }

            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            break;
        }

        if (appData->currentlyDrawing) {
            u32 prevX = appData->rouletteData.x;
            u32 prevY = appData->rouletteData.y;

            if (GetTouchContinuePosition(appData)) {
                UpdatePixelsOnPath(appData, prevX, prevY, appData->rouletteData.x, appData->rouletteData.y);
            } else {
                appData->currentlyDrawing = FALSE;
            }
        } else if (GetTouchStartPosition(appData)) {
            PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_DRAWING);
            appData->currentlyDrawing = TRUE;
        }
        break;
    case 1:
        if (appData->buttonState == BUTTON_MANAGER_STATE_TOUCH) {
            switch (appData->button) {
            case ROULETTE_BUTTON_CLEAR:
            case ROULETTE_BUTTON_START:
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
                break;
            case ROULETTE_BUTTON_STOP:
                appData->rouletteData.playButtonPressed = TRUE;
                appData->rouletteData.stopButtonPressed = TRUE;
                appData->rouletteData.clearButtonPressed = TRUE;
                PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
                PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_STOP_SPINNER);
                PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
                appData->subState = 2;
                break;
            }

            appData->buttonState = BUTTON_MANAGER_STATE_NULL;
            break;
        }
        break;
    case 2:
        if (PoketchRouletteGraphics_TaskIsNotActive(appData->graphics, ROULETTE_GRAPHICS_STOP_SPINNER)) {
            appData->rouletteData.playButtonPressed = FALSE;
            appData->rouletteData.stopButtonPressed = TRUE;
            appData->rouletteData.clearButtonPressed = FALSE;
            PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
            appData->subState = 0;
        }
        break;
    case 3:
        if (appData->buttonState == BUTTON_MANAGER_STATE_DRAGGING) {
            appData->rouletteData.clearButtonPressed = FALSE;
            PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
            appData->subState = 0;
            break;
        }

        if (appData->buttonState == BUTTON_MANAGER_STATE_TAP) {
            appData->rouletteData.clearButtonPressed = FALSE;
            ClearPixelArray(&appData->rouletteData);
            PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_BUTTONS);
            PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_CLEAR_DRAWING);
            appData->subState = 0;
            break;
        }
        break;
    }

    return FALSE;
}

BOOL GetTouchStartPosition(PoketchRoulette *appData)
{
    u32 x, y;

    if (PoketchSystem_GetDisplayHeldCoords(&x, &y)) {
        if ((x - POKETCH_SCREEN_MIN_X < DRAWING_REGION_WIDTH - 1) & (y - POKETCH_SCREEN_MIN_Y < DRAWING_REGION_HEIGHT - 1)) {
            x = (x - POKETCH_SCREEN_MIN_X) / 2;
            y = (y - POKETCH_SCREEN_MIN_Y) / 2;

            if (appData->rouletteData.pixels[x][y] == 0) {
                appData->rouletteData.pixels[x][y] = 1;
                appData->rouletteData.x = x;
                appData->rouletteData.y = y;
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL GetTouchContinuePosition(PoketchRoulette *appData)
{
    u32 x, y;

    if (PoketchSystem_GetDisplayHeldCoords(&x, &y)) {
        if ((x - POKETCH_SCREEN_MIN_X < DRAWING_REGION_WIDTH - 1) & (y - POKETCH_SCREEN_MIN_Y < DRAWING_REGION_HEIGHT - 1)) {
            x = (x - POKETCH_SCREEN_MIN_X) / 2;
            y = (y - POKETCH_SCREEN_MIN_Y) / 2;

            appData->rouletteData.x = x;
            appData->rouletteData.y = y;

            return TRUE;
        }
    }
    return FALSE;
}

void UpdatePixelsOnPath(PoketchRoulette *appData, u32 x, u32 y, u32 endX, u32 endY)
{
    fx32 minorAxisStep;

    if ((y == endY) && (x == endX)) {
        return;
    }

    u32 deltaX = endX > x ? endX - x : x - endX;
    u32 deltaY = endY > y ? endY - y : y - endY;

    if (deltaX > deltaY) {
        u32 xStep = endX > x ? 1 : -1;

        if (deltaX) {
            minorAxisStep = (endY - y) * FX32_ONE;
            minorAxisStep /= (s32)deltaX;
        } else {
            minorAxisStep = 0;
        }

        fx32 minorAxis = (y << FX32_SHIFT) + minorAxisStep;
        x += xStep;

        while (x != endX) {
            u32 minorAxisRounded = minorAxis >> FX32_SHIFT;

            if ((x < DRAWING_REGION_WIDTH) && (minorAxisRounded < DRAWING_REGION_HEIGHT)) {
                if (appData->rouletteData.pixels[x][minorAxisRounded] == 0) {
                    appData->rouletteData.pixels[x][minorAxisRounded] = 0;
                    appData->rouletteData.x = x;
                    appData->rouletteData.y = minorAxisRounded;
                    PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_DRAWING);
                }
            }

            x += xStep;
            minorAxis += minorAxisStep;
        }
    } else {
        u32 yStep = endY > y ? 1 : -1;

        if (deltaY) {
            minorAxisStep = (endX - x) * FX32_ONE;
            minorAxisStep /= (s32)deltaY;
        } else {
            minorAxisStep = 0;
        }

        fx32 minorAxis = (x << FX32_SHIFT) + minorAxisStep;
        y += yStep;

        while (y != endY) {
            u32 minorAxisRounded = minorAxis >> FX32_SHIFT;

            if ((y < DRAWING_REGION_HEIGHT) && (minorAxisRounded < DRAWING_REGION_WIDTH)) {
                if (appData->rouletteData.pixels[minorAxisRounded][y] == 0) {
                    appData->rouletteData.pixels[minorAxisRounded][y] = 1;
                    appData->rouletteData.x = minorAxisRounded;
                    appData->rouletteData.y = y;
                    PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_DRAWING);
                }
            }

            y += yStep;
            minorAxis += minorAxisStep;
        }
    }

    if ((endY < DRAWING_REGION_HEIGHT) && (endX < DRAWING_REGION_WIDTH)) {
        appData->rouletteData.x = endX;
        appData->rouletteData.y = endY;
        PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_UPDATE_DRAWING);
    }
}

BOOL State_UnloadApp(PoketchRoulette *appData)
{
    switch (appData->subState) {
    case 0:
        PoketchRouletteGraphics_StartTask(appData->graphics, ROULETTE_GRAPHICS_FREE);
        appData->subState++;
        break;
    case 1:
        if (PoketchRouletteGraphics_NoActiveTasks(appData->graphics)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

void ClearPixelArray(RouletteData *rouletteData)
{
    for (int x = 0; x < DRAWING_REGION_WIDTH; x++) {
        for (int y = 0; y < DRAWING_REGION_HEIGHT; y++) {
            rouletteData->pixels[x][y] = 0;
        }
    }
}
