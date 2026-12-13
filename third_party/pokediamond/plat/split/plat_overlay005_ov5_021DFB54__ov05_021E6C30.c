#include "overlay005/ov5_021DFB54.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/map_object.h"
#include "constants/player_avatar.h"
#include "generated/game_records.h"
#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "field/field_system.h"
#include "overlay005/dist_world_surf_mount_renderer.h"
#include "overlay005/field_effect_manager.h"
#include "overlay005/map_object_anim_cmd.h"
#include "overlay005/ov5_021EB1A0.h"
#include "overlay005/ov5_021ECE40.h"
#include "overlay005/ov5_021F2850.h"
#include "overlay005/struct_ov5_021D1BEC_decl.h"
#include "overlay005/surf_mount_renderer.h"
#include "overlay006/hm_cut_in.h"
#include "overlay006/ov6_02248050.h"
#include "overlay006/wild_encounters.h"
#include "overlay009/ov9_02249960.h"

#include "billboard.h"
#include "encounter.h"
#include "field_battle_data_transfer.h"
#include "field_bgm.h"
#include "field_task.h"
#include "game_records.h"
#include "heap.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "overworld_anim_manager.h"
#include "party.h"
#include "persisted_map_features_init.h"
#include "player_avatar.h"
#include "player_move.h"
#include "pokemon.h"
#include "sound.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "unk_020655F4.h"

typedef struct MonRideTask {
    BOOL playCutIn;
    int playerGender;
    Pokemon *partyMon;
    SysTask *HMCutInTask;
} MonRideTask;

typedef struct SurfTaskEnv {
    int state;
    int direction;
    int dummy;
    MonRideTask monRideTask;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *playerObject;
    OverworldAnimManager *unk_28;
} SurfTaskEnv;

typedef struct RockClimbTaskEnv {
    int state;
    int direction;
    int dummy;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *playerObject;
    OverworldAnimManager *unk_18;
    MonRideTask monRideTask;
    UnkStruct_ov5_021D1BEC *unk_2C;
} RockClimbTaskEnv;

typedef struct WaterfallTaskEnv {
    int state;
    int direction;
    int movementCounter;
    int targetX;
    int targetY;
    int targetZ;
    fx32 distanceMoved;
    VecFx32 deltaPos;
    VecFx32 targetPosition;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *playerObject;
    MonRideTask monRideTask;
    UnkStruct_ov5_021D1BEC *unk_50;
} WaterfallTaskEnv;

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *unk_10;
    DistWorldFallingBoulder *unk_14;
} UnkStruct_ov5_021DFF88;

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *unk_10;
    OverworldAnimManager *unk_14;
} UnkStruct_ov5_021E0390;

typedef struct StuckInDeepMudTaskEnv {
    int state;
    int stepCounter;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
} StuckInDeepMudTaskEnv;

typedef struct {
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
    MapObject *playerObject;
    int unk_0C;
    int playerGender;
    SysTask *unk_14;
} UnkStruct_ov5_021E0DE0;

typedef struct {
    int unk_00;
    int unk_04;
    FieldSystem *fieldSystem;
    PlayerAvatar *playerAvatar;
} UnkStruct_ov5_021E0FF0;

