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
#include "dpcall/MapObject_GetXCoord.h"
#include "dpcall/MapObject_GetZCoord.h"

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

void VsSeekerSystem_SetState(VsSeekerSystem *vsSeeker, enum VsSeekerState state);

enum VsSeekerUsability VsSeekerSystem_CheckUsability(VsSeekerSystem *vsSeeker);

void VsSeekerSystem_CollectViableNPCs(VsSeekerSystem *vsSeeker);

BOOL VsSeeker_IsMoveCodeHidden(u32 moveCode);

BOOL VsSeeker_UpdateStepCount(FieldSystem *fieldSystem);

void VsSeeker_ClearRematchMoveCode(FieldSystem *fieldSystem);

void VsSeekerSystem_StartAnimation(VsSeekerSystem *vsSeeker, MapObject *mapObj, const MapObjectAnimCmd *animCmdList);

void VsSeekerSystem_StartAnimationTask(VsSeekerSystem *vsSeeker, SysTask *animTask);

void VsSeeker_TrackAnimation(SysTask *task, void *param);

s32 VsSeekerSystem_GetNumActiveAnimations(VsSeekerSystem *vsSeeker);

BOOL VsSeekerSystem_PickRematchTrainers(VsSeekerSystem *vsSeeker);

u16 VsSeeker_GetTrainerIDFromMapObject(MapObject *trainerObj);

u16 VsSeeker_GetRematchTrainerID(FieldSystem *fieldSystem, MapObject *trainerObj, u16 trainerID);

u16 VsSeeker_GetRematchDataIndexForTrainer(FieldSystem *fieldSystem, u16 trainerID);

u16 VsSeeker_GetCurrentLevelForRematchData(FieldSystem *fieldSystem, u16 rematchDataIndex);

u16 VsSeeker_AdjustRematchLevel(FieldSystem *fieldSystem, u16 rematchDataIndex, u16 level);

u16 VsSeeker_GetNextLowerRematchLevel(u16 rematchDataIndex, u16 level);

u16 VsSeeker_GetTrainerIDForRematchLevel(u16 rematchDataIndex, u16 level);

BOOL VsSeeker_IsTrainerDoingRematchAnimation(MapObject *trainerObj);

void VsSeeker_SetTrainerMoveCode(MapObject *trainerObj, u16 moveCode);

void VsSeeker_SetMoveCodeForFacingDirection(FieldSystem *fieldSystem, MapObject *trainerObj);

BOOL VsSeeker_WaitForNPCsToPause(FieldSystem *fieldSystem);

MapObject *VsSeeker_GetSecondDoubleBattleTrainer(FieldSystem *fieldSystem, MapObject *trainerObj, enum VsSeeker2v2TrainerSearchMode mode)
{
    u32 secondScriptID, secondTrainerID;
    u32 objEventCount = sub_02034B64(fieldSystem);
    u16 scriptID = MapObject_GetScript(trainerObj);
    u16 trainerID = Script_GetTrainerID(scriptID);

    if (Script_IsTrainerDoubleBattle(trainerID) == FALSE) {
        return NULL;
    }

    for (u32 i = 0; i < objEventCount; i++) {
        MapObject *mapObj = MapObjMan_LocalMapObjByIndex(fieldSystem->mapObjMan, i);

        if (mapObj == NULL) {
            continue;
        }

        if (mode == VS_SEEKER_2V2_TRAINER_SEARCH_MODE_REMATCH_ANIM_CHECK
            && MapObject_GetMovementType(mapObj) == MOVEMENT_TYPE_VS_SEEKER_SPIN) {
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
            secondScriptID = MapObject_GetScript(mapObj);
            secondTrainerID = Script_GetTrainerID(secondScriptID);

            if (scriptID != secondScriptID && trainerID == secondTrainerID) {
                return mapObj;
            }
        }
    }

    return NULL;
}
