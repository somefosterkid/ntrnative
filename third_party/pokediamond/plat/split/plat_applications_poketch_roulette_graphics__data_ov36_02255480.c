#include "applications/poketch/roulette/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "math_util.h"
#include "poketch_memory.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define WINDOW_WIDTH_TILES  20
#define WINDOW_HEIGHT_TILES 19

void SetupSprites(RouletteGraphics *graphics, const RouletteData *rouletteData);
void UnloadSprites(RouletteGraphics *graphics);
void SetupWindow(RouletteGraphics *graphics, u32 baseTile);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_Unused(SysTask *task, void *taskMan);
void Task_UpdateDrawing(SysTask *task, void *taskMan);
void Task_Unused2(SysTask *task, void *taskMan);
void Task_UpdateButtonStates(SysTask *task, void *taskMan);
void Task_ClearDrawing(SysTask *task, void *taskMan);
void Task_RunSpinner(SysTask *task, void *taskMan);
void Task_StopSpinner(SysTask *task, void *taskMan);

BOOL PoketchRouletteGraphics_New(RouletteGraphics **dest, const RouletteData *rouletteData, BgConfig *bgConfig);

void PoketchRouletteGraphics_Free(RouletteGraphics *graphics);

void SetupSprites(RouletteGraphics *graphics, const RouletteData *rouletteData);

void UnloadSprites(RouletteGraphics *graphics);

const PoketchTask sRouletteTasks[] = {
    { ROULETTE_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { ROULETTE_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { ROULETTE_GRAPHICS_UNUSED, Task_Unused, 0 },
    { ROULETTE_GRAPHICS_UPDATE_DRAWING, Task_UpdateDrawing, 0 },
    { ROULETTE_GRAPHICS_UNUSED2, Task_Unused2, 0 },
    { ROULETTE_GRAPHICS_UPDATE_BUTTONS, Task_UpdateButtonStates, 0 },
    { ROULETTE_GRAPHICS_CLEAR_DRAWING, Task_ClearDrawing, 0 },
    { ROULETTE_GRAPHICS_RUN_SPINNER, Task_RunSpinner, 0 },
    { ROULETTE_GRAPHICS_STOP_SPINNER, Task_StopSpinner, 0 },
    { 0 }
};

void PoketchRouletteGraphics_StartTask(RouletteGraphics *graphics, enum RouletteGraphicsTask taskID);

BOOL PoketchRouletteGraphics_TaskIsNotActive(RouletteGraphics *graphics, enum RouletteGraphicsTask taskID);

BOOL PoketchRouletteGraphics_NoActiveTasks(RouletteGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void SetupWindow(RouletteGraphics *graphics, u32 baseTile);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_Unused(SysTask *task, void *taskMan);

void Task_UpdateDrawing(SysTask *task, void *taskMan);

void Task_Unused2(SysTask *task, void *taskMan);

void Task_UpdateButtonStates(SysTask *task, void *taskMan);

void Task_ClearDrawing(SysTask *task, void *taskMan);

void Task_RunSpinner(SysTask *task, void *taskMan);

void Task_StopSpinner(SysTask *task, void *taskMan);