int ov5_021DFE68(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
int ov5_021DFEF4(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
int ov5_021DFF1C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
void ov5_021DFF88(int param0, FieldSystem *param1, PlayerAvatar *playerAvatar, MapObject *param3);
BOOL ov5_021DFFBC(FieldTask *param0);
void SurfTask_Start(FieldSystem *fieldSystem, int direction, const MonRideTask *monRideTask);
BOOL FieldTask_UseSurf(FieldTask *task);
int ov5_021E032C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
void ov5_021E0390(int param0, FieldSystem *param1, PlayerAvatar *playerAvatar);
BOOL ov5_021E03C8(FieldTask *param0);
int ov5_021E04A8(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
BOOL FieldSystem_TryGetStuckInDeepMud(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);
void FieldSystem_CreateTaskStuckInDeepMud(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar);
BOOL FieldTask_StuckInDeepMud(FieldTask *param0);
int ov5_021E067C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2);
int ov5_021E06A8(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar);
void RockClimbTask_Start(FieldSystem *fieldSystem, int param1, const MonRideTask *param2);
BOOL FieldTask_UseRockClimb(FieldTask *param0);
WaterfallTaskEnv *WaterfallTaskEnv_New(FieldSystem *fieldSystem, int param1, const MonRideTask *monRideTask);
BOOL FieldTask_UseWaterfall(FieldTask *param0);
SysTask *ov5_021E0F54(FieldSystem *fieldSystem, u32 param1);
void ov5_021E0FC0(SysTask *param0);
void ov5_021E0FF0(SysTask *param0, void *param1);
static void MonRideTask_Init(FieldSystem *fieldSystem, Pokemon *partyMon, MonRideTask *monRideTask);
void NewMonRideCutIn(FieldSystem *fieldSystem, MonRideTask *monRideTask);
BOOL CheckMonRideCutInFinished(MonRideTask *monRideTask);
void PlayerAvatar_Redraw(PlayerAvatar *playerAvatar, int param1);
static void ov5_021E10C0(void *param0, const Billboard *param1);
MapObject *ov5_021E10D4(PlayerAvatar *playerAvatar, int param1);
void *MonRideTaskEnv_New(int size);
void MonRideTaskEnv_Free(void *taskEnv);
Pokemon *GetPokemonByIndex(FieldSystem *fieldSystem, int partySlot);
void ov5_021E0DE0(FieldSystem *fieldSystem);
BOOL ov5_021E0E10(FieldTask *param0);
int SubTask_RockClimb_PlayCutIn(RockClimbTaskEnv *taskEnv);
int SubTask_RockClimb_WaitCutIn(RockClimbTaskEnv *taskEnv);
int SubTask_RockClimb_CreateMount(RockClimbTaskEnv *taskEnv);
int SubTask_RockClimb_HopOn(RockClimbTaskEnv *taskEnv);
int SubTask_RockClimb_WaitHop(RockClimbTaskEnv *taskEnv);
int SubTask_RockClimb_Move(RockClimbTaskEnv *taskEnv);
int SubTask_RockClimb_LoopOrHopOff(RockClimbTaskEnv *taskEnv);
int SubTask_RockClimb_WaitFinished(RockClimbTaskEnv *taskEnv);
int SubTask_Waterfall_PlayAscentCutIn(WaterfallTaskEnv *taskEnv);
int SubTask_Waterfall_WaitForAscentCutIn(WaterfallTaskEnv *taskEnv);
int SubTask_Waterfall_InitAscent(WaterfallTaskEnv *taskEnv);
int SubTask_Waterfall_Ascend(WaterfallTaskEnv *taskEnv);
int SubTask_Waterfall_FinishAscent(WaterfallTaskEnv *taskEnv);
int SubTask_Waterfall_PlayDescentCutIn(WaterfallTaskEnv *taskEnv);
int SubTask_Waterfall_WaitForDescentCutIn(WaterfallTaskEnv *taskEnv);
int SubTask_Waterfall_InitDescent(WaterfallTaskEnv *taskEnv);
int SubTask_Waterfall_Descend(WaterfallTaskEnv *taskEnv);
int SubTask_Waterfall_FinishDescent(WaterfallTaskEnv *taskEnv);

extern void (*const sPlayerAvatarRequestStateTbl[10])(PlayerAvatar *);

typedef int (*RockClimbTaskFunc)(RockClimbTaskEnv *);
typedef int (*WaterfallTaskFunc)(WaterfallTaskEnv *);

extern const RockClimbTaskFunc sRockClimbTasks[8];

extern const WaterfallTaskFunc sWaterfallTasksAscend[5];

extern const WaterfallTaskFunc sWaterfallTasksDescend[5];

void PlayerAvatar_SetTransitionState(PlayerAvatar *playerAvatar, u32 bit);

void PlayerAvatar_RequestChangeState(PlayerAvatar *playerAvatar);

void PlayerAvatar_RequestStateWalking(PlayerAvatar *playerAvatar);

void PlayerAvatar_RequestStateCycle(PlayerAvatar *playerAvatar);

void PlayerAvatar_RequestStateSurf(PlayerAvatar *playerAvatar);

void ov5_021DFCE4(PlayerAvatar *playerAvatar);

void ov5_021DFCF0(PlayerAvatar *playerAvatar);

void ov5_021DFD0C(PlayerAvatar *playerAvatar);

void PlayerAvatar_RequestStatePoketch(PlayerAvatar *playerAvatar);

void PlayerAvatar_RequestStateSave(PlayerAvatar *playerAvatar);

void PlayerAvatar_RequestStateHeal(PlayerAvatar *playerAvatar);

void ov5_021DFDC4(PlayerAvatar *playerAvatar);

extern void (*const sPlayerAvatarRequestStateTbl[10])(PlayerAvatar *);

int ov5_021DFDE0(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, enum FaceDirection dir, int param3);

int ov5_021DFE68(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);

int ov5_021DFEF4(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);

int ov5_021DFF1C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);

void ov5_021DFF88(int param0, FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, MapObject *param3);

BOOL ov5_021DFFBC(FieldTask *param0);

void SurfTask_Start(FieldSystem *fieldSystem, int direction, const MonRideTask *monRideTask);

void FieldTask_StartUseSurf(FieldTask *task, int direction, int partySlot);

BOOL PlayerAvatar_CanUseSurf(PlayerAvatar *playerAvatar, u32 currTileBehavior, u32 nextTileBehavior);

BOOL FieldTask_UseSurf(FieldTask *task);

int ov5_021E032C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);

