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

static void SetupSprites(LinkSearcherGraphics *graphics, const LinkResults *results);
static void UnloadSprites(LinkSearcherGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_ShowIntroScreen(SysTask *task, void *taskMan);
static void Task_Searching(SysTask *task, void *taskMan);
static void Task_ShowUnusableError(SysTask *task, void *taskMan);
static void Task_ShowDontMoveError(SysTask *task, void *taskMan);
static void Task_ShowResults(SysTask *task, void *taskMan);
static void Task_Unused(SysTask *task, void *taskMan);

void PrintIntroMessage(LinkSearcherGraphics *graphics);
static void PrintSearchingMessage(LinkSearcherGraphics *graphics);
static void PrintUnusableError(LinkSearcherGraphics *graphics);
static void PrintDontMoveError(LinkSearcherGraphics *graphics);
static void PrintSearchResults(LinkSearcherGraphics *graphics, const LinkResults *results);

BOOL PoketchLinkSearcherGraphics_New(LinkSearcherGraphics **dest, const LinkResults *results, BgConfig *bgConfig);

void PoketchLinkSearchGraphics_Free(LinkSearcherGraphics *graphics);

void SetupSprites(LinkSearcherGraphics *graphics, const LinkResults *results);

void UnloadSprites(LinkSearcherGraphics *graphics);

extern const PoketchTask sLinkSearcherTasks[9];

void PoketchLinkSearcherGraphics_StartTask(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

BOOL PoketchLinkSearcherGraphics_TaskIsNotActive(LinkSearcherGraphics *graphics, enum LinkSearcherGraphicsTask taskID);

BOOL PoketchLinkSearcherGraphics_NoActiveTasks(LinkSearcherGraphics *graphics);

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
    LinkSearcherGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_InitFromTemplate(graphics->bgConfig, BG_LAYER_SUB_2, &bgTemplate, BG_TYPE_STATIC);

    u32 tileCount = Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__POKETCH, link_searcher_bg_tiles_NCGR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    tileCount /= TILE_SIZE_4BPP;

    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__POKETCH, link_searcher_NSCR_lz, graphics->bgConfig, BG_LAYER_SUB_2, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    PoketchGraphics_LoadActivePalette(0, 0);

    Window_Add(graphics->bgConfig, &graphics->window, BG_LAYER_SUB_2, 2, 2, 24, 20, 0, tileCount);
    Window_PutToTilemap(&graphics->window);

    PrintIntroMessage(graphics);
    Bg_CopyTilemapBufferToVRAM(graphics->bgConfig, BG_LAYER_SUB_2);

    GXSDispCnt dispCnt = GXS_GetDispCnt();
    GXS_SetVisiblePlane(dispCnt.visiblePlane | GX_PLANEMASK_BG2);

    EndTask(taskMan);
}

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
