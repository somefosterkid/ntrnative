#include "applications/poketch/unused/2/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_PressButton(SysTask *task, void *taskMan);
static void Task_ReleaseButton(SysTask *task, void *taskMan);
void UpdateButtonPosition(UnusedApp2Graphics *graphics, u32 buttonID, BOOL showIcon, BOOL isPressed);

BOOL PoketchUnusedApp2Graphics_New(UnusedApp2Graphics **dest, const Unused2Data *data, BgConfig *bgConfig);

void PoketchUnusedApp2Graphics_Free(UnusedApp2Graphics *graphics);

extern const PoketchTask sUnusedApp2Tasks[5];

void PoketchUnusedApp2Graphics_StartTask(UnusedApp2Graphics *graphics, u32 taskID);

BOOL PoketchUnusedApp2Graphics_TaskIsNotActive(UnusedApp2Graphics *graphics, u32 taskID);

BOOL PoketchUnusedApp2Graphics_NoActiveTasks(UnusedApp2Graphics *graphics);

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
    UnusedApp2Graphics *graphics = PoketchTask_GetTaskData(taskMan);
    const Unused2Data *appData = PoketchTask_GetConstTaskData(taskMan);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &bgTemplate, BG_TYPE_STATIC);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, unused_menu_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, unused_menu_NSCR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);

    PoketchGraphics_LoadActivePalette(0, 0);

    for (int i = 0; i < NUM_BUTTONS; i++) {
        UpdateButtonPosition(graphics, i, appData->buttonUnlocked[i], FALSE);
    }

    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    GXSDispCnt dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2);

    EndTask(taskMan);
}

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_PressButton(SysTask *task, void *taskMan);

void Task_ReleaseButton(SysTask *task, void *taskMan);

void UpdateButtonPosition(UnusedApp2Graphics *graphics, u32 buttonID, BOOL showIcon, BOOL isPressed);
