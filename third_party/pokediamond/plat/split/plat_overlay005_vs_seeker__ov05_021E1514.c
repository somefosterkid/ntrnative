#include "overlay005/vs_seeker.h"

#include <nitro.h>
#include <string.h>

#include "constants/vs_seeker.h"
#include "generated/movement_actions.h"
#include "generated/movement_types.h"
#include "generated/trainer_types.h"
#include "generated/trainers.h"

#include "struct_decls/map_object.h"

#include "field/field_system.h"
#include "overlay005/map_object_anim_cmd.h"
#include "overlay005/ov5_021DFB54.h"

#include "bag.h"
#include "field_task.h"
#include "heap.h"
#include "map_header_data.h"
#include "map_object.h"
#include "math_util.h"
#include "player_avatar.h"
#include "script_manager.h"
#include "sound_playback.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system_flags.h"
#include "system_vars.h"
#include "unk_020655F4.h"
#include "vars_flags.h"

#define VS_SEEKER_SEARCH_RADIUS_LEFT  7
#define VS_SEEKER_SEARCH_RADIUS_RIGHT 7
#define VS_SEEKER_SEARCH_RADIUS_UP    7
#define VS_SEEKER_SEARCH_RADIUS_DOWN  6

#define VS_SEEKER_MAX_BATTERY    100
#define VS_SEEKER_REMATCH_CHANCE 50

#define VS_SEEKER_MAX_REMATCHES     6
#define VS_SEEKER_REMATCH_DATA_NONE 0xFFFF
#define VS_SEEKER_REMATCH_DATA_END  0

// Number of steps for which the rematches are available
// until the Vs. Seeker has to be used again
#define VS_SEEKER_MAX_NUM_ACTIVE_STEPS 100

#define VS_SEEKER_REMATCH_DATA_INDEX_NONE 0xFF

#define NoUniqueRematches(trainerID) { trainerID, trainerID, VS_SEEKER_REMATCH_DATA_END, VS_SEEKER_REMATCH_DATA_END, VS_SEEKER_REMATCH_DATA_END, VS_SEEKER_REMATCH_DATA_END }

enum VsSeekerUsability {
    VS_SEEKER_USABILITY_NO_BATTERY = 0,
    VS_SEEKER_USABILITY_NO_TRAINERS,
    VS_SEEKER_USABILITY_OK,
};

enum VsSeekerState {
    VS_SEEKER_STATE_WAIT_FOR_NPCS = 0,
    VS_SEEKER_STATE_CHECK_USABILITY,
    VS_SEEKER_STATE_START,
    VS_SEEKER_STATE_WAIT_FOR_PLAYER_ANIM,
    VS_SEEKER_STATE_PICK_REMATCH_TRAINERS,
    VS_SEEKER_STATE_WAIT_FOR_REMATCH_ANIMS,
    VS_SEEKER_STATE_WAIT_FOR_VS_SEEKER_SFX,
    VS_SEEKER_STATE_NO_BATTERY,
    VS_SEEKER_STATE_NO_TRAINERS,
    VS_SEEKER_STATE_DONE,
};

enum VsSeeker2v2TrainerSearchMode {
    VS_SEEKER_2V2_TRAINER_SEARCH_MODE_REMATCH_ANIM_CHECK = 0,
    VS_SEEKER_2V2_TRAINER_SEARCH_MODE_REMATCH_ANIM_SET,
};

typedef struct VsSeekerRematchData {
    u16 trainerIDs[VS_SEEKER_MAX_REMATCHES];
} VsSeekerRematchData;

typedef struct VsSeekerSystem {
    enum VsSeekerState state;
    FieldSystem *fieldSystem;
    VarsFlags *varsFlags;
    const VsSeekerRematchData *rematchData;
    MapObject *trainers[64];
    u16 numVisibleTrainers;
    u16 numActiveAnimations;
    u16 *result;
    StringTemplate *template;
    SysTask *playerStateTask;
} VsSeekerSystem;

typedef struct VsSeekerAnimationTask {
    SysTask *trackingTask;
    SysTask *animationTask;
    VsSeekerSystem *vsSeeker;
} VsSeekerAnimationTask;

