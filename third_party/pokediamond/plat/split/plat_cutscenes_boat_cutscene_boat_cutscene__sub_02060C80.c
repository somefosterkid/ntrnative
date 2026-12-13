#include "cutscenes/boat_cutscene.h"

#include <nitro.h>
#include <string.h>

#include "constants/map_object.h"

#include "field/field_system.h"
#include "field/field_system_sub2_t.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"

#include "camera.h"
#include "field_bgm.h"
#include "field_map_change.h"
#include "field_task.h"
#include "field_transition.h"
#include "heap.h"
#include "player_avatar.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"
#include "unk_0203D1B8.h"

#include "res/field/props/models/prop_models.naix"

#define BOAT_CUTSCENE_STATE_START_WITHOUT_BRIDGE 0
#define BOAT_CUTSCENE_STATE_START_WITH_BRIDGE    1
#define BOAT_CUTSCENE_STATE_FADE_OUT_START       2
#define BOAT_CUTSCENE_STATE_FADE_OUT_END         3
#define BOAT_CUTSCENE_STATE_PLAY_TRAVEL_CUTSCENE 4
#define BOAT_CUTSCENE_STATE_MAP_TRANSITION       5
#define BOAT_CUTSCENE_STATE_FADE_IN              6
#define BOAT_CUTSCENE_STATE_CLEAN_UP             7

#define BOAT_TRAVEL_CUTSCENE_TASK_STATE_START    0
#define BOAT_TRAVEL_CUTSCENE_TASK_STATE_WAIT     1
#define BOAT_TRAVEL_CUTSCENE_TASK_STATE_CLEAN_UP 2

#define BOAT_CUTSCENE_BRIDGE_ANIMATION_TAG_LEFT  1
#define BOAT_CUTSCENE_BRIDGE_ANIMATION_TAG_RIGHT 2

typedef struct BoatCutscene {
    u8 state;
    u8 travelDir;
    u8 bridgeReached;
    u8 speedTick;
    u8 exitDir;
    u8 dummy;
    u8 unused[2];
    fx32 cameraAdjustment;
    int goalDistance;
    fx32 bridgeDistance;
    fx32 distanceTraveled;
    enum MapHeaderID mapHeaderID;
    int x;
    int z;
    VecFx32 cameraPos;
    MapProp *boat;
    ModelAttributes areaModelAttrs;
    fx32 speed;
} BoatCutscene;

void FieldSystem_PlayBoatTravelCutscene(FieldSystem *fieldSystem, const u8 travelDir, ModelAttributes *areaModelAttrs);
BOOL FieldTask_PlayBoatTravelCutscene(FieldTask *taskMan);
BOOL FieldSystem_PlayBoatCutsceneStep(FieldTask *taskMan);
BOOL BoatCutscene_MoveBoatToGoal(BoatCutscene *boatCutscene);
BOOL BoatCutscene_CheckBridgeReached(const fx32 *distanceTraveled, const fx32 *bridgeDistance, u8 *bridgeReached);
void FieldSystem_LoadCanalaveBridgeAnimation(FieldSystem *fieldSystem);
void BoatCutscene_PanStartingCamera(BoatCutscene *boatCutscene);

void FieldSystem_PlayBoatCutscene(FieldSystem *fieldSystem, const u8 travelDir, const u8 exitDir, const enum MapHeaderID mapHeaderID, const int x, const int z);

void FieldSystem_PlayBoatTravelCutscene(FieldSystem *fieldSystem, const u8 travelDir, ModelAttributes *areaModelAttrs);

BOOL FieldTask_PlayBoatTravelCutscene(FieldTask *taskMan);

BOOL FieldSystem_PlayBoatCutsceneStep(FieldTask *taskMan);

BOOL BoatCutscene_MoveBoatToGoal(BoatCutscene *boatCutscene);

BOOL BoatCutscene_CheckBridgeReached(const fx32 *distanceTraveled, const fx32 *bridgeDistance, u8 *bridgeReached);

void FieldSystem_LoadCanalaveBridgeAnimation(FieldSystem *fieldSystem);

void BoatCutscene_PanStartingCamera(BoatCutscene *boatCutscene)
{
    switch (boatCutscene->travelDir) {
    case BOAT_TRAVEL_DIR_NORTH_TO_SOUTH:
        if (boatCutscene->cameraAdjustment < MAP_OBJECT_TILE_SIZE * 2) {
            boatCutscene->cameraPos.x += FX32_ONE;
            boatCutscene->cameraAdjustment += FX32_ONE;
        }
        break;
    case BOAT_TRAVEL_DIR_WEST_TO_EAST:
        if (boatCutscene->cameraAdjustment < MAP_OBJECT_TILE_SIZE * 3) {
            boatCutscene->cameraPos.z += FX32_ONE / 2;
            boatCutscene->cameraAdjustment += FX32_ONE / 2;
        }
        break;
    default:
        GF_ASSERT(FALSE);
        return;
    }
}
