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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define SPRITE_DS           0
#define SPRITE_WIFI_BARS    1
#define SPRITE_ERROR_BUBBLE 2
#define SPRITE_CONNECTED    3

void SetupSprites(LinkSearcherGraphics *graphics, const LinkResults *results);
void UnloadSprites(LinkSearcherGraphics *graphics);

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

BOOL PoketchLinkSearcherGraphics_New(LinkSearcherGraphics **dest, const LinkResults *results, BgConfig *bgConfig);

void PoketchLinkSearchGraphics_Free(LinkSearcherGraphics *graphics);

void SetupSprites(LinkSearcherGraphics *graphics, const LinkResults *results);

void UnloadSprites(LinkSearcherGraphics *graphics);

const PoketchTask sLinkSearcherTasks[] = {
    { LINK_SEARCHER_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { LINK_SEARCHER_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { LINK_SEARCHER_GRAPHICS_INTRO, Task_ShowIntroScreen, 0 },
    { LINK_SEARCHER_GRAPHICS_SEARCHING, Task_Searching, 0 },
    { LINK_SEARCHER_GRAPHICS_UNUSABLE, Task_ShowUnusableError, 0 },
    { LINK_SEARCHER_GRAPHICS_DONT_MOVE, Task_ShowDontMoveError, 0 },
    { LINK_SEARCHER_GRAPHICS_RESULTS, Task_ShowResults, 0 },
    { LINK_SEARCHER_GRAPHICS_UNUSED, Task_Unused, 0 },
    { 0 }
};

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
