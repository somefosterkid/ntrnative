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

extern const PoketchTask sDotArtistGraphicsTasks[4];

void PoketchDotArtistGraphics_StartTask(DotArtistGraphics *graphics, enum DotArtistGraphicsTask taskID);

BOOL PoketchDotArtistGraphics_TaskIsNotActive(DotArtistGraphics *graphics, enum DotArtistGraphicsTask taskID);

BOOL PoketchDotArtistGraphics_NoActiveTasks(DotArtistGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void GenerateDotTiles(BgConfig *bgConfig)
{
    u8 *tiles = Heap_Alloc(HEAP_ID_POKETCH_APP, TILE_SIZE_4BPP * PALETTE_SIZE);

    if (tiles) {
        u32 tileFillValue;

        for (int i = 0; i < PALETTE_SIZE; i++) {
            tileFillValue = (i << 28) | (i << 24) | (i << 20) | (i << 16) | (i << 12) | (i << 8) | (i << 4) | i;
            MI_CpuFillFast(tiles + i * TILE_SIZE_4BPP, tileFillValue, TILE_SIZE_4BPP);
        }

        Bg_LoadTiles(bgConfig, BG_LAYER_SUB_2, tiles, TILE_SIZE_4BPP * PALETTE_SIZE, 0);
        Heap_Free(tiles);
    }
}

void Task_UpdateCanvas(SysTask *task, void *taskMan)
{
    DotArtistGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    UpdateTilemap(graphics->bgConfig, graphics->dotArt);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    DotArtistGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void UpdateTilemap(BgConfig *bgConfig, const DotArt *dotArt);
