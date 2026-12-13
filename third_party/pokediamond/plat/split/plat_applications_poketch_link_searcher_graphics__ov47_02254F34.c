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

extern const PoketchTask sLinkSearcherTasks[9];

void PoketchLinkSearcherGraphics_StartTask(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

BOOL PoketchLinkSearcherGraphics_TaskIsNotActive(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

BOOL PoketchLinkSearcherGraphics_NoActiveTasks(LinkSearcherGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    LinkSearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    Window_Remove(&graphics->window);
    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);

    EndTask(taskMan);
}

void Task_ShowIntroScreen(SysTask *task, void *taskMan)
{
    LinkSearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_DS], FALSE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_WIFI_BARS], TRUE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_ERROR_BUBBLE], TRUE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_CONNECTED], TRUE);

    PrintIntroMessage(graphics);
    PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
    EndTask(taskMan);
}

void Task_Searching(SysTask *task, void *taskMan)
{
    LinkSearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_DS], FALSE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_WIFI_BARS], FALSE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_ERROR_BUBBLE], TRUE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_CONNECTED], TRUE);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_WIFI_BARS], 1);

    PrintSearchingMessage(graphics);
    PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
    EndTask(taskMan);
}

void Task_ShowUnusableError(SysTask *task, void *taskMan)
{
    LinkSearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_DS], FALSE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_WIFI_BARS], TRUE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_ERROR_BUBBLE], FALSE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_CONNECTED], TRUE);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_ERROR_BUBBLE], 2);
    PrintUnusableError(graphics);
    PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
    EndTask(taskMan);
}

void Task_ShowDontMoveError(SysTask *task, void *taskMan)
{
    LinkSearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_DS], FALSE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_WIFI_BARS], TRUE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_ERROR_BUBBLE], FALSE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_CONNECTED], TRUE);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_ERROR_BUBBLE], 2);
    PrintDontMoveError(graphics);
    PoketchSystem_PlaySoundEffect(SEQ_SE_DP_BEEP_sseq);
    EndTask(taskMan);
}

void Task_ShowResults(SysTask *task, void *taskMan)
{
    LinkSearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const LinkResults *results = PoketchTask_GetConstTaskData(taskMan);

    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_DS], TRUE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_WIFI_BARS], TRUE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_ERROR_BUBBLE], TRUE);
    PoketchAnimation_HideSprite(graphics->sprites[SPRITE_CONNECTED], FALSE);
    PoketchAnimation_UpdateAnimationIdx(graphics->sprites[SPRITE_CONNECTED], 0);

    PrintSearchResults(graphics, results);
    PoketchSystem_PlaySoundEffect(SEQ_SE_DP_POKETCH_003_sseq);
    EndTask(taskMan);
}

void Task_Unused(SysTask *task, void *taskMan)
{
    LinkSearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    const LinkResults *results = PoketchTask_GetConstTaskData(taskMan);

    PrintSearchResults(graphics, results);
    EndTask(taskMan);
}

void PrintIntroMessage(LinkSearcherGraphics *graphics);

void PrintSearchingMessage(LinkSearcherGraphics *graphics);

void PrintUnusableError(LinkSearcherGraphics *graphics);

void PrintDontMoveError(LinkSearcherGraphics *graphics);

void PrintSearchResults(LinkSearcherGraphics *graphics, const LinkResults *results);
