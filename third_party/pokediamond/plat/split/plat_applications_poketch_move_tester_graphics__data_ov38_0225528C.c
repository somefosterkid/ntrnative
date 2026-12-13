#include "applications/poketch/move_tester/graphics.h"

#include "nitro/fx/fx.h"
#include <nitro.h>

#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "generated/pokemon_types.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "palette.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "res/text/bank/poketch_move_tester.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

const PoketchAnimation_AnimationData sPoketchMoveTester_AnimDataButtons[] = {
    {
        .translation = { FX32_CONST(28), FX32_CONST(128) },
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    },
    {
        .translation = { FX32_CONST(116), FX32_CONST(128) },
        .animIdx = 2,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    },
    {
        .translation = { FX32_CONST(108), FX32_CONST(40) },
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    },
    {
        .translation = { FX32_CONST(196), FX32_CONST(40) },
        .animIdx = 2,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    },
    {
        .translation = { FX32_CONST(108), FX32_CONST(72) },
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    },
    {
        .translation = { FX32_CONST(196), FX32_CONST(72) },
        .animIdx = 2,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = 0,
    }
};

const PoketchAnimation_AnimationData sPoketchMoveTester_AnimDataExclamation = {
    .translation = { FX32_CONST(44), FX32_CONST(48) },
    .animIdx = 5,
    .flip = NNS_G2D_RENDERERFLIP_NONE,
    .oamPriority = 2,
    .priority = 0,
    .hasAffineTransform = 0,
};

const BgTemplate sMoveTesterBgTemplate = {
    .x = 0,
    .y = 0,
    .bufferSize = 0x800,
    .baseTile = 0,
    .screenSize = BG_SCREEN_SIZE_256x256,
    .colorMode = GX_BG_COLORMODE_16,
    .screenBase = GX_BG_SCRBASE_0x7000,
    .charBase = GX_BG_CHARBASE_0x00000,
    .bgExtPltt = GX_BG_EXTPLTT_01,
    .priority = 2,
    .areaOver = 0,
    .mosaic = FALSE,
};

void SetupSprites(PoketchMoveTesterGraphics *graphics);
void UnloadSprites(PoketchMoveTesterGraphics *graphics);
void AddWindows(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData, u32 baseTile);
void RemoveWindows(PoketchMoveTesterGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawAppScreen(SysTask *task, void *taskMan);
void Task_FreeWindowsAndBG(SysTask *task, void *taskMan);
void Task_ButtonPressed(SysTask *task, void *taskMan);
void Task_ButtonReleased(SysTask *task, void *taskMan);
void Task_UpdateGraphics(SysTask *task, void *taskMan);

void UpdateGraphics(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData);
void AddTypeText(PoketchMoveTesterGraphics *graphics, Window *window, enum PokemonType type);
void AddEffectivenessText(PoketchMoveTesterGraphics *graphics, Window *window, u32 exclamCount);
void DisplayExclamation(PoketchMoveTesterGraphics *graphics, u32 exclamCount);

BOOL PoketchMoveTesterGraphics_New(PoketchMoveTesterGraphics **dest, const MoveTesterData *moveTesterData, BgConfig *bgConfig);

void SetupSprites(PoketchMoveTesterGraphics *graphics);

void UnloadSprites(PoketchMoveTesterGraphics *graphics);

void PoketchMoveTesterGraphics_Free(PoketchMoveTesterGraphics *graphics);

const PoketchTask sMoveTesterTasks[] = {
    { MOVE_TESTER_GRAPHICS_INIT, Task_DrawAppScreen, 0 },
    { MOVE_TESTER_GRAPHICS_FREE, Task_FreeWindowsAndBG, 0 },
    { MOVE_TESTER_GRAPHICS_BUTTON_PRESSED, Task_ButtonPressed, 0 },
    { MOVE_TESTER_GRAPHICS_BUTTON_RELEASED, Task_ButtonReleased, 0 },
    { MOVE_TESTER_GRAPHICS_UPDATE, Task_UpdateGraphics, 0 },
    { 0 }
};

void PoketchMoveTesterGraphics_StartTask(PoketchMoveTesterGraphics *graphics, enum MoveTesterGraphicsTask taskID);

BOOL PoketchMoveTesterGraphics_TaskIsNotActive(PoketchMoveTesterGraphics *graphics, enum MoveTesterGraphicsTask taskID);

BOOL PoketchMoveTesterGraphics_NoActiveTasks(PoketchMoveTesterGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawAppScreen(SysTask *task, void *taskMan);

void AddWindows(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData, u32 baseTile);

void RemoveWindows(PoketchMoveTesterGraphics *graphics);

void Task_FreeWindowsAndBG(SysTask *task, void *taskMan);

void Task_ButtonPressed(SysTask *task, void *taskMan);

void Task_ButtonReleased(SysTask *task, void *taskMan);

void Task_UpdateGraphics(SysTask *task, void *taskMan);

void UpdateGraphics(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData);

void AddTypeText(PoketchMoveTesterGraphics *graphics, Window *window, enum PokemonType type);

void AddEffectivenessText(PoketchMoveTesterGraphics *graphics, Window *window, u32 exclamCount);

void DisplayExclamation(PoketchMoveTesterGraphics *graphics, u32 exclamCount);
