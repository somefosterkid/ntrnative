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

#define ANIMATION_INDEX_CURSOR          0
#define ANIMATION_INDEX_MARKER          1
#define ANIMATION_INDEX_MARKER_BIG      8
#define ANIMATION_INDEX_HIDDEN_LOCATION 14
#define ANIMATION_INDEX_ROAMER          18

static void SetupSprites(MarkingMapGraphics *graphics, const MarkingMapData *mapData);
void UnloadSprites(MarkingMapGraphics *graphics);

static void EndTask(PoketchTaskManager *taskMan);
static void Task_DrawBackground(SysTask *task, void *taskMan);
static void Task_FreeBackground(SysTask *task, void *taskMan);
static void Task_UpdateMap(SysTask *task, void *taskData);

BOOL PoketchMarkingMapGraphics_New(MarkingMapGraphics **dest, const MarkingMapData *mapData, BgConfig *bgConfig);

void PoketchMarkingMapGraphics_Free(MarkingMapGraphics *graphics);

void SetupSprites(MarkingMapGraphics *graphics, const MarkingMapData *mapData);

void UnloadSprites(MarkingMapGraphics *graphics)
{
    SysTask_Done(graphics->updateTask);

    for (int i = 0; i < NUM_MARKING_MAP_ICONS; i++) {
        if (graphics->markerSprites[i]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->markerSprites[i]);
            graphics->markerSprites[i] = NULL;
        }
    }

    for (int i = 0; i < HIDDEN_LOCATION_MAX; i++) {
        if (graphics->hiddenLocationSprites[i]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->hiddenLocationSprites[i]);
            graphics->hiddenLocationSprites[i] = NULL;
        }
    }

    for (int i = 0; i < 0x3; i++) {
        if (graphics->roamerSprites[i]) {
            PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->roamerSprites[i]);
            graphics->roamerSprites[i] = NULL;
        }
    }

    PoketchAnimation_RemoveAnimatedSprite(graphics->animMan, graphics->playerCursorSprite);
    PoketchAnimation_FreeSpriteData(&graphics->animData);
}

extern const PoketchTask sMarkingMapTasks[3];

void PoketchMarkingMapGraphics_StartTask(MarkingMapGraphics *graphics, enum MarkingMapGraphicsTask taskID);

BOOL PoketchMarkingMapGraphics_TaskIsNotActive(MarkingMapGraphics *graphics, enum MarkingMapGraphicsTask taskID);

BOOL PoketchMarkingMapGraphics_NoActiveTasks(MarkingMapGraphics *graphics);

void EndTask(PoketchTaskManager *taskMan);

void Task_DrawBackground(SysTask *task, void *taskMan);

void Task_FreeBackground(SysTask *task, void *taskMan);

void Task_UpdateMap(SysTask *task, void *taskData);
