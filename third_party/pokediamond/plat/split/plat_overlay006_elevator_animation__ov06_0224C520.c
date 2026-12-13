#include "overlay006/elevator_animation.h"

#include <nitro.h>
#include <string.h>

#include "constants/elevator_dirs.h"

#include "field/field_system.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"

#include "field_task.h"
#include "heap.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"

#include "res/field/props/models/prop_models.naix"

#define ELEVATOR_ANIMATION_TAG 0x1

#define ELEVATOR_ANIMATION_STATE_LOAD               0
#define ELEVATOR_ANIMATION_STATE_PLAY_WITH_SOUND    1
#define ELEVATOR_ANIMATION_STATE_WAIT_FOR_ANIMATION 2
#define ELEVATOR_ANIMATION_STATE_WAIT_FOR_END_SOUND 3
#define ELEVATOR_ANIMATION_STATE_CLEAN_UP           4

typedef struct ElevatorAnimation {
    u8 loopCount;
    u8 direction;
    u8 state;
    u8 unused;
} ElevatorAnimation;

BOOL FieldTask_PlayElevatorAnimation(FieldTask *fieldSystem);

void FieldSystem_PlayElevatorAnimation(FieldSystem *fieldSystem, const u8 elevatorDir, const u8 animationLoopCount)
{
    BOOL mapPropLoaded = FieldSystem_FindLoadedMapPropByModelID(fieldSystem, elevator_lights_nsbmd, NULL, NULL);

    if (mapPropLoaded) {
        ElevatorAnimation *animation = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(ElevatorAnimation));

        animation->loopCount = animationLoopCount;
        animation->direction = elevatorDir;
        animation->state = 0;

        FieldTask_InitCall(fieldSystem->task, FieldTask_PlayElevatorAnimation, animation);
    } else {
        GF_ASSERT(FALSE);
    }
}

BOOL FieldTask_PlayElevatorAnimation(FieldTask *fieldTask);
