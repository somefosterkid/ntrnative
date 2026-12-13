#include "trainer_encounter.h"

#include <nitro.h>
#include <string.h>

#include "constants/approach_type.h"
#include "constants/field/dynamic_map_features.h"
#include "constants/map_object.h"
#include "generated/movement_actions.h"
#include "generated/movement_types.h"
#include "generated/trainers.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "field/field_system.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021F5A10.h"
#include "overlay008/gym_features.h"

#include "heap.h"
#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"
#include "persisted_map_features_init.h"
#include "player_avatar.h"
#include "script_manager.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "trainer_types.h"
#include "unk_020655F4.h"

typedef struct ApproachingTrainerTemplate {
    int distance;
    int direction;
    int script;
    int trainerID;
    BOOL isDoubleBattle;
    MapObject *trainerMapObj;
} ApproachingTrainerTemplate;

typedef struct ApproachingTrainerData {
    int state;
    BOOL done;
    int direction;
    int sightRange;
    int unused;
    int approachType;
    int approachNum;
    int delay;
    OverworldAnimManager *animMan;
    MapObject *mapObj;
    PlayerAvatar *playerAvatar;
    FieldSystem *fieldSystem;
} ApproachingTrainerData;

BOOL FindUndefeatedTrainerInSight(FieldSystem *fieldSystem, MapObjectManager *mapObjMan, PlayerAvatar *playerAvatar, const MapObject *knownTrainer, ApproachingTrainerTemplate *apprTrTemplate);
void ApproachingTrainer_Init(ApproachingTrainerTemplate *apprTrTemplate, MapObject *trainerMapObj, int distance, int direction);
int GetTrainerType(const MapObject *trainerMapObj);
int GetTrainerDistToPlayer(const MapObject *trainerMapObj, PlayerAvatar *playerAvatar, int *direction);
int GetDistanceToPlayerFromDir(const MapObject *mapObj, int direction, int range, int playerX, int playerZ, int unused);
BOOL IsPathInterrupted(const MapObject *mapObj, int direction, int distance);
int GetTrainerIDFromMapObj(MapObject *mapObj);
MapObject *FindTrainerPartner(FieldSystem *fieldSystem, MapObjectManager *mapObjMan, MapObject *trainerMapObj, int trainerID);
SysTask *StartApproachingTrainerTask(FieldSystem *fieldSystem, MapObject *mapObj, PlayerAvatar *playerAvatar, int direction, int sightRange, int unused, int approachType, int approachNum);
BOOL IsApproachingTrainerTaskDone(SysTask *task);
void FreeApproachingTrainerTask(SysTask *task);
void SysTask_ApproachingTrainer(SysTask *task, void *inData);
int GetDistanceNorth(const MapObject *mapObj, int range, int playerX, int playerZ, int unused);
int GetDistanceSouth(const MapObject *mapObj, int range, int playerX, int playerZ, int unused);
int GetDistanceWest(const MapObject *mapObj, int range, int playerX, int playerZ, int unused);
int GetDistanceEast(const MapObject *mapObj, int range, int playerX, int playerZ, int unused);

typedef int (*DistanceFunc)(const MapObject *, int, int, int, int);
extern const DistanceFunc sGetMapObjDistToPlayerFuncs[];

extern int (*const sApproachingTrainerTask[])(ApproachingTrainerData *);

BOOL FieldSystem_CheckForTrainersWantingBattle(FieldSystem *fieldSystem, BOOL hasTwoAliveMons);

BOOL FindUndefeatedTrainerInSight(FieldSystem *fieldSystem, MapObjectManager *mapObjMan, PlayerAvatar *playerAvatar, const MapObject *knownTrainer, ApproachingTrainerTemplate *apprTrTemplate);

void ApproachingTrainer_Init(ApproachingTrainerTemplate *apprTrTemplate, MapObject *trainerMapObj, int distance, int direction);

int GetTrainerType(const MapObject *trainerMapObj);

int GetTrainerDistToPlayer(const MapObject *trainerMapObj, PlayerAvatar *playerAvatar, int *direction);