void ov5_021E0390(int param0, FieldSystem *fieldSystem, PlayerAvatar *param2);

BOOL ov5_021E03C8(FieldTask *param0);

int ov5_021E04A8(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);

BOOL FieldSystem_TryGetStuckInDeepMud(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2, int param3);

void FieldSystem_CreateTaskStuckInDeepMud(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar);

BOOL FieldTask_StuckInDeepMud(FieldTask *fieldTaskEnv);

int ov5_021E067C(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar, int param2);

int ov5_021E06A8(FieldSystem *fieldSystem, PlayerAvatar *playerAvatar);

void RockClimbTask_Start(FieldSystem *fieldSystem, int direction, const MonRideTask *monRideTask);

void FieldTask_StartUseRockClimb(FieldTask *task, int direction, int partySlot);

BOOL PlayerAvatar_CanUseRockClimb(u32 metatileBehavior, int facingDir);

BOOL FieldTask_UseRockClimb(FieldTask *task);

int SubTask_RockClimb_PlayCutIn(RockClimbTaskEnv *taskEnv);

int SubTask_RockClimb_WaitCutIn(RockClimbTaskEnv *taskEnv);

int SubTask_RockClimb_CreateMount(RockClimbTaskEnv *taskEnv);

int SubTask_RockClimb_HopOn(RockClimbTaskEnv *taskEnv);

int SubTask_RockClimb_WaitHop(RockClimbTaskEnv *taskEnv);

int SubTask_RockClimb_Move(RockClimbTaskEnv *taskEnv);

int SubTask_RockClimb_LoopOrHopOff(RockClimbTaskEnv *taskEnv);

int SubTask_RockClimb_WaitFinished(RockClimbTaskEnv *taskEnv);

WaterfallTaskEnv *WaterfallTaskEnv_New(FieldSystem *fieldSystem, int direction, const MonRideTask *monRideTask);

void ov5_021E097C(FieldSystem *fieldSystem, int param1);

void FieldTask_StartUseWaterfall(FieldTask *task, int direction, int partySlot);

BOOL FieldTask_UseWaterfall(FieldTask *param0)
{
    int v0;
    WaterfallTaskEnv *taskEnv = FieldTask_GetEnv(param0);

    do {
        if (taskEnv->direction == DIR_NORTH) {
            v0 = sWaterfallTasksAscend[taskEnv->state](taskEnv);
        } else {
            v0 = sWaterfallTasksDescend[taskEnv->state](taskEnv);
        }
    } while (v0 == 2);

    if (v0 == 1) {
        MonRideTaskEnv_Free(taskEnv);
        return TRUE;
    }

    return FALSE;
}

int SubTask_Waterfall_PlayAscentCutIn(WaterfallTaskEnv *taskEnv)
{
    if (taskEnv->monRideTask.playCutIn == TRUE) {
        NewMonRideCutIn(taskEnv->fieldSystem, &taskEnv->monRideTask);
        taskEnv->state++;
        return 0;
    }

    taskEnv->state = 2;
    return 1; // WARN: This prematurely terminates the parent task. If modifying the code to skip the cut-in, this must be changed to 2.
}

int SubTask_Waterfall_WaitForAscentCutIn(WaterfallTaskEnv *taskEnv)
{
    if (CheckMonRideCutInFinished(&taskEnv->monRideTask) == TRUE) {
        Sound_PlayEffect(SEQ_SE_DP_FW463_sseq);
        taskEnv->state++;
    }

    return 0;
}

