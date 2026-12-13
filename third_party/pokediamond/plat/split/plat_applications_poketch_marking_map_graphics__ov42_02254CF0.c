#include "applications/poketch/marking_map/graphics.h"

#include <nitro.h>

#include "generated/hidden_locations.h"
#include "generated/roaming_slots.h"

#include "applications/poketch/poketch_animation.h"
#include "applications/poketch/poketch_graphics.h"
#include "applications/poketch/poketch_map.h"
#include "applications/poketch/poketch_task.h"

#include "bg_window.h"
#include "graphics.h"
#include "heap.h"
#include "sys_task.h"

#include "res/graphics/poketch/poketch.naix"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

#define ANIMATION_INDEX_CURSOR          0
#define ANIMATION_INDEX_MARKER          1
#define ANIMATION_INDEX_MARKER_BIG      8
#define ANIMATION_INDEX_HIDDEN_LOCATION 14
#define ANIMATION_INDEX_ROAMER          18

void SetupSprites(MarkingMapGraphics *graphics, const MarkingMapData *mapData);
void UnloadSprites(MarkingMapGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);
void Task_DrawBackground(SysTask *task, void *taskMan);
void Task_FreeBackground(SysTask *task, void *taskMan);
void Task_UpdateMap(SysTask *task, void *taskData);

BOOL PoketchMarkingMapGraphics_New(MarkingMapGraphics **dest, const MarkingMapData *mapData, BgConfig *bgConfig);

void PoketchMarkingMapGraphics_Free(MarkingMapGraphics *graphics)
{
    if (graphics != NULL) {
        UnloadSprites(graphics);
        Heap_Free(graphics);
    }
}

void SetupSprites(MarkingMapGraphics *graphics, const MarkingMapData *mapData)
{
    Graphics_LoadObjectTiles(NARC_INDEX_GRAPHIC__POKETCH, map_NCGR_lz, DS_SCREEN_SUB, 0, 0, TRUE, HEAP_ID_POKETCH_APP);
    PoketchAnimation_LoadSpriteFromNARC(&graphics->animData, NARC_INDEX_GRAPHIC__POKETCH, map_cell_NCER_lz, map_anim_NANR_lz, HEAP_ID_POKETCH_APP);

    PoketchAnimation_AnimationData animData;
    animData.flip = NNS_G2D_RENDERERFLIP_NONE;
    animData.oamPriority = 2;
    animData.hasAffineTransform = FALSE;

    u32 x, y;
    PoketchMap_GetPositionOnMap(mapData->playerX, mapData->playerY, &x, &y);

    animData.translation.x = x << FX32_SHIFT;
    animData.translation.y = y << FX32_SHIFT;
    animData.priority = 1;
    animData.animIdx = ANIMATION_INDEX_CURSOR;
    graphics->playerCursorSprite = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->animData);

    animData.hasAffineTransform = TRUE;
    for (int i = 0; i < NUM_MARKING_MAP_ICONS; i++) {
        animData.translation.x = mapData->markers[i].x << FX32_SHIFT;
        animData.translation.y = mapData->markers[i].y << FX32_SHIFT;
        animData.priority = 2 + mapData->markers[i].priority;
        animData.animIdx = ANIMATION_INDEX_MARKER + i;
        graphics->markerSprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->animData);
    }

    for (int i = 0; i < HIDDEN_LOCATION_MAX; i++) {
        PoketchMap_GetHiddenLocationPosition(i, &x, &y);

        animData.translation.x = x << FX32_SHIFT;
        animData.translation.y = y << FX32_SHIFT;
        animData.priority = 9;
        animData.animIdx = ANIMATION_INDEX_HIDDEN_LOCATION + i;

        graphics->hiddenLocationSprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->animData);

        if (mapData->showHiddenLocation[i] == FALSE) {
            PoketchAnimation_HideSprite(graphics->hiddenLocationSprites[i], TRUE);
        }
    }

    for (int i = 0; i < 0x3; i++) {
        int positionFound = PoketchMap_GetPositionFromMapID(mapData->roamerData[i].mapID, &x, &y);

        animData.translation.x = x << FX32_SHIFT;
        animData.translation.y = y << FX32_SHIFT;
        animData.priority = 8;
        animData.animIdx = ANIMATION_INDEX_ROAMER;

        graphics->roamerSprites[i] = PoketchAnimation_SetupNewAnimatedSprite(graphics->animMan, &animData, &graphics->animData);

        if ((mapData->roamerData[i].isActive == FALSE) || (positionFound == FALSE)) {
            PoketchAnimation_HideSprite(graphics->roamerSprites[i], TRUE);
        }
    }

    graphics->updateTask = SysTask_Start(Task_UpdateMap, graphics, 3);
}

void UnloadSprites(MarkingMapGraphics *graphics);

extern const PoketchTask sMarkingMapTasks[3];

void PoketchMarkingMapGraphics_StartTask(MarkingMapGraphics *graphics, enum MarkingMapGraphicsTask taskID);

BOOL PoketchMarkingMapGraphics_TaskIsNotActive(MarkingMapGraphics *graphics, enum MarkingMapGraphicsTask taskID);

BOOL PoketchMarkingMapGraphics_NoActiveTasks(MarkingMapGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateMap(SysTask *task, void *taskData);
