#include "applications/poketch/analog_watch/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void EndTask(PoketchTaskManager *graphics);
void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_UpdateTime(SysTask *task, void *taskMan);
static void Task_UpdateBrightness(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_Empty(SysTask *task, void *taskMan);

static BOOL SetupSprites(AnalogWatchGraphics *graphics);
void UpdateClockHandSprites(AnalogWatchGraphics *graphics);
static void UnloadSprites(AnalogWatchGraphics *graphics);

BOOL PoketchAnalogWatch_New(AnalogWatchGraphics **dest, const AnalogWatchData *watchData, BgConfig *bgConfig);

void PoketchAnalogWatchGraphics_Free(AnalogWatchGraphics *graphics);

void Task_Empty(SysTask *task, void *taskMan);

extern const PoketchTask sAnalogWatchTasks[5];

void PoketchAnalogWatchGraphics_StartTask(AnalogWatchGraphics *graphics, enum AnalogWatchGraphicsTask taskID);

BOOL PoketchAnalogWatchGraphics_TaskIsNotActive(AnalogWatchGraphics *graphics, enum AnalogWatchGraphicsTask taskID);

BOOL PoketchAnalogWatchGraphics_NoActiveTasks(AnalogWatchGraphics *graphics);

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
        .mosaic = FALSE,
    };
    GXSDispCnt dispCnt;
    AnalogWatchGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &bgTemplate, BG_TYPE_STATIC);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, watch_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, analog_watch_NSCR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);

    PoketchGraphics_LoadActivePalette(0, 0);
    UpdateClockHandSprites(graphics);

    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    EndTask(taskMan);
}

void Task_UpdateTime(SysTask *task, void *taskMan);

void Task_UpdateBrightness(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void UpdateClockHandSprites(AnalogWatchGraphics *graphics);

BOOL SetupSprites(AnalogWatchGraphics *graphics);

void UnloadSprites(AnalogWatchGraphics *graphics);
