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

BOOL FieldSystem_PlayBoatCutsceneStep(FieldTask *taskMan)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(taskMan);
    BoatCutscene *boatCutscene = FieldTask_GetEnv(taskMan);

    switch (boatCutscene->state) {
    case BOAT_CUTSCENE_STATE_START_WITHOUT_BRIDGE:
        BoatCutscene_PanStartingCamera(boatCutscene);

        if (BoatCutscene_MoveBoatToGoal(boatCutscene)) {
            boatCutscene->state = BOAT_CUTSCENE_STATE_FADE_OUT_START;
        }
        break;
    case BOAT_CUTSCENE_STATE_START_WITH_BRIDGE: {
        BOOL goalReached;

        BoatCutscene_PanStartingCamera(boatCutscene);
        goalReached = BoatCutscene_MoveBoatToGoal(boatCutscene);

        if (!boatCutscene->bridgeReached) {
            if (BoatCutscene_CheckBridgeReached(&boatCutscene->bridgeDistance, &boatCutscene->distanceTraveled, &boatCutscene->bridgeReached)) {
                MapPropOneShotAnimationManager_PlayAnimation(fieldSystem->mapPropOneShotAnimMan, BOAT_CUTSCENE_BRIDGE_ANIMATION_TAG_LEFT, 0);
                MapPropOneShotAnimationManager_PlayAnimation(fieldSystem->mapPropOneShotAnimMan, BOAT_CUTSCENE_BRIDGE_ANIMATION_TAG_RIGHT, 0);
                Sound_PlayEffect(SEQ_SE_DP_SHIP03_sseq);
            }
        } else {
            if ((MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, BOAT_CUTSCENE_BRIDGE_ANIMATION_TAG_LEFT)) && (MapPropOneShotAnimationManager_IsAnimationLoopFinished(fieldSystem->mapPropOneShotAnimMan, BOAT_CUTSCENE_BRIDGE_ANIMATION_TAG_RIGHT)) && goalReached) {
                boatCutscene->state = BOAT_CUTSCENE_STATE_FADE_OUT_START;
            }
        }
    } break;
    case BOAT_CUTSCENE_STATE_FADE_OUT_START:
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_FIELD2);
        Sound_FadeOutBGM(0, 6);
        boatCutscene->state = BOAT_CUTSCENE_STATE_FADE_OUT_END;
        break;
    case BOAT_CUTSCENE_STATE_FADE_OUT_END:
        if (!IsScreenFadeDone() || (Sound_IsFadeActive())) {
            return FALSE;
        }

        if (boatCutscene->bridgeDistance != 0xffffffff) {
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, BOAT_CUTSCENE_BRIDGE_ANIMATION_TAG_LEFT);
            MapPropOneShotAnimationManager_UnloadAnimation(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, BOAT_CUTSCENE_BRIDGE_ANIMATION_TAG_RIGHT);
        }

        FieldTransition_FinishMap(taskMan);
        boatCutscene->state = BOAT_CUTSCENE_STATE_PLAY_TRAVEL_CUTSCENE;
        break;
    case BOAT_CUTSCENE_STATE_PLAY_TRAVEL_CUTSCENE:
        FieldSystem_PlayBoatTravelCutscene(fieldSystem, boatCutscene->travelDir, &boatCutscene->areaModelAttrs);
        boatCutscene->state = BOAT_CUTSCENE_STATE_MAP_TRANSITION;
        break;
    case BOAT_CUTSCENE_STATE_MAP_TRANSITION:
        FieldTask_ChangeMapToLocation(taskMan, boatCutscene->mapHeaderID, -1, boatCutscene->x, boatCutscene->z, boatCutscene->exitDir);
        boatCutscene->state = BOAT_CUTSCENE_STATE_FADE_IN;
        break;
    case BOAT_CUTSCENE_STATE_FADE_IN:
        FieldBGM_PlayForMapHeader(fieldSystem, boatCutscene->mapHeaderID);
        FieldTransition_StartMapAndFadeIn(taskMan);
        boatCutscene->state = BOAT_CUTSCENE_STATE_CLEAN_UP;
        break;
    case BOAT_CUTSCENE_STATE_CLEAN_UP:
        Heap_Free(boatCutscene);
        return TRUE;
    }

    return FALSE;
}

BOOL BoatCutscene_MoveBoatToGoal(BoatCutscene *boatCutscene)
{
    VecFx32 position;

    position = MapProp_GetPosition(boatCutscene->boat);

    switch (boatCutscene->travelDir) {
    case BOAT_TRAVEL_DIR_SOUTH_TO_NORTH:
        position.z += boatCutscene->speed;
        boatCutscene->cameraPos.z += boatCutscene->speed;
        break;
    case BOAT_TRAVEL_DIR_NORTH_TO_SOUTH:
        position.z -= boatCutscene->speed;
        boatCutscene->cameraPos.z -= boatCutscene->speed;
        break;
    case BOAT_TRAVEL_DIR_WEST_TO_EAST:
        position.x += boatCutscene->speed;
        boatCutscene->cameraPos.x += boatCutscene->speed;
        break;
    case BOAT_TRAVEL_DIR_EAST_TO_WEST:
        position.x -= boatCutscene->speed;
        boatCutscene->cameraPos.x -= boatCutscene->speed;
        break;
    default:
        GF_ASSERT(FALSE);
        return TRUE;
    }

    if (boatCutscene->speed < (FX32_ONE)) {
        boatCutscene->speedTick++;

        if (boatCutscene->speedTick >= 24) {
            boatCutscene->speed += FX32_ONE;
            boatCutscene->speedTick = 0;
        }
    }

    MapProp_SetPosition(boatCutscene->boat, &position);
    boatCutscene->distanceTraveled += boatCutscene->speed;

    if (boatCutscene->goalDistance <= boatCutscene->distanceTraveled) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL BoatCutscene_CheckBridgeReached(const fx32 *distanceTraveled, const fx32 *bridgeDistance, u8 *bridgeReached)
{
    if ((*distanceTraveled) <= (*bridgeDistance)) {
        (*bridgeReached) = TRUE;
        return TRUE;
    } else {
        return FALSE;
    }
}

void FieldSystem_LoadCanalaveBridgeAnimation(FieldSystem *fieldSystem);

void BoatCutscene_PanStartingCamera(BoatCutscene *boatCutscene);
