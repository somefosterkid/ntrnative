#include "overlay006/great_marsh_tram.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/great_marsh_tram.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"

#include "field_system.h"
#include "field_task.h"
#include "heap.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "savedata_misc.h"
#include "sound_playback.h"
#include "unk_020655F4.h"

#include "res/field/props/models/prop_models.naix"

#define GREAT_MARSH_TRAM_ANIMATION_TAG 16

#define TRAM_POSITION_AREA_1_2 (FX32_CONST(16) * (32 * 1 + 8))
#define TRAM_POSITION_AREA_3_4 (FX32_CONST(16) * (32 * 2 + 18))
#define TRAM_POSITION_AREA_5_6 (FX32_CONST(16) * (32 * 3 + 12))

#define TRAM_AREA_1_2_SLOW_DOWN_POINT       (32 * 1 + 14)
#define TRAM_AREA_3_4_SLOW_DOWN_POINT_NORTH (32 * 2 + 10)
#define TRAM_AREA_3_4_SLOW_DOWN_POINT_SOUTH (32 * 2 + 24)
#define TRAM_AREA_5_6_SLOW_DOWN_POINT       (32 * 3 + 4)

typedef struct GreatMarshTramMovementTask GreatMarshTramMovementTask;

typedef BOOL (*GreatMarshTramMovementFunc)(FieldSystem *, GreatMarshTramMovementTask *, const fx32 *, VecFx32 *);

struct GreatMarshTramMovementTask {
    GreatMarshTramMovementFunc movementFunc;
    u8 isMovingSouth;
    u8 state;
    u8 speedLevel;
    u8 calledTramElapsedFrames;
    int movementType;
    fx32 destPos;
    int slowDownZ;
};

BOOL MoveTram(FieldTask *taskMan);
BOOL CallTramToPlayer(FieldSystem *fieldSystem, GreatMarshTramMovementTask *task, const fx32 *destZ, VecFx32 *tramPosition);
BOOL RideTramToArea(FieldSystem *fieldSystem, GreatMarshTramMovementTask *task, const fx32 *destZ, VecFx32 *tramPosition);

extern const int sRidingTramNorthMovements[7];

extern const int sRidingTramSouthMovements[7];

extern const u8 sCalledTramFramesPerSpeedLevel[7];

extern const fx32 sCalledTramSpeeds[7];

void GreatMarshTram_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void GreatMarshTram_MoveToLocation(FieldSystem *fieldSystem, u16 destination, u16 movementType)
{
    PersistedMapFeatures *persistedMapFeatures = MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData(fieldSystem));
    GreatMarshTramState *tramState = PersistedMapFeatures_GetBuffer(persistedMapFeatures, DYNAMIC_MAP_FEATURES_GREAT_MARSH);
    GreatMarshTramMovementTask *task = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(GreatMarshTramMovementTask));

    memset(task, 0, sizeof(GreatMarshTramMovementTask));

    task->state = 0;

    switch (tramState->location) {
    case GREAT_MARSH_TRAM_LOCATION_AREA_1_2:
        task->isMovingSouth = TRUE;

        if (destination == GREAT_MARSH_TRAM_LOCATION_AREA_3_4) {
            task->destPos = TRAM_POSITION_AREA_3_4;
            tramState->location = GREAT_MARSH_TRAM_LOCATION_AREA_3_4;
            task->slowDownZ = TRAM_AREA_3_4_SLOW_DOWN_POINT_NORTH;
        } else {
            task->destPos = TRAM_POSITION_AREA_5_6;
            tramState->location = GREAT_MARSH_TRAM_LOCATION_AREA_5_6;
            task->slowDownZ = TRAM_AREA_5_6_SLOW_DOWN_POINT;
        }
        break;
    case GREAT_MARSH_TRAM_LOCATION_AREA_3_4:
        if (destination == GREAT_MARSH_TRAM_LOCATION_AREA_1_2) {
            task->isMovingSouth = FALSE;
            task->destPos = TRAM_POSITION_AREA_1_2;
            tramState->location = GREAT_MARSH_TRAM_LOCATION_AREA_1_2;
            task->slowDownZ = TRAM_AREA_1_2_SLOW_DOWN_POINT;
        } else {
            task->isMovingSouth = TRUE;
            task->destPos = TRAM_POSITION_AREA_5_6;
            tramState->location = GREAT_MARSH_TRAM_LOCATION_AREA_5_6;
            task->slowDownZ = TRAM_AREA_5_6_SLOW_DOWN_POINT;
        }
        break;
    case GREAT_MARSH_TRAM_LOCATION_AREA_5_6:
        task->isMovingSouth = FALSE;

        if (destination == GREAT_MARSH_TRAM_LOCATION_AREA_1_2) {
            task->destPos = TRAM_POSITION_AREA_1_2;
            tramState->location = GREAT_MARSH_TRAM_LOCATION_AREA_1_2;
            task->slowDownZ = TRAM_AREA_1_2_SLOW_DOWN_POINT;
        } else {
            task->destPos = TRAM_POSITION_AREA_3_4;
            tramState->location = GREAT_MARSH_TRAM_LOCATION_AREA_3_4;
            task->slowDownZ = TRAM_AREA_3_4_SLOW_DOWN_POINT_SOUTH;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        break;
    }

    task->movementType = movementType;

    if (movementType == GREAT_MARSH_TRAM_MOVEMENT_CALL) {
        task->movementFunc = CallTramToPlayer;
    } else {
        task->movementFunc = RideTramToArea;
    }

    FieldTask_InitCall(fieldSystem->task, MoveTram, task);
}

u32 GreatMarshTram_CheckLocation(FieldSystem *fieldSystem, u16 location)
{
    PersistedMapFeatures *persistedMapFeatures = MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData(fieldSystem));
    GreatMarshTramState *tramState = PersistedMapFeatures_GetBuffer(persistedMapFeatures, DYNAMIC_MAP_FEATURES_GREAT_MARSH);

    if (tramState->location == location) {
        return GREAT_MARSH_TRAM_AT_LOCATION;
    } else {
        return GREAT_MARSH_TRAM_NOT_AT_LOCATION;
    }
}

BOOL MoveTram(FieldTask *taskMan);

BOOL CallTramToPlayer(FieldSystem *fieldSystem, GreatMarshTramMovementTask *task, const fx32 *destZ, VecFx32 *tramPosition);

BOOL RideTramToArea(FieldSystem *fieldSystem, GreatMarshTramMovementTask *task, const fx32 *destZ, VecFx32 *tramPosition);
