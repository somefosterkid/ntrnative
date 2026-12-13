#include "applications/poketch/unused/2/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task_manager.h"

#include "res/graphics/poketch/poketch.naix"

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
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

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_PressButton(SysTask *task, void *taskMan);

void Task_ReleaseButton(SysTask *task, void *taskMan);

void UpdateButtonPosition(UnusedApp2Graphics *graphics, u32 buttonID, BOOL showIcon, BOOL isPressed)
{
    static const u16 tilemapButtonIndex[] = {
        66,
        84,
        290,
        308,
        514,
        532,
    };
    u16 *tilemapBuffer;
    int j, i, tile;

    tilemapBuffer = Bg_GetTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    tilemapBuffer += tilemapButtonIndex[buttonID];
    tile = showIcon ? (36 * 2) * (buttonID + 1) : 0;

    if (isPressed) {
        tile += 36;
    }

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            tilemapBuffer[j] = tile++;
        }

        tilemapBuffer += POKETCH_WIDTH_TILES;
    }
}
