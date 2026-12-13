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

void PoketchMarkingMapGraphics_Free(MarkingMapGraphics *graphics);

void SetupSprites(MarkingMapGraphics *graphics, const MarkingMapData *mapData);

void UnloadSprites(MarkingMapGraphics *graphics);

extern const PoketchTask sMarkingMapTasks[3];

void PoketchMarkingMapGraphics_StartTask(MarkingMapGraphics *graphics, enum MarkingMapGraphicsTask taskID);

BOOL PoketchMarkingMapGraphics_TaskIsNotActive(MarkingMapGraphics *graphics, enum MarkingMapGraphicsTask taskID);

BOOL PoketchMarkingMapGraphics_NoActiveTasks(MarkingMapGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan)
{
    MarkingMapGraphics *graphics = PoketchTask_GetTaskData(taskMan);

    Bg_FreeTilemapBuffer(graphics->bgConfig, BG_LAYER_SUB_2);
    EndTask(taskMan);
}

void Task_UpdateMap(SysTask *task, void *taskData)
{
    MarkingMapGraphics *graphics = taskData;
    const MarkingMapData *mapData = graphics->mapData;

    if (mapData->markerMoving) {
        int activeMarker = mapData->activeMarker;

        if (mapData->markers[activeMarker].isMoving) {
            PoketchAnimation_SetSpritePrority(graphics->animMan, graphics->markerSprites[activeMarker], 0);
            PoketchAnimation_UpdateAnimationIdx(graphics->markerSprites[activeMarker], ANIMATION_INDEX_MARKER_BIG + activeMarker);
        } else {
            PoketchAnimation_SetSpritePrority(graphics->animMan, graphics->markerSprites[activeMarker], 2 + mapData->markers[activeMarker].priority);
            PoketchAnimation_UpdateAnimationIdx(graphics->markerSprites[activeMarker], ANIMATION_INDEX_MARKER + activeMarker);
        }

        PoketchAnimation_SetSpritePosition(graphics->markerSprites[activeMarker], mapData->markers[activeMarker].x << FX32_SHIFT, mapData->markers[activeMarker].y << FX32_SHIFT);
    }

    if (mapData->positionsUpdated) {
        u32 x, y;

        PoketchMap_GetPositionOnMap(mapData->playerX, mapData->playerY, &x, &y);
        PoketchAnimation_SetSpritePosition(graphics->playerCursorSprite, x << FX32_SHIFT, y << FX32_SHIFT);

        for (u32 i = 0; i < 0x3; i++) {
            if (mapData->roamerData[i].isActive) {
                if (PoketchMap_GetPositionFromMapID(mapData->roamerData[i].mapID, &x, &y)) {
                    PoketchAnimation_SetSpritePosition(graphics->roamerSprites[i], x << FX32_SHIFT, y << FX32_SHIFT);
                    PoketchAnimation_HideSprite(graphics->roamerSprites[i], FALSE);
                } else {
                    PoketchAnimation_HideSprite(graphics->roamerSprites[i], TRUE);
                }
            } else {
                PoketchAnimation_HideSprite(graphics->roamerSprites[i], TRUE);
            }
        }
    }
}
