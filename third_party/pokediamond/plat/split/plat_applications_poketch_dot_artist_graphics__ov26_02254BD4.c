#include "applications/poketch/dot_artist/graphics.h"

#include <nitro.h>

#include "constants/graphics.h"

#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task_manager.h"

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_UpdateCanvas(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);

void GenerateDotTiles(BgConfig *bgConfig);
void UpdateTilemap(BgConfig *bgConfig, const DotArt *dotArt);

BOOL PoketchDotArtistGraphics_New(DotArtistGraphics **dest, const DotArt *dotArt, BgConfig *bgConfig)
{
    DotArtistGraphics *graphics = Heap_Alloc(HEAP_ID_POKETCH_APP, sizeof(DotArtistGraphics));

    if (graphics != NULL) {
        PoketchTask_InitActiveTaskList(graphics->activeTasks, DOT_ARTIST_TASK_SLOTS);

        graphics->dotArt = dotArt;
        graphics->bgConfig = PoketchGraphics_GetBgConfig();

        if (graphics->bgConfig != NULL) {
            *dest = graphics;
            return TRUE;
        }
    }

    return FALSE;
}

void PoketchDotArtistGraphics_Free(DotArtistGraphics *graphics)
{
    if (graphics != NULL) {
        Heap_Free(graphics);
    }
}

extern const PoketchTask sDotArtistGraphicsTasks[4];

void PoketchDotArtistGraphics_StartTask(DotArtistGraphics *graphics, enum DotArtistGraphicsTask taskID)
{
    PoketchTask_Start(sDotArtistGraphicsTasks, taskID, graphics, graphics->dotArt, graphics->activeTasks, 2, HEAP_ID_POKETCH_APP);
}

BOOL PoketchDotArtistGraphics_TaskIsNotActive(DotArtistGraphics *graphics, enum DotArtistGraphicsTask taskID)
{
    return PoketchTask_TaskIsNotActive(graphics->activeTasks, taskID);
}

BOOL PoketchDotArtistGraphics_NoActiveTasks(DotArtistGraphics *graphics)
{
    return PoketchTask_NoActiveTasks(graphics->activeTasks);
}

void EndTask(PoketchTaskManager *taskMan)
{
    DotArtistGraphics *graphics = PoketchTask_GetTaskData(taskMan);
    PoketchTask_EndTask(graphics->activeTasks, taskMan);
}

void Task_DrawBackground(SysTask *task, void *taskMan);

void GenerateDotTiles(BgConfig *bgConfig);

void Task_UpdateCanvas(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void UpdateTilemap(BgConfig *bgConfig, const DotArt *dotArt);
