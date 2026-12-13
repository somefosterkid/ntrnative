#include "applications/poketch/dot_artist/graphics.h"

#include <nitro.h>

#include "constants/graphics.h"

#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "heap.h"
#include "sys_task_manager.h"

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_UpdateCanvas(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);

static void GenerateDotTiles(BgConfig *bgConfig);
void UpdateTilemap(BgConfig *bgConfig, const DotArt *dotArt);

BOOL PoketchDotArtistGraphics_New(DotArtistGraphics **dest, const DotArt *dotArt, BgConfig *bgConfig);

void PoketchDotArtistGraphics_Free(DotArtistGraphics *graphics);

extern const PoketchTask sDotArtistGraphicsTasks[4];

void PoketchDotArtistGraphics_StartTask(DotArtistGraphics *graphics, enum DotArtistGraphicsTask taskID);

BOOL PoketchDotArtistGraphics_TaskIsNotActive(DotArtistGraphics *graphics, enum DotArtistGraphicsTask taskID);

BOOL PoketchDotArtistGraphics_NoActiveTasks(DotArtistGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void GenerateDotTiles(BgConfig *bgConfig);

void Task_UpdateCanvas(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void UpdateTilemap(BgConfig *bgConfig, const DotArt *dotArt)
{
    static const u8 tileAssignments[] = {
        4, 15, 8, 1
    };
    int x, y;

    u16 *tilemapBuffer = Bg_GetTilemapBuffer(bgConfig, BG_LAYER_SUB_2);
    tilemapBuffer += ((POKETCH_SCREEN_TILE_OFFSET_Y * POKETCH_WIDTH_TILES) + POKETCH_SCREEN_TILE_OFFSET_X);

    for (y = 0; y < CANVAS_HEIGHT; y++) {
        for (x = 0; x < CANVAS_WIDTH; x++) {
            tilemapBuffer[x] = tileAssignments[dotArt->dots[y][x] - 1];
        }

        tilemapBuffer += POKETCH_WIDTH_TILES;
    }
}