int SubTask_Waterfall_InitAscent(WaterfallTaskEnv *taskEnv)
{
    int targetX, targetZ;
    VecFx32 playerPos, deltaPos;

    targetX = MapObject_GetX(taskEnv->playerObject) + (MapObject_GetDxFromDir(DIR_NORTH) << 1);
    targetZ = MapObject_GetZ(taskEnv->playerObject) + (MapObject_GetDzFromDir(DIR_NORTH) << 1);

    VecFx32_SetPosFromMapCoords(targetX, targetZ, &taskEnv->targetPosition);
    MapObject_RecalculatePositionHeight(taskEnv->fieldSystem, &taskEnv->targetPosition);

    taskEnv->targetX = targetX;
    taskEnv->targetY = (((taskEnv->targetPosition.y) >> 3) / FX32_ONE);
    taskEnv->targetZ = targetZ;

    MapObject_GetPosPtr(taskEnv->playerObject, &playerPos);

    GF_ASSERT(playerPos.z > taskEnv->targetPosition.z);
    GF_ASSERT(playerPos.y < taskEnv->targetPosition.y);

    deltaPos.x = 0;
    deltaPos.y = taskEnv->targetPosition.y - playerPos.y;
    deltaPos.z = taskEnv->targetPosition.z - playerPos.z;
    deltaPos.y /= 64;
    deltaPos.z /= 64;

    taskEnv->deltaPos = deltaPos;
    taskEnv->unk_50 = ov6_022485F4(taskEnv->fieldSystem);
    taskEnv->state++;

    return 0;
}

int SubTask_Waterfall_Ascend(WaterfallTaskEnv *taskEnv)
{
    VecFx32 newPos;

    MapObject_GetPosPtr(taskEnv->playerObject, &newPos);

    newPos.y += taskEnv->deltaPos.y;

    if (newPos.y > taskEnv->targetPosition.y) {
        newPos.y = taskEnv->targetPosition.y;
    }

    MapObject_SetPos(taskEnv->playerObject, &newPos);

    taskEnv->movementCounter++;

    if (taskEnv->movementCounter >= 32) {
        taskEnv->movementCounter = 0;
        taskEnv->state++;
    }

    return 0;
}

int SubTask_Waterfall_FinishAscent(WaterfallTaskEnv *taskEnv)
{
    VecFx32 newPos;

    MapObject_GetPosPtr(taskEnv->playerObject, &newPos);

    newPos.y += taskEnv->deltaPos.y;

    if (newPos.y > taskEnv->targetPosition.y) {
        newPos.y = taskEnv->targetPosition.y;
    }

    newPos.z += taskEnv->deltaPos.z;

    if (newPos.z < taskEnv->targetPosition.z) {
        newPos.z = taskEnv->targetPosition.z;
    }

    MapObject_SetPos(taskEnv->playerObject, &newPos);

    taskEnv->movementCounter++;

    if (taskEnv->movementCounter < 64) {
        return 0;
    }

    GF_ASSERT(newPos.z == taskEnv->targetPosition.z);
    GF_ASSERT(newPos.y == taskEnv->targetPosition.y);

    MapObject_SetX(taskEnv->playerObject, taskEnv->targetX);
    MapObject_SetY(taskEnv->playerObject, taskEnv->targetY);
    MapObject_SetZ(taskEnv->playerObject, taskEnv->targetZ);
    MapObject_UpdateCoords(taskEnv->playerObject);

    ov6_02248608(taskEnv->unk_50);
    return 1;
}

int SubTask_Waterfall_PlayDescentCutIn(WaterfallTaskEnv *taskEnv)
{
    if (taskEnv->monRideTask.playCutIn == TRUE) {
        NewMonRideCutIn(taskEnv->fieldSystem, &taskEnv->monRideTask);
        taskEnv->state++;
        return 0;
    }

    taskEnv->state = 2;
    return 2;
}

int SubTask_Waterfall_WaitForDescentCutIn(WaterfallTaskEnv *taskEnv)
{
    if (CheckMonRideCutInFinished(&taskEnv->monRideTask) == TRUE) {
        Sound_PlayEffect(SEQ_SE_DP_FW463_sseq);
        taskEnv->state++;
    }

    return 0;
}

int SubTask_Waterfall_InitDescent(WaterfallTaskEnv *taskEnv)
{
    int targetX, targetZ;
    VecFx32 playerPos, deltaPos;

    targetX = MapObject_GetX(taskEnv->playerObject) + (MapObject_GetDxFromDir(DIR_SOUTH) << 1);
    targetZ = MapObject_GetZ(taskEnv->playerObject) + (MapObject_GetDzFromDir(DIR_SOUTH) << 1);

    VecFx32_SetPosFromMapCoords(targetX, targetZ, &taskEnv->targetPosition);
    MapObject_RecalculatePositionHeight(taskEnv->fieldSystem, &taskEnv->targetPosition);

    taskEnv->distanceMoved = 0;
    taskEnv->targetX = targetX;
    taskEnv->targetY = (((taskEnv->targetPosition.y) >> 3) / FX32_ONE);
    taskEnv->targetZ = targetZ;

    MapObject_GetPosPtr(taskEnv->playerObject, &playerPos);

    GF_ASSERT(playerPos.z < taskEnv->targetPosition.z);
    GF_ASSERT(playerPos.y > taskEnv->targetPosition.y);

    deltaPos.x = 0;
    deltaPos.y = taskEnv->targetPosition.y - playerPos.y;
    deltaPos.z = taskEnv->targetPosition.z - playerPos.z;
    deltaPos.y /= 64;
    deltaPos.z /= 64;

    taskEnv->deltaPos = deltaPos;
    taskEnv->unk_50 = ov6_022485F4(taskEnv->fieldSystem);
    taskEnv->state++;

    return 0;
}