int MapObject_GetDistanceToPlayer(const MapObject *mapObj, PlayerAvatar *playerAvatar, int direction, int range);

int GetDistanceToPlayerFromDir(const MapObject *mapObj, int direction, int range, int playerX, int playerZ, int unused);

int GetDistanceNorth(const MapObject *mapObj, int range, int playerX, int playerZ, int unused);

int GetDistanceSouth(const MapObject *mapObj, int range, int playerX, int playerZ, int unused);

int GetDistanceWest(const MapObject *mapObj, int range, int playerX, int playerZ, int unused);

int GetDistanceEast(const MapObject *mapObj, int range, int playerX, int playerZ, int unused);

BOOL IsPathInterrupted(const MapObject *mapObj, int direction, int distance);

int GetTrainerIDFromMapObj(MapObject *mapObj);

int MapObject_GetTrainerID(MapObject *mapObj);

MapObject *FindTrainerPartner(FieldSystem *fieldSystem, MapObjectManager *mapObjMan, MapObject *trainerMapObj, int trainerID);

BOOL FieldSystem_IsTrainerDefeated(FieldSystem *fieldSystem, MapObject *mapObj);

SysTask *TrainerEncounter_StartApproachingTrainerTask(FieldSystem *fieldSystem, MapObject *mapObj, PlayerAvatar *playerAvatar, int direction, int sightRange, int unused, int approachType, int approachNum);

BOOL TrainerEncounter_IsApproachingTrainerTaskDone(SysTask *task);

void TrainerEncounter_FreeApproachingTrainerTask(SysTask *task);

SysTask *StartApproachingTrainerTask(FieldSystem *fieldSystem, MapObject *mapObj, PlayerAvatar *playerAvatar, int direction, int sightRange, int unused, int approachType, int approachNum);

BOOL IsApproachingTrainerTaskDone(SysTask *task);

void FreeApproachingTrainerTask(SysTask *task);

void SysTask_ApproachingTrainer(SysTask *task, void *inData);

enum ApproachingTrainerTaskState {
    STATE_UNPAUSE_MOVEMENT = 0,
    STATE_TRY_FACE_DIRECTION,
    STATE_CHECK_REVEAL_OR_FACE_DIRECTION,
    STATE_FACE_DIRECTION,
    STATE_WAIT_FACE_DIRECTION,
    STATE_UNK_05,
    STATE_UNK_06,
    STATE_REVEAL_TRAINER,
    STATE_WAIT_REVEAL_TRAINER,
    STATE_DELAY_CHECK_NEXT_TO_PLAYER,
    STATE_CHECK_NEXT_TO_PLAYER,
    STATE_STEP_TOWARDS_PLAYER,
    STATE_WAIT_STEP_TOWARDS_PLAYER,
    STATE_DELAY_NEXT_TO_PLAYER,
    STATE_TRY_PLAYER_FACE_TRAINER,
    STATE_WAIT_PLAYER_FACE_TRAINER,
    STATE_SWITCH_MOVEMENT_TYPE_NONE,
    STATE_DONE,
};

int ApproachingTrainerTask_UnpauseMovement(ApproachingTrainerData *data);

int ApproachingTrainerTask_TryFaceDirection(ApproachingTrainerData *data);

int ApproachingTrainerTask_CheckRevealOrFaceDirection(ApproachingTrainerData *data);

int ApproachingTrainerTask_FaceDirection(ApproachingTrainerData *data);

int ApproachingTrainerTask_WaitFaceDirection(ApproachingTrainerData *data);

int ApproachingTrainerTask_Unk_05(ApproachingTrainerData *data);

int ApproachingTrainerTask_Unk_06(ApproachingTrainerData *data)
{
    if (ov5_021F5C4C(data->animMan) == 1) {
        OverworldAnimManager_Finish(data->animMan);
        data->state = STATE_DELAY_CHECK_NEXT_TO_PLAYER;
    }

    return 0;
}

int ApproachingTrainerTask_RevealTrainer(ApproachingTrainerData *data)
{
    LocalMapObj_SetAnimationCode(data->mapObj, MOVEMENT_ACTION_REVEAL_TRAINER);
    data->state = STATE_WAIT_REVEAL_TRAINER;

    return 0;
}

