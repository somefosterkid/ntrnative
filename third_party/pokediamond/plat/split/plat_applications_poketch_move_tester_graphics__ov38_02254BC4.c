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

extern const PoketchAnimation_AnimationData sPoketchMoveTester_AnimDataButtons[6];

extern const PoketchAnimation_AnimationData sPoketchMoveTester_AnimDataExclamation;

extern const BgTemplate sMoveTesterBgTemplate;

void SetupSprites(PoketchMoveTesterGraphics *graphics);
static void UnloadSprites(PoketchMoveTesterGraphics *graphics);
static void AddWindows(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData, u32 baseTile);
static void RemoveWindows(PoketchMoveTesterGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawAppScreen(SysTask *task, void *taskMan);
static void Task_FreeWindowsAndBG(SysTask *task, void *taskMan);
static void Task_ButtonPressed(SysTask *task, void *taskMan);
static void Task_ButtonReleased(SysTask *task, void *taskMan);
static void Task_UpdateGraphics(SysTask *task, void *taskMan);

static void UpdateGraphics(PoketchMoveTesterGraphics *graphics, const MoveTesterData *moveTesterData);
static void AddTypeText(PoketchMoveTesterGraphics *graphics, Window *window, enum PokemonType type);
static void AddEffectivenessText(PoketchMoveTesterGraphics *graphics, Window *window, u32 exclamCount);
static void DisplayExclamation(PoketchMoveTesterGraphics *graphics, u32 exclamCount);

BOOL PoketchMoveTesterGraphics_New(PoketchMoveTesterGraphics **dest, const MoveTesterData *moveTesterData, BgConfig *bgConfig)
{
    PoketchMoveTesterGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(PoketchMoveTesterGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, MOVE_TESTER_TASK_SLOTS);
        graphics->moveTesterData = moveTesterData;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        graphics->msgLoaderTypes = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x235, HEAP_ID_POKETCH_APP);
        graphics->msgLoaderEffectiveness = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x195, HEAP_ID_POKETCH_APP);
        graphics->string = String_Init(128, HEAP_ID_POKETCH_APP); // Possibly TRAINER_NAME_LEN + 1
        SetupSprites(graphics);
        *dest = graphics;

        return TRUE;
    }

    return FALSE;
}

void SetupSprites(PoketchMoveTesterGraphics *graphics);

void UnloadSprites(PoketchMoveTesterGraphics *graphics);

void PoketchMoveTesterGraphics_Free(PoketchMoveTesterGraphics *graphics);

extern const PoketchTask sMoveTesterTasks[6];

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
