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
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_RefreshMap(SysTask *task, void *taskMan);
void Task_UpdatePlayerPosition(SysTask *task, void *taskData);

void SetupSprites(BerrySearcherGraphics *graphics);
void UnloadSprites(BerrySearcherGraphics *graphics);
void SetBerryPositions(BerrySearcherGraphics *graphics);

BOOL PoketchBerrySearcherGraphics_New(BerrySearcherGraphics **dest, const BerrySearcherData *mapData, BgConfig *bgConfig);

void PoketchBerrySearcherGraphics_Free(BerrySearcherGraphics *graphics);

const PoketchTask sBerrySearcherTasks[] = {
    { BERRY_SEARCHER_GRAPHICS_INIT, Task_DrawBackground, 0 },
    { BERRY_SEARCHER_GRAPHICS_FREE, Task_FreeBackground, 0 },
    { BERRY_SEARCHER_GRAPHICS_REFRESH, Task_RefreshMap, 0 },
    { 0 }
};

void PoketchBerrySearcherGraphics_StartTask(BerrySearcherGraphics *graphics, enum BerrySearcherGraphicsTask taskID);

BOOL PoketchBerrySearcherGraphics_TaskIsNotActive(BerrySearcherGraphics *graphics, enum BerrySearcherGraphicsTask taskID);

BOOL PoketchBerrySearcherGraphics_NoActiveTasks(BerrySearcherGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void AddMapLegend(BerrySearcherGraphics *graphics, u32 tileOffset);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_RefreshMap(SysTask *task, void *taskMan);

void SetupSprites(BerrySearcherGraphics *graphics);

void SetBerryPositions(BerrySearcherGraphics *graphics);

void UnloadSprites(BerrySearcherGraphics *graphics);

void Task_UpdatePlayerPosition(SysTask *task, void *taskData);