int ApproachingTrainerTask_WaitRevealTrainer(ApproachingTrainerData *data)
{
    if (LocalMapObj_CheckAnimationFinished(data->mapObj) == TRUE) {
        data->state = STATE_DELAY_CHECK_NEXT_TO_PLAYER;
    }

    return 0;
}

int ApproachingTrainerTask_DelayCheckNextToPlayer(ApproachingTrainerData *data)
{
    data->delay++;

    if (data->delay >= 30) {
        data->delay = 0;
        data->state = STATE_CHECK_NEXT_TO_PLAYER;
    }

    return 0;
}

int ApproachingTrainerTask_CheckNextToPlayer(ApproachingTrainerData *data)
{
    if (data->sightRange <= 1) {
        data->state = STATE_DELAY_NEXT_TO_PLAYER;
        return 1;
    }

    data->state = STATE_STEP_TOWARDS_PLAYER;
    return 1;
}

int ApproachingTrainerTask_StepTowardsPlayer(ApproachingTrainerData *data)
{
    int movementAction;

    if (LocalMapObj_IsAnimationSet(data->mapObj) == TRUE) {
        movementAction = MovementAction_TurnActionTowardsDir(data->direction, MOVEMENT_ACTION_WALK_NORMAL_NORTH);
        LocalMapObj_SetAnimationCode(data->mapObj, movementAction);
        data->state = STATE_WAIT_STEP_TOWARDS_PLAYER;
    }

    return 0;
}

int ApproachingTrainerTask_WaitStepTowardsPlayer(ApproachingTrainerData *data)
{
    if (LocalMapObj_CheckAnimationFinished(data->mapObj) == FALSE) {
        return 0;
    }

    data->sightRange--;
    data->state = STATE_CHECK_NEXT_TO_PLAYER;

    return 1;
}

int ApproachingTrainerTask_DelayNextToPlayer(ApproachingTrainerData *data)
{
    data->delay++;

    if (data->delay < 8) {
        return 0;
    }

    data->delay = 0;
    data->state = STATE_TRY_PLAYER_FACE_TRAINER;

    return 1;
}

int ApproachingTrainerTask_TryPlayerFaceTrainer(ApproachingTrainerData *data)
{
    MapObject *mapObj = PlayerAvatar_GetMapObject(data->playerAvatar);
    int movementAction, dir = GetDirectionBetweenPoints(MapObject_GetX(mapObj), MapObject_GetZ(mapObj), MapObject_GetX(data->mapObj), MapObject_GetZ(data->mapObj));

    if (PlayerAvatar_GetFacingDir(data->playerAvatar) != dir && (data->approachNum == 0 || data->approachType == APPROACH_TYPE_VS2)) {
        if (LocalMapObj_IsAnimationSet(mapObj) == TRUE) {
            MapObject_SetStatusFlagOff(mapObj, MAP_OBJ_STATUS_LOCK_DIR);
            movementAction = MovementAction_TurnActionTowardsDir(dir, MOVEMENT_ACTION_FACE_NORTH);
            LocalMapObj_SetAnimationCode(mapObj, movementAction);
            data->state = STATE_WAIT_PLAYER_FACE_TRAINER;
        }
    } else {
        data->state = STATE_SWITCH_MOVEMENT_TYPE_NONE;
    }

    return 0;
}

int ApproachingTrainerTask_WaitPlayerFaceTrainer(ApproachingTrainerData *data)
{
    MapObject *mapObj = PlayerAvatar_GetMapObject(data->playerAvatar);

    if (LocalMapObj_CheckAnimationFinished(mapObj) == FALSE) {
        return 0;
    }

    sub_020656AC(mapObj);
    data->state = STATE_SWITCH_MOVEMENT_TYPE_NONE;

    return 1;
}

int ApproachingTrainerTask_SwitchMovementTypeNone(ApproachingTrainerData *data);

int ApproachingTrainerTask_Done(ApproachingTrainerData *data);

extern int (*const sApproachingTrainerTask[])(ApproachingTrainerData *);
