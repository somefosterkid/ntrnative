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
void PlatformLift_PlaySoundEffect(const int platformLiftKind);
void PlatformLift_StopSoundEffect(const int platformLiftKind);

extern const PlatformLiftConfiguration sPerMapPlatformLiftConfiguration[PLATFORM_LIFT_COUNT];

void PlatformLift_DynamicMapFeaturesInit(FieldSystem *fieldSystem);

void PersistedMapFeatures_InitForPlatformLift(FieldSystem *fieldSystem);

u8 PlatformLift_WasNotUsedWhenEnteredMap(FieldSystem *fieldSystem);

void PlatformLift_Trigger(FieldSystem *fieldSystem);

BOOL FieldTask_PlatformLiftGoUp(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    PlatformLiftFieldTaskEnv *taskEnv = FieldTask_GetEnv(taskMan);

    switch (taskEnv->state) {
    case PLATFORM_LIFT_STATE_START_MOVING:
        PlayerAvatar_SetHeightCalculationEnabled(fieldSystem->playerAvatar, FALSE);
        PlatformLift_PlaySoundEffect(taskEnv->kind);

        taskEnv->state++;
        break;

    case PLATFORM_LIFT_STATE_MOVE: {
        MapProp *platformLiftMapProp;

        if (taskEnv->isIronIslandB2FLeftRoom) {
            platformLiftMapProp = MapPropManager_FindLoadedPropByModelID(fieldSystem->mapPropManager, iron_island_platform_lift_nsbmd);
        } else {
            const int platformLiftModels[2] = {
                iron_island_platform_lift_nsbmd,
                pokemon_league_platform_lift_nsbmd
            };

            BOOL platformLiftFound = sub_0204AA5C(fieldSystem, platformLiftModels, NELEMS(platformLiftModels), &platformLiftMapProp, NULL);
            GF_ASSERT(platformLiftFound);
        }

        fx32 heightIncrement;
        VecFx32 platformLiftPosition;
        platformLiftPosition = MapProp_GetPosition(platformLiftMapProp);

        if (taskEnv->kind == PLATFORM_LIFT_KIND_IRON_ISLAND) {
            heightIncrement = FX32_ONE;
        } else {
            heightIncrement = FX32_ONE * 2;
        }

        platformLiftPosition.y += heightIncrement;

        if (platformLiftPosition.y >= taskEnv->targetHeight) {
            platformLiftPosition.y = taskEnv->targetHeight;
            PlatformLift_StopSoundEffect(taskEnv->kind);

            taskEnv->state++;
        }

        Player_SetYPos(fieldSystem->playerAvatar, platformLiftPosition.y);
        MapProp_SetPosition(platformLiftMapProp, &platformLiftPosition);

        break;
    }

    case PLATFORM_LIFT_STATE_FINISH_MOVING:
        DynamicTerrainHeightManager_SetHeight(PLATFORM_LIFT_DYNAMIC_HEIGHT_PLATE_ID, taskEnv->targetHeight, fieldSystem->dynamicTerrainHeightMan);
        PlayerAvatar_SetHeightCalculationEnabledAndUpdate(fieldSystem->playerAvatar, TRUE);
        Sound_PlayEffect(SEQ_SE_DP_KI_GASYAN_sseq);

        taskEnv->state++;
        break;

    case PLATFORM_LIFT_STATE_END:
        Heap_Free(taskEnv);
        return TRUE;
    }

    return FALSE;
}

BOOL FieldTask_PlatformLiftGoDown(FieldTask *taskMan);

void PlatformLift_PlaySoundEffect(const int platformLiftKind);

void PlatformLift_StopSoundEffect(const int platformLiftKind);
