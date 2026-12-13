#include "applications/poketch/berry_searcher/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_map.h"
#include "applications/poketch/poketch_system.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "string_gf.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "text.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define ANIM_INDEX_CURSOR          0
#define ANIM_INDEX_BERRY           7
#define ANIM_INDEX_HIDDEN_LOCATION 14

void AddMapLegend(BerrySearcherGraphics *graphics, u32 tileOffset);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_RefreshMap(SysTask *task, void *taskMan);
static void Task_UpdatePlayerPosition(SysTask *task, void *taskData);

void SetupSprites(BerrySearcherGraphics *graphics);
static void UnloadSprites(BerrySearcherGraphics *graphics);
static void SetBerryPositions(BerrySearcherGraphics *graphics);

BOOL PoketchBerrySearcherGraphics_New(BerrySearcherGraphics **dest, const BerrySearcherData *mapData, BgConfig *bgConfig);

void PoketchBerrySearcherGraphics_Free(BerrySearcherGraphics *graphics);

extern const PoketchTask sBerrySearcherTasks[4];

void PoketchBerrySearcherGraphics_StartTask(BerrySearcherGraphics *graphics, enum BerrySearcherGraphicsTask taskID);

BOOL PoketchBerrySearcherGraphics_TaskIsNotActive(BerrySearcherGraphics *graphics, enum BerrySearcherGraphicsTask taskID);

BOOL PoketchBerrySearcherGraphics_NoActiveTasks(BerrySearcherGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan)
{
    static const BgTemplate bgTemplate = {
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
        .mosaic = TRUE,
    };

    BerrySearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    G2S_SetBGMosaicSize(0, 0);
    G2S_SetOBJMosaicSize(0, 0);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &bgTemplate, BG_TYPE_STATIC);

    u32 tileCount = Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, map_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    tileCount /= TILE_SIZE_4BPP;

    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, berry_searcher_NSCR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);

    PoketchGraphics_LoadActivePalette(0, 0);
    AddMapLegend(graphics, tileCount);

    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    GXSDispCnt dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2);

    SetupSprites(graphics);
    EndTask(taskMan);
}

void AddMapLegend(BerrySearcherGraphics *graphics, u32 tileOffset);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RefreshMap(SysTask *task, void *taskMan);

void SetupSprites(BerrySearcherGraphics *graphics);

void SetBerryPositions(BerrySearcherGraphics *graphics);

void UnloadSprites(BerrySearcherGraphics *graphics);

void Task_UpdatePlayerPosition(SysTask *task, void *taskData);
