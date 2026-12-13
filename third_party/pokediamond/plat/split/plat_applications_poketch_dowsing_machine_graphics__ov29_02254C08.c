#include "applications/poketch/dowsing_machine/graphics.h"

#include <nitro.h>

#include "applications/poketch/poketch_animation.h"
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
static void Task_StartRadarPing(SysTask *task, void *taskMan);
static void Task_ShowRadarPing(SysTask *task, void *taskMan);
static void Task_ShowRadarPingRepeat(SysTask *task, void *taskMan);
static void Task_ShowNearbyItems(SysTask *task, void *taskMan);

BOOL SetupSprites(DowsingMachineGraphics *graphics);
static void SetItemSpritePositions(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);
static void HideAllSprites(DowsingMachineGraphics *graphics);
static void ShowNearbyItems(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);
static BOOL CheckItemAnimationComplete(DowsingMachineGraphics *graphics);

BOOL PoketchDowsingMachineGraphics_New(DowsingMachineGraphics **dest, const DowsingMachineData *dowsingData, BgConfig *bgConfig);

BOOL SetupSprites(DowsingMachineGraphics *graphics)
{
    static const PoketchAnimation_AnimationData radarAnimData = {
        .translation = { 0 },
        .animIdx = 0,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 0,
        .hasAffineTransform = TRUE,
    };
    static const PoketchAnimation_AnimationData itemAnimData = {
        .translation = { 0 },
        .animIdx = 1,
        .flip = NNS_G2D_RENDERERFLIP_NONE,
        .oamPriority = 2,
        .priority = 1,
        .hasAffineTransform = FALSE,
    };

    if (PoketchAnimation_LoadSpriteFromNARC(&graphics->animData, NARC_INDEX_GRAPHIC__POKETCH, dowsing_machine_cell_NCER_lz, dowsing_machine_anim_NANR_lz, HEAP_ID_POKETCH_APP)) {

        Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, dowsing_machine_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
        graphics->radarSprite = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &radarAnimData, &graphics->animData);
        PoketchAnimation_HideSprite(graphics->radarSprite, TRUE);

        for (int i = 0; i < MAX_DOWSING_ITEMS; i++) {
            graphics->itemSprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &itemAnimData, &graphics->animData);
            PoketchAnimation_HideSprite(graphics->itemSprites[i], TRUE);
        }

        return TRUE;
    }

    return FALSE;
}

void PoketchDowsingMachineGraphics_Free(DowsingMachineGraphics *graphics);

extern const PoketchTask sDowsingMachineTasks[4];

void PoketchDowsingMachineGraphics_StartTask(DowsingMachineGraphics *graphics, enum DowsingMachineGraphicsTask taskID);

BOOL PoketchDowsingMachineGraphics_TaskIsNotActive(DowsingMachineGraphics *graphics, enum DowsingMachineGraphicsTask taskID);

BOOL PoketchDowsingMachineGraphics_NoActiveTasks(DowsingMachineGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_StartRadarPing(SysTask *task, void *taskMan);

void Task_ShowRadarPing(SysTask *task, void *taskMan);

void Task_ShowRadarPingRepeat(SysTask *task, void *taskMan);

void Task_ShowNearbyItems(SysTask *task, void *taskMan);

void SetItemSpritePositions(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);

void ShowNearbyItems(DowsingMachineGraphics *graphics, const DowsingMachineData *dowsingData);

BOOL CheckItemAnimationComplete(DowsingMachineGraphics *graphics);

void HideAllSprites(DowsingMachineGraphics *graphics);

void PoketchDowsingMachineGraphics_StopAllAnimations(DowsingMachineGraphics *graphics);
