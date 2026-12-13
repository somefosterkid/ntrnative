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

BOOL PoketchDotArtistGraphics_New(DotArtistGraphics **dest, const DotArt *dotArt, BgConfig *bgConfig);

void PoketchDotArtistGraphics_Free(DotArtistGraphics *graphics);

const PoketchTask sDotArtistGraphicsTasks[] = {
    { DOT_ARTIST_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { DOT_ARTIST_GRAPHICS_UPDATE, Task_UpdateCanvas, 0 },
    { DOT_ARTIST_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { 0 }
};

void PoketchDotArtistGraphics_StartTask(DotArtistGraphics *graphics, enum DotArtistGraphicsTask taskID);

BOOL PoketchDotArtistGraphics_TaskIsNotActive(DotArtistGraphics *graphics, enum DotArtistGraphicsTask taskID);

BOOL PoketchDotArtistGraphics_NoActiveTasks(DotArtistGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void GenerateDotTiles(BgConfig *bgConfig);

void Task_UpdateCanvas(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void UpdateTilemap(BgConfig *bgConfig, const DotArt *dotArt);