int SubTask_Waterfall_Descend(WaterfallTaskEnv *taskEnv)
{
    VecFx32 newPos;

    MapObject_GetPosPtr(taskEnv->playerObject, &newPos);

    newPos.z += taskEnv->deltaPos.z;

    if (newPos.z > taskEnv->targetPosition.z) {
        newPos.z = taskEnv->targetPosition.z;
    } else {
        taskEnv->distanceMoved += taskEnv->deltaPos.z;
    }

    MapObject_SetPos(taskEnv->playerObject, &newPos);

    taskEnv->movementCounter++;

    if (taskEnv->movementCounter >= 32) {
        taskEnv->movementCounter = 0;
        taskEnv->state++;
    }

    return 0;
}

int SubTask_Waterfall_FinishDescent(WaterfallTaskEnv *taskEnv)
{
    VecFx32 newPos;

    MapObject_GetPosPtr(taskEnv->playerObject, &newPos);

    newPos.y += taskEnv->deltaPos.y;

    if (newPos.y < taskEnv->targetPosition.y) {
        newPos.y = taskEnv->targetPosition.y;
    }

    newPos.z += taskEnv->deltaPos.z;

    if (newPos.z > taskEnv->targetPosition.z) {
        newPos.z = taskEnv->targetPosition.z;
    } else {
        taskEnv->distanceMoved += taskEnv->deltaPos.z;
    }

    MapObject_SetPos(taskEnv->playerObject, &newPos);

    taskEnv->movementCounter++;

    if (taskEnv->movementCounter < 64) {
        return 0;
    }

    GF_ASSERT(newPos.z == taskEnv->targetPosition.z);
    GF_ASSERT(newPos.y == taskEnv->targetPosition.y);

    MapObject_SetX(taskEnv->playerObject, taskEnv->targetX);
    MapObject_SetY(taskEnv->playerObject, taskEnv->targetY);
    MapObject_SetZ(taskEnv->playerObject, taskEnv->targetZ);
    MapObject_UpdateCoords(taskEnv->playerObject);

    ov6_02248608(taskEnv->unk_50);

    return 1;
}

extern const MapObjectAnimCmd Unk_ov5_021F9B9C[25];

extern const MapObjectAnimCmd Unk_ov5_021F9C00[26];

void ov5_021E0DD4(FieldTask *param0)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(param0);
    ov5_021E0DE0(fieldSystem);
}

void ov5_021E0DE0(FieldSystem *fieldSystem);

BOOL ov5_021E0E10(FieldTask *param0);

void ov5_021E0E94(PlayerAvatar *playerAvatar);

void ov5_021E0EEC(PlayerAvatar *playerAvatar);

SysTask *ov5_021E0F54(FieldSystem *fieldSystem, u32 param1);

void ov5_021E0FC0(SysTask *param0);

void ov5_021E0FF0(SysTask *param0, void *param1);

SysTask *ov5_021E1000(FieldSystem *fieldSystem);

void ov5_021E100C(SysTask *param0);

SysTask *FieldSystem_StartVsSeekerTask(FieldSystem *fieldSystem);

void FieldSystem_EndVsSeekerTask(SysTask *param0);

void MonRideTask_Init(FieldSystem *fieldSystem, Pokemon *partyMon, MonRideTask *monRideTask);

void NewMonRideCutIn(FieldSystem *fieldSystem, MonRideTask *monRideTask);

BOOL CheckMonRideCutInFinished(MonRideTask *monRideTask);

void PlayerAvatar_Redraw(PlayerAvatar *playerAvatar, int param1);

void ov5_021E10C0(void *param0, const Billboard *param1);

MapObject *ov5_021E10D4(PlayerAvatar *playerAvatar, int param1);

void *MonRideTaskEnv_New(int size);

void MonRideTaskEnv_Free(void *taskEnv);

Pokemon *GetPokemonByIndex(FieldSystem *fieldSystem, int partySlot);