BOOL VsSeeker_IsMoveCodeHidden(u32 moveCode);
BOOL VsSeeker_ExecuteTask(FieldTask *taskMan);
enum VsSeekerUsability VsSeekerSystem_CheckUsability(VsSeekerSystem *vsSeeker);
void VsSeekerSystem_SetState(VsSeekerSystem *vsSeeker, enum VsSeekerState state);
void VsSeekerSystem_CollectViableNPCs(VsSeekerSystem *vsSeeker);
void VsSeekerSystem_StartAnimation(VsSeekerSystem *vsSeeker, MapObject *mapObj, const MapObjectAnimCmd *animCmdList);
void VsSeekerSystem_StartAnimationTask(VsSeekerSystem *vsSeeker, SysTask *animTask);
void VsSeeker_TrackAnimation(SysTask *task, void *param);
s32 VsSeekerSystem_GetNumActiveAnimations(VsSeekerSystem *vsSeeker);
BOOL VsSeekerSystem_PickRematchTrainers(VsSeekerSystem *vsSeeker);
u16 VsSeeker_GetTrainerIDFromMapObject(MapObject *trainerObj);
void VsSeeker_ClearRematchMoveCode(FieldSystem *fieldSystem);
u16 VsSeeker_GetRematchDataIndexForTrainer(FieldSystem *fieldSystem, u16 trainerID);
u16 VsSeeker_GetCurrentLevelForRematchData(FieldSystem *fieldSystem, u16 rematchDataIndex);
u16 VsSeeker_AdjustRematchLevel(FieldSystem *fieldSystem, u16 rematchDataIndex, u16 index);
u16 VsSeeker_GetNextLowerRematchLevel(u16 rematchDataIndex, u16 level);
u16 VsSeeker_GetTrainerIDForRematchLevel(u16 rematchDataIndex, u16 level);
BOOL VsSeeker_IsTrainerDoingRematchAnimation(MapObject *trainerObj);
void VsSeeker_SetTrainerMoveCode(MapObject *trainerObj, u16 moveCode);
BOOL VsSeeker_WaitForNPCsToPause(FieldSystem *fieldSystem);
MapObject *VsSeeker_GetSecondDoubleBattleTrainer(FieldSystem *fieldSystem, MapObject *trainerObj, enum VsSeeker2v2TrainerSearchMode mode);

#define _ VS_SEEKER_REMATCH_DATA_NONE
extern const VsSeekerRematchData gVsSeekerRematchData[240];
#undef _

extern const MapObjectAnimCmd sVsSeekerAnimDoubleExclamationMark[3];

extern const MapObjectAnimCmd sVsSeekerAnimSingleExclamationMark[2];

void VsSeeker_Start(FieldTask *taskMan, StringTemplate *template, u16 *outResult);

BOOL VsSeeker_ExecuteTask(FieldTask *taskMan);

void VsSeekerSystem_SetState(VsSeekerSystem *vsSeeker, enum VsSeekerState state)
{
    vsSeeker->state = state;
}

enum VsSeekerUsability VsSeekerSystem_CheckUsability(VsSeekerSystem *vsSeeker)
{
    if (SystemVars_GetVsSeekerBattery(vsSeeker->varsFlags) == VS_SEEKER_MAX_BATTERY) {
        if (vsSeeker->numVisibleTrainers == 0) {
            return VS_SEEKER_USABILITY_NO_TRAINERS;
        }

        return VS_SEEKER_USABILITY_OK;
    }

    return VS_SEEKER_USABILITY_NO_BATTERY;
}

