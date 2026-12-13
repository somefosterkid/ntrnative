#include "applications/poketch/link_searcher/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "string_gf.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/graphics/poketch/poketch.naix"
#include "res/sound/pl_sound_data.naix"
#include "res/text/bank/poketch_link_searcher.h"

#define SPRITE_DS           0
#define SPRITE_WIFI_BARS    1
#define SPRITE_ERROR_BUBBLE 2
#define SPRITE_CONNECTED    3

void SetupSprites(LinkSearcherGraphics *graphics, const LinkResults *results);
static void UnloadSprites(LinkSearcherGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_ShowIntroScreen(SysTask *task, void *taskMan);
static void Task_Searching(SysTask *task, void *taskMan);
static void Task_ShowUnusableError(SysTask *task, void *taskMan);
static void Task_ShowDontMoveError(SysTask *task, void *taskMan);
static void Task_ShowResults(SysTask *task, void *taskMan);
static void Task_Unused(SysTask *task, void *taskMan);

static void PrintIntroMessage(LinkSearcherGraphics *graphics);
static void PrintSearchingMessage(LinkSearcherGraphics *graphics);
static void PrintUnusableError(LinkSearcherGraphics *graphics);
static void PrintDontMoveError(LinkSearcherGraphics *graphics);
static void PrintSearchResults(LinkSearcherGraphics *graphics, const LinkResults *results);

BOOL PoketchLinkSearcherGraphics_New(LinkSearcherGraphics **dest, const LinkResults *results, BgConfig *bgConfig)
{
    LinkSearcherGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(LinkSearcherGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, LINK_SEARCHER_TASK_SLOTS);
        graphics->linkResults = results;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();
        graphics->animMan = PoketchGraphics_GetAnimationManager();
        graphics->msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 0x19a, HEAP_ID_POKETCH_APP);
        graphics->string = String_Init(96, HEAP_ID_POKETCH_APP);
        SetupSprites(graphics, results);
        *dest = graphics;

        return TRUE;
    }

    return FALSE;
}

void PoketchLinkSearchGraphics_Free(LinkSearcherGraphics *graphics);

void SetupSprites(LinkSearcherGraphics *graphics, const LinkResults *results);

void UnloadSprites(LinkSearcherGraphics *graphics);

extern const PoketchTask sLinkSearcherTasks[9];

void PoketchLinkSearcherGraphics_StartTask(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

BOOL PoketchLinkSearcherGraphics_TaskIsNotActive(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

BOOL PoketchLinkSearcherGraphics_NoActiveTasks(LinkSearcherGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_ShowIntroScreen(SysTask *task, void *taskMan);

void Task_Searching(SysTask *task, void *taskMan);

void Task_ShowUnusableError(SysTask *task, void *taskMan);

void Task_ShowDontMoveError(SysTask *task, void *taskMan);

void Task_ShowResults(SysTask *task, void *taskMan);

void Task_Unused(SysTask *task, void *taskMan);

void PrintIntroMessage(LinkSearcherGraphics *graphics);

void PrintSearchingMessage(LinkSearcherGraphics *graphics);

void PrintUnusableError(LinkSearcherGraphics *graphics);

void PrintDontMoveError(LinkSearcherGraphics *graphics);

void PrintSearchResults(LinkSearcherGraphics *graphics, const LinkResults *results);
