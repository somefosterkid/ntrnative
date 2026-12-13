#include "platform_lift.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/field/map.h"
#include "constants/fieldmap.h"
#include "constants/heap.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/dynamic_terrain_height.h"
#include "overlay005/map_prop.h"

#include "field_system.h"
#include "field_task.h"
#include "heap.h"
#include "persisted_map_features.h"
#include "player_avatar.h"
#include "savedata_misc.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"

#include "res/field/props/models/prop_models.naix"

#define PLATFORM_LIFT_SIZE_X 3
#define PLATFORM_LIFT_SIZE_Y 2

#define PLATFORM_LIFT_DYNAMIC_HEIGHT_PLATE_ID 0

#define PLATFORM_LIFT_IRON_ISLAND_B2F_LEFT_ROOM_POS_X (FX32_ONE * (16 * 19 + 8))
#define PLATFORM_LIFT_IRON_ISLAND_B2F_LEFT_ROOM_POS_Z (FX32_ONE * (16 * (MAP_TILES_COUNT_Z + 12) + 8))

#define IRON_ISLAND_B1F_RIGHT_ROOM_BOTTOM_FLOOR_WARP_Z                 26
#define IRON_ISLAND_B2F_LEFT_ROOM_BOTTOM_FLOOR_WARP_Z                  (MAP_TILES_COUNT_Z * 1 + 16)
#define IRON_ISLAND_B3F_BOTTOM_FLOOR_WARP_Z                            15
#define POKEMON_LEAGUE_ELEVATOR_TO_ELITE_FOUR_ROOM_BOTTOM_FLOOR_WARP_Z 15
#define POKEMON_LEAGUE_ELEVATOR_TO_CHAMPION_ROOM_BOTTOM_FLOOR_WARP_Z   23
#define POKEMON_LEAGUE_CHAMPION_ROOM_BOTTOM_FLOOR_WARP_Z               18

enum PlatformLiftFloorID {
    PLATFORM_LIFT_BOTTOM_FLOOR = 0,
    PLATFORM_LIFT_TOP_FLOOR,
    PLATFORM_LIFT_FLOOR_COUNT,
};

enum PlatformLiftID {
    PLATFORM_LIFT_IRON_ISLAND_B1F_RIGHT_ROOM = 0,
    PLATFORM_LIFT_IRON_ISLAND_B2F_LEFT_ROOM,
    PLATFORM_LIFT_IRON_ISLAND_B3F,
    PLATFORM_LIFT_POKEMON_LEAGUE_ELEVATOR_TO_AARON_ROOM,
    PLATFORM_LIFT_POKEMON_LEAGUE_ELEVATOR_TO_BERTHA_ROOM,
    PLATFORM_LIFT_POKEMON_LEAGUE_ELEVATOR_TO_FLINT_ROOM,
    PLATFORM_LIFT_POKEMON_LEAGUE_ELEVATOR_TO_LUCIAN_ROOM,
    PLATFORM_LIFT_POKEMON_LEAGUE_ELEVATOR_TO_CHAMPION_ROOM,
    PLATFORM_LIFT_POKEMON_LEAGUE_CHAMPION_ROOM,
    PLATFORM_LIFT_COUNT,
};

enum PlatformLiftKind {
    PLATFORM_LIFT_KIND_IRON_ISLAND = 0,
    PLATFORM_LIFT_KIND_POKEMON_LEAGUE,
};

enum PlatformLiftFieldTaskState {
    PLATFORM_LIFT_STATE_START_MOVING = 0,
    PLATFORM_LIFT_STATE_MOVE,
    PLATFORM_LIFT_STATE_FINISH_MOVING,
    PLATFORM_LIFT_STATE_END,
};

typedef struct PlatformLiftConfiguration {
    fx32 floorHeights[PLATFORM_LIFT_FLOOR_COUNT];
    int startTileX;
    int startTileZ;
    BOOL preventGoingDown;
    BOOL isIronIslandB2FLeftRoom;
} PlatformLiftConfiguration;

typedef struct PlatformLiftPersistedData {
    u16 floorID;
    u16 id;
    BOOL notUsedWhenEnteredMap;
    int kind;
} PlatformLiftPersistedData;

typedef struct PlatformLiftFieldTaskEnv {
    int state;
    fx32 targetHeight;
    BOOL isIronIslandB2FLeftRoom;
    int kind;
} PlatformLiftFieldTaskEnv;

BOOL FieldTask_PlatformLiftGoUp(FieldTask *taskMan);
BOOL FieldTask_PlatformLiftGoDown(FieldTask *taskMan);
static void PlatformLift_PlaySoundEffect(const int platformLiftKind);
static void PlatformLift_StopSoundEffect(const int platformLiftKind);

extern const PlatformLiftConfiguration sPerMapPlatformLiftConfiguration[PLATFORM_LIFT_COUNT];

void PlatformLift_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForPlatformLift(FieldSystem *fieldSystem);

u8 PlatformLift_WasNotUsedWhenEnteredMap(FieldSystem *fieldSystem);

void PlatformLift_Trigger(FieldSystem *fieldSystem)
{
    PersistedMapFeatures *persistedMapFeatures = MiscSaveBlock_GetPersistedMapFeatures(FieldSystem_GetSaveData(fieldSystem));
    PlatformLiftPersistedData *data = PersistedMapFeatures_GetBuffer(persistedMapFeatures, DYNAMIC_MAP_FEATURES_PLATFORM_LIFT_ROOM);

    if (sPerMapPlatformLiftConfiguration[data->id].preventGoingDown && data->floorID == PLATFORM_LIFT_TOP_FLOOR) {
        return;
    }

    PlatformLiftFieldTaskEnv *taskEnv = Heap_AllocAtEnd(HEAP_ID_FIELD2, sizeof(PlatformLiftFieldTaskEnv));
    taskEnv->state = PLATFORM_LIFT_STATE_START_MOVING;
    taskEnv->isIronIslandB2FLeftRoom = sPerMapPlatformLiftConfiguration[data->id].isIronIslandB2FLeftRoom;
    taskEnv->kind = data->kind;

    if (data->floorID == PLATFORM_LIFT_BOTTOM_FLOOR) {
        taskEnv->targetHeight = sPerMapPlatformLiftConfiguration[data->id].floorHeights[PLATFORM_LIFT_TOP_FLOOR];
        FieldTask_InitCall(fieldSystem->task, FieldTask_PlatformLiftGoUp, taskEnv);
        data->floorID = PLATFORM_LIFT_TOP_FLOOR;
    } else {
        taskEnv->targetHeight = sPerMapPlatformLiftConfiguration[data->id].floorHeights[PLATFORM_LIFT_BOTTOM_FLOOR];
        FieldTask_InitCall(fieldSystem->task, FieldTask_PlatformLiftGoDown, taskEnv);
        data->floorID = PLATFORM_LIFT_BOTTOM_FLOOR;
    }
}

BOOL FieldTask_PlatformLiftGoUp(FieldTask *taskMan);

BOOL FieldTask_PlatformLiftGoDown(FieldTask *taskMan);

void PlatformLift_PlaySoundEffect(const int platformLiftKind);

void PlatformLift_StopSoundEffect(const int platformLiftKind);