void VsSeekerSystem_CollectViableNPCs(VsSeekerSystem *vsSeeker)
{
    // Can't get this to match with C99 style declarations
    int numVisibleTrainers;
    int xMin, xMax, zMin, zMax;
    u32 objEventCount = sub_02034B64(vsSeeker->fieldSystem);

    numVisibleTrainers = 0;

    for (int i = 0; i < objEventCount; i++) {
        vsSeeker->trainers[i] = NULL;
    }

    int playerX = PlayerAvatar_GetXPos(vsSeeker->fieldSystem->playerAvatar);
    int playerZ = PlayerAvatar_GetZPos(vsSeeker->fieldSystem->playerAvatar);
    xMin = playerX - VS_SEEKER_SEARCH_RADIUS_LEFT;
    xMax = playerX + VS_SEEKER_SEARCH_RADIUS_RIGHT;
    zMin = playerZ - VS_SEEKER_SEARCH_RADIUS_UP;
    zMax = playerZ + VS_SEEKER_SEARCH_RADIUS_DOWN;

    if (xMin < 0) {
        xMin = 0;
    }

    if (zMin < 0) {
        zMin = 0;
    }

    for (int i = 0; i < objEventCount; i++) {
        MapObject *mapObj = MapObjMan_LocalMapObjByIndex(vsSeeker->fieldSystem->mapObjMan, i);

        if (mapObj == NULL) {
            continue;
        }

        switch (MapObject_GetTrainerType(mapObj)) {
        case TRAINER_TYPE_NORMAL:
        case TRAINER_TYPE_VIEW_ALL_DIRECTIONS:
        case TRAINER_TYPE_FACE_SIDES:
        case TRAINER_TYPE_FACE_COUNTERCLOCKWISE:
        case TRAINER_TYPE_FACE_CLOCKWISE:
        case TRAINER_TYPE_SPIN_COUNTERCLOCKWISE:
        case TRAINER_TYPE_SPIN_CLOCKWISE:
            int trainerX = BattleSystem_GetPCBoxes(mapObj);
            int trainerZ = Easy3DObject_IsVisible(mapObj);

            if (trainerX >= xMin && trainerX <= xMax
                && trainerZ >= zMin && trainerZ <= zMax
                && VsSeeker_IsMoveCodeHidden(MapObject_GetMovementType(mapObj)) == FALSE) {
                vsSeeker->trainers[numVisibleTrainers] = mapObj;
                numVisibleTrainers++;
            }
        }
    }

    vsSeeker->numVisibleTrainers = numVisibleTrainers;
    return;
}

BOOL VsSeeker_IsMoveCodeHidden(u32 moveCode)
{
    switch (moveCode) {
    case MOVEMENT_TYPE_DISGUISE_SNOW:
    case MOVEMENT_TYPE_DISGUISE_SAND:
    case MOVEMENT_TYPE_DISGUISE_ROCK:
    case MOVEMENT_TYPE_DISGUISE_GRASS:
        return TRUE;
    }

    return FALSE;
}

BOOL VsSeeker_UpdateStepCount(FieldSystem *fieldSystem)
{
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);
    u16 battery = SystemVars_GetVsSeekerBattery(varsFlags);
    u16 activeStepCount = SystemVars_GetVsSeekerStepCount(varsFlags);

    if (Bag_CanRemoveItem(SaveData_GetBag(fieldSystem->saveData), ITEM_VS_SEEKER, 1, HEAP_ID_FIELD1) == TRUE
        && battery < VS_SEEKER_MAX_BATTERY) {
        battery++;
        SystemVars_SetVsSeekerBattery(varsFlags, battery);
    }

    if (SystemFlag_CheckVsSeekerUsed(varsFlags) == TRUE) {
        if (activeStepCount < VS_SEEKER_MAX_NUM_ACTIVE_STEPS) {
            activeStepCount++;
            SystemVars_SetVsSeekerStepCount(varsFlags, activeStepCount);
        }

        if (activeStepCount == VS_SEEKER_MAX_NUM_ACTIVE_STEPS) {
            SystemVars_ResetVsSeeker(varsFlags);
            VsSeeker_ClearRematchMoveCode(fieldSystem);
        }
    }

    return FALSE;
}

void VsSeeker_ClearRematchMoveCode(FieldSystem *fieldSystem)
{
    u32 objEventCount = sub_02034B64(fieldSystem);

    for (int i = 0; i < objEventCount; i++) {
        MapObject *mapObj = MapObjMan_LocalMapObjByIndex(fieldSystem->mapObjMan, i);

        if (mapObj == NULL) {
            continue;
        }

        if (MapObject_GetMovementType(mapObj) == MOVEMENT_TYPE_VS_SEEKER_SPIN) {
            VsSeeker_SetTrainerMoveCode(mapObj, MOVEMENT_TYPE_LOOK_AROUND);
        }
    }
}

void VsSeekerSystem_StartAnimation(VsSeekerSystem *vsSeeker, MapObject *mapObj, const MapObjectAnimCmd *animCmdList)
{
    SysTask *animTask = MapObject_StartAnimation(mapObj, animCmdList);
    vsSeeker->numActiveAnimations++;

    VsSeekerSystem_StartAnimationTask(vsSeeker, animTask);
}

