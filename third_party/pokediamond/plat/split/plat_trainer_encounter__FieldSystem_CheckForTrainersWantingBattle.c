#define DP_MAX_TRAINERS 850 // D/P trainer data count (Platinum: MAX_TRAINERS)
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
/* dropped trainer_types.h */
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

BOOL FieldSystem_CheckForTrainersWantingBattle(FieldSystem *fieldSystem, BOOL hasTwoAliveMons)
{
    ApproachingTrainerTemplate trainer;
    MapObjectManager *mapObjMan = fieldSystem->mapObjMan;
    PlayerAvatar *playerAvatar = fieldSystem->playerAvatar;

    if (!FindUndefeatedTrainerInSight(fieldSystem, mapObjMan, playerAvatar, NULL, &trainer)) {
        return FALSE;
    }

    if (!trainer.isDoubleBattle) {
        ApproachingTrainerTemplate trainerTwo;

        ScriptManager_Set(fieldSystem, SCRIPT_ID(SINGLE_BATTLES, DP_MAX_TRAINERS), trainer.trainerMapObj);

        if (!hasTwoAliveMons || !FindUndefeatedTrainerInSight(fieldSystem, mapObjMan, playerAvatar, trainer.trainerMapObj, &trainerTwo)) {
            ScriptManager_SetApproachingTrainer(fieldSystem, trainer.trainerMapObj, trainer.distance, trainer.direction, trainer.script, trainer.trainerID, APPROACH_TYPE_SINGLES, 0);
            return TRUE;
        }

        ScriptManager_SetApproachingTrainer(fieldSystem, trainer.trainerMapObj, trainer.distance, trainer.direction, trainer.script, trainer.trainerID, APPROACH_TYPE_VS2, 0);
        ScriptManager_SetApproachingTrainer(fieldSystem, trainerTwo.trainerMapObj, trainerTwo.distance, trainerTwo.direction, trainerTwo.script, trainerTwo.trainerID, APPROACH_TYPE_VS2, 1);

        return TRUE;
    }

    if (trainer.isDoubleBattle == TRUE) {
        MapObject *trainerTwoMapObj;
        ApproachingTrainerTemplate trainerTwo;

        if (!hasTwoAliveMons) {
            return FALSE;
        }

        trainerTwoMapObj = FindTrainerPartner(fieldSystem, mapObjMan, trainer.trainerMapObj, trainer.trainerID);

        ApproachingTrainer_Init(&trainerTwo, trainerTwoMapObj, trainer.distance, trainer.direction);
        ScriptManager_Set(fieldSystem, SCRIPT_ID(SINGLE_BATTLES, DP_MAX_TRAINERS), trainer.trainerMapObj);
        ScriptManager_SetApproachingTrainer(fieldSystem, trainer.trainerMapObj, trainer.distance, trainer.direction, trainer.script, trainer.trainerID, APPROACH_TYPE_DOUBLES, 0);
        ScriptManager_SetApproachingTrainer(fieldSystem, trainerTwo.trainerMapObj, trainerTwo.distance, trainerTwo.direction, trainerTwo.script, trainerTwo.trainerID, APPROACH_TYPE_DOUBLES, 1);

        return TRUE;
    }

    GF_ASSERT(FALSE);
    return FALSE;
}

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

int ApproachingTrainerTask_Unk_06(ApproachingTrainerData *data);

int ApproachingTrainerTask_RevealTrainer(ApproachingTrainerData *data);

int ApproachingTrainerTask_WaitRevealTrainer(ApproachingTrainerData *data);

int ApproachingTrainerTask_DelayCheckNextToPlayer(ApproachingTrainerData *data);

int ApproachingTrainerTask_CheckNextToPlayer(ApproachingTrainerData *data);

int ApproachingTrainerTask_StepTowardsPlayer(ApproachingTrainerData *data);

int ApproachingTrainerTask_WaitStepTowardsPlayer(ApproachingTrainerData *data);

int ApproachingTrainerTask_DelayNextToPlayer(ApproachingTrainerData *data);

int ApproachingTrainerTask_TryPlayerFaceTrainer(ApproachingTrainerData *data);

int ApproachingTrainerTask_WaitPlayerFaceTrainer(ApproachingTrainerData *data);

int ApproachingTrainerTask_SwitchMovementTypeNone(ApproachingTrainerData *data);

int ApproachingTrainerTask_Done(ApproachingTrainerData *data);

extern int (*const sApproachingTrainerTask[])(ApproachingTrainerData *);