void VsSeekerSystem_StartAnimationTask(VsSeekerSystem *vsSeeker, SysTask *animTask)
{
    VsSeekerAnimationTask *vssAnimTask = Heap_Alloc(HEAP_ID_FIELD1, sizeof(VsSeekerAnimationTask));
    if (vssAnimTask == NULL) {
        GF_ASSERT(FALSE);
        return;
    }

    vssAnimTask->vsSeeker = vsSeeker;
    vssAnimTask->animationTask = animTask;
    vssAnimTask->trackingTask = SysTask_Start(VsSeeker_TrackAnimation, vssAnimTask, 0);
}

void VsSeeker_TrackAnimation(SysTask *task, void *param)
{
    VsSeekerAnimationTask *vssAnimTask = (VsSeekerAnimationTask *)param;

    if (MapObject_HasAnimationEnded(vssAnimTask->animationTask) == TRUE) {
        if (vssAnimTask->vsSeeker->numActiveAnimations == 0) {
            GF_ASSERT(FALSE);
        }

        vssAnimTask->vsSeeker->numActiveAnimations--;

        MapObject_FinishAnimation(vssAnimTask->animationTask);
        SysTask_Done(vssAnimTask->trackingTask);
        Heap_FreeExplicit(HEAP_ID_FIELD1, param);
    }
}

s32 VsSeekerSystem_GetNumActiveAnimations(VsSeekerSystem *vsSeeker)
{
    return vsSeeker->numActiveAnimations;
}

BOOL VsSeekerSystem_PickRematchTrainers(VsSeekerSystem *vsSeeker)
{
    VarsFlags *varsFlags = SaveData_GetVarsFlags(vsSeeker->fieldSystem->saveData);
    BOOL anyAvailable = FALSE;

    for (int i = 0; i < vsSeeker->numVisibleTrainers; i++) {
        u16 trainerID = VsSeeker_GetTrainerIDFromMapObject(vsSeeker->trainers[i]);

        if (Script_IsTrainerDefeated(vsSeeker->fieldSystem, trainerID) == FALSE) {
            VsSeekerSystem_StartAnimation(vsSeeker, vsSeeker->trainers[i], sVsSeekerAnimSingleExclamationMark);
            anyAvailable = TRUE;
        } else {
            if (LCRNG_Next() % 100 < VS_SEEKER_REMATCH_CHANCE
                && VsSeeker_IsTrainerDoingRematchAnimation(vsSeeker->trainers[i]) == FALSE) {
                VsSeeker_SetTrainerMoveCode(vsSeeker->trainers[i], MOVEMENT_TYPE_VS_SEEKER_SPIN);
                VsSeekerSystem_StartAnimation(vsSeeker, vsSeeker->trainers[i], sVsSeekerAnimDoubleExclamationMark);

                MapObject *secondTrainer = VsSeeker_GetSecondDoubleBattleTrainer(vsSeeker->fieldSystem, vsSeeker->trainers[i], VS_SEEKER_2V2_TRAINER_SEARCH_MODE_REMATCH_ANIM_CHECK);

                if (secondTrainer != NULL) {
                    VsSeeker_SetTrainerMoveCode(secondTrainer, MOVEMENT_TYPE_VS_SEEKER_SPIN);
                    VsSeekerSystem_StartAnimation(vsSeeker, secondTrainer, sVsSeekerAnimDoubleExclamationMark);
                }

                anyAvailable = TRUE;
                SystemFlag_SetVsSeekerUsed(varsFlags);
            }
        }
    }

    return anyAvailable;
}

u16 VsSeeker_GetTrainerIDFromMapObject(MapObject *trainerObj)
{
    return Script_GetTrainerID(MapObject_GetScript(trainerObj));
}

u16 VsSeeker_GetRematchTrainerID(FieldSystem *fieldSystem, MapObject *trainerObj, u16 trainerID)
{
    if (VsSeeker_IsTrainerDoingRematchAnimation(trainerObj) == FALSE) {
        return TRAINER_NONE;
    }

    u16 index = VsSeeker_GetRematchDataIndexForTrainer(fieldSystem, trainerID);
    if (index == VS_SEEKER_REMATCH_DATA_INDEX_NONE) {
        return TRAINER_NONE;
    }

    u16 level = VsSeeker_GetCurrentLevelForRematchData(fieldSystem, index);
    level = VsSeeker_AdjustRematchLevel(fieldSystem, index, level);
    return VsSeeker_GetTrainerIDForRematchLevel(index, level);
}

u16 VsSeeker_GetRematchDataIndexForTrainer(FieldSystem *fieldSystem, u16 trainerID)
{
    for (int i = 0; i < (NELEMS(gVsSeekerRematchData)); i++) {
        if (gVsSeekerRematchData[i].trainerIDs[0] != trainerID) {
            continue;
        }

        return i;
    }

    return VS_SEEKER_REMATCH_DATA_INDEX_NONE;
}

u16 VsSeeker_GetCurrentLevelForRematchData(FieldSystem *fieldSystem, u16 rematchDataIndex)
{
    int level;

    for (level = 1; level < VS_SEEKER_MAX_REMATCHES; level++) {
        if (gVsSeekerRematchData[rematchDataIndex].trainerIDs[level] == VS_SEEKER_REMATCH_DATA_END) {
            return level - 1;
        }

        u16 trainerID = gVsSeekerRematchData[rematchDataIndex].trainerIDs[level];
        if (trainerID != VS_SEEKER_REMATCH_DATA_NONE
            && Script_IsTrainerDefeated(fieldSystem, trainerID) == FALSE) {
            return level;
        }
    }

    return level - 1;
}

u16 VsSeeker_AdjustRematchLevel(FieldSystem *fieldSystem, u16 rematchDataIndex, u16 level)
{
    VarsFlags *varsFlags = SaveData_GetVarsFlags(fieldSystem->saveData);

    if (level != 0 && SystemFlag_CheckUnlockedVsSeekerLevel(varsFlags, level) == FALSE) {
        level = VsSeeker_GetNextLowerRematchLevel(rematchDataIndex, level);
    }

    return level;
}

u16 VsSeeker_GetNextLowerRematchLevel(u16 rematchDataIndex, u16 level)
{
    // Declaration is needed to match.
    const VsSeekerRematchData *rematchData = gVsSeekerRematchData;

    for (u16 i = level - 1; i > 0; i--) {
        if (rematchData[rematchDataIndex].trainerIDs[i] != VS_SEEKER_REMATCH_DATA_NONE) {
            return i;
        }
    }

    return 0;
}

u16 VsSeeker_GetTrainerIDForRematchLevel(u16 rematchDataIndex, u16 level)
{
    return gVsSeekerRematchData[rematchDataIndex].trainerIDs[level];
}

BOOL VsSeeker_IsTrainerDoingRematchAnimation(MapObject *trainerObj)
{
    return MapObject_GetMovementType(trainerObj) == MOVEMENT_TYPE_VS_SEEKER_SPIN;
}

void VsSeeker_SetTrainerMoveCode(MapObject *trainerObj, u16 moveCode)
{
    MapObject_SwitchMovementType(trainerObj, moveCode);
}

void VsSeeker_SetMoveCodeForFacingDirection(FieldSystem *fieldSystem, MapObject *trainerObj)
{
    if (trainerObj == NULL) {
        return;
    }

    int dir = MapObject_GetFacingDir(trainerObj);

    u32 moveCode;
    if (dir == DIR_NORTH) {
        moveCode = MOVEMENT_TYPE_LOOK_NORTH;
    } else if (dir == DIR_SOUTH) {
        moveCode = MOVEMENT_TYPE_LOOK_SOUTH;
    } else if (dir == DIR_WEST) {
        moveCode = MOVEMENT_TYPE_LOOK_WEST;
    } else {
        moveCode = MOVEMENT_TYPE_LOOK_EAST;
    }

    MapObject *secondTrainer = VsSeeker_GetSecondDoubleBattleTrainer(fieldSystem, trainerObj, VS_SEEKER_2V2_TRAINER_SEARCH_MODE_REMATCH_ANIM_SET);
    if (secondTrainer != NULL) {
        VsSeeker_SetTrainerMoveCode(secondTrainer, moveCode);
    }

    VsSeeker_SetTrainerMoveCode(trainerObj, moveCode);
}

BOOL VsSeeker_WaitForNPCsToPause(FieldSystem *fieldSystem);

MapObject *VsSeeker_GetSecondDoubleBattleTrainer(FieldSystem *fieldSystem, MapObject *trainerObj, enum VsSeeker2v2TrainerSearchMode mode);
