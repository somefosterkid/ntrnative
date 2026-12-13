#include "unk_020655F4.h"

#include <nitro.h>
#include <string.h>

#include "constants/map_object.h"
#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"

#include "overlay005/map_object_anim_cmd.h"
#include "overlay005/ov5_021F3E74.h"
#include "overlay005/ov5_021F5A10.h"

#include "heap.h"
#include "map_header_data.h"
#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"
#include "sound.h"
#include "sound_playback.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_02069BE0.h"
#include "unk_020EDBAC.h"

#include "res/sound/pl_sound_data.naix"

typedef struct MoveAnimData {
    int state;
    BOOL ended;
    int count;
    MapObject *mapObj;
    const MapObjectAnimCmd *animCmd;
} MoveAnimData;

typedef struct WalkMovementData {
    u16 unused;
    s16 duration;
    int dir;
    fx32 distance;
} WalkMovementData;

typedef struct WalkOnSpotMovementData {
    u16 unused;
    s16 duration;
} WalkOnSpotMovementData;

typedef struct JumpMovementData {
    fx32 distance;
    fx32 unk_04;
    u16 unk_08;
    u16 unk_0A;
    s8 dir;
    s8 duration;
    u8 unused;
    s8 unk_0F;
} JumpMovementData;

typedef struct DelayMovementData {
    int delay;
} DelayMovementData;

typedef struct WarpMovementData {
    fx32 y;
    fx32 dy;
} WarpMovementData;

typedef struct EmoteMovementData {
    int unk_00;
    OverworldAnimManager *unk_04;
} EmoteMovementData;

typedef struct WalkUnevenMovementData {
    s16 dir;
    u16 unused;
    s16 duration;
    s16 timer;
} WalkUnevenMovementData;

typedef struct UnkStruct_02066824 {
    int duration;
    VecFx32 unk_04;
} UnkStruct_02066824;

typedef struct UnkStruct_02066F88 {
    u8 unk_00;
    u8 unk_01;
    u8 unk_02;
    u8 unk_03;
    fx32 unk_04;
    fx32 unk_08;
    u16 unk_0C;
    u16 unk_0E;
} UnkStruct_02066F88;

typedef struct PokecenterNurseBowMovementData {
    int timer;
} PokecenterNurseBowMovementData;

typedef struct RevealTrainerMovementData {
    u32 jumpHeightIndex;
} RevealTrainerMovementData;

typedef struct PlayerGiveReceiveMovementData {
    u32 timer;
} PlayerGiveReceiveMovementData;

void MapObject_DoAnimation(SysTask *task, void *data);
BOOL MapObject_DoMovementActionStep(MapObject *mapObj, enum MovementAction movementAction, int movementStep);

extern const fx32 *sJumpHeightsTable[];
extern const fx32 sStepSizes_WalkEverSoSlightlyFast[7];
extern const fx32 sStepSizes_WalkSlightlyFast[6];
extern const fx32 sStepSizes_WalkSlightlyFaster[3];

BOOL LocalMapObj_IsAnimationSet(const MapObject *mapObj);

void LocalMapObj_SetAnimationCode(MapObject *mapObj, enum MovementAction movementAction);

void sub_02065668(MapObject *mapObj, enum MovementAction movementAction)
{
    MapObject_SetMovementAction(mapObj, movementAction);
    MapObject_SetMovementStep(mapObj, 0);
    MapObject_SetStatusFlagOff(mapObj, MAP_OBJ_STATUS_5);
}

BOOL LocalMapObj_CheckAnimationFinished(const MapObject *mapObj)
{
    if (!MapObject_CheckStatusFlag(mapObj, MAP_OBJ_STATUS_4)) {
        return TRUE;
    }

    if (!MapObject_CheckStatusFlag(mapObj, MAP_OBJ_STATUS_5)) {
        return FALSE;
    }

    return TRUE;
}

BOOL sub_020656AC(MapObject *mapObj)
{
    if (!MapObject_CheckStatusFlag(mapObj, MAP_OBJ_STATUS_4)) {
        return TRUE;
    }

    if (!MapObject_CheckStatusFlag(mapObj, MAP_OBJ_STATUS_5)) {
        return FALSE;
    }

    MapObject_SetStatusFlagOff(mapObj, MAP_OBJ_STATUS_4 | MAP_OBJ_STATUS_5);

    return TRUE;
}

void sub_020656DC(MapObject *mapObj)
{
    MapObject_SetStatusFlagOff(mapObj, MAP_OBJ_STATUS_4);
    MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_5);
    MapObject_SetMovementAction(mapObj, MOVEMENT_ACTION_NONE);
    MapObject_SetMovementStep(mapObj, 0);
}

SysTask *MapObject_StartAnimation(MapObject *mapObj, const MapObjectAnimCmd *animCmd)
{
    MoveAnimData *data = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(MoveAnimData));
    GF_ASSERT(data != NULL);
    memset(data, 0, sizeof(MoveAnimData));

    int priority = MapObjectMan_GetTaskBasePriority(MapObject_MapObjectManager(mapObj)) - 1;
    SysTask *task = SysTask_Start(MapObject_DoAnimation, data, priority);
    GF_ASSERT(task != NULL);

    data->mapObj = mapObj;
    data->animCmd = animCmd;

    return task;
}

BOOL MapObject_HasAnimationEnded(SysTask *task)
{
    MoveAnimData *data = SysTask_GetParam(task);
    return data->ended;
}

void MapObject_FinishAnimation(SysTask *task)
{
    MoveAnimData *data = SysTask_GetParam(task);

    GF_ASSERT(LocalMapObj_CheckAnimationFinished(data->mapObj) == TRUE);

    sub_020656AC(data->mapObj);
    Heap_FreeExplicit(HEAP_ID_FIELD1, data);
    SysTask_Done(task);
}

BOOL MovementAnimation_Init(MoveAnimData *data);
BOOL MovementAnimation_CheckSet(MoveAnimData *data);
BOOL MovementAnimation_Set(MoveAnimData *data);
BOOL MovementAnimation_CheckFinished(MoveAnimData *data);
BOOL MovementAnimation_Increment(MoveAnimData *data);
BOOL MovementAnimation_End(MoveAnimData *data);

enum {
    MOVEMENT_ANIM_STATE_INIT,
    MOVEMENT_ANIM_STATE_CHECK_SET,
    MOVEMENT_ANIM_STATE_SET,
    MOVEMENT_ANIM_STATE_CHECK_FINISHED,
    MOVEMENT_ANIM_STATE_INCREMENT,
    MOVEMENT_ANIM_STATE_END,
};

extern BOOL (*const sMovementAnimationFuncs[])(MoveAnimData *);

void MapObject_DoAnimation(SysTask *task, void *data)
{
    MoveAnimData *animData = data;
    while (sMovementAnimationFuncs[animData->state](animData) == TRUE) {}
}

BOOL MovementAnimation_Init(MoveAnimData *data)
{
    data->count = 0;
    data->state = MOVEMENT_ANIM_STATE_CHECK_SET;
    return TRUE;
}

BOOL MovementAnimation_CheckSet(MoveAnimData *data)
{
    if (LocalMapObj_IsAnimationSet(data->mapObj) == FALSE) {
        return FALSE;
    }

    data->state = MOVEMENT_ANIM_STATE_SET;
    return TRUE;
}

BOOL MovementAnimation_Set(MoveAnimData *data)
{
    LocalMapObj_SetAnimationCode(data->mapObj, data->animCmd->movementAction);

    data->state = MOVEMENT_ANIM_STATE_CHECK_FINISHED;
    return FALSE;
}

BOOL MovementAnimation_CheckFinished(MoveAnimData *data)
{
    if (LocalMapObj_CheckAnimationFinished(data->mapObj) == FALSE) {
        return FALSE;
    }

    data->state = MOVEMENT_ANIM_STATE_INCREMENT;
    return TRUE;
}

BOOL MovementAnimation_Increment(MoveAnimData *data)
{
    const MapObjectAnimCmd *animCmd = data->animCmd;
    data->count++;

    if (data->count < animCmd->count) {
        data->state = MOVEMENT_ANIM_STATE_CHECK_SET;
        return TRUE;
    }

    data->animCmd = ++animCmd;

    if (animCmd->movementAction != MOVEMENT_ACTION_END) {
        data->state = 0;
        return TRUE;
    }

    data->ended = TRUE;
    data->state = MOVEMENT_ANIM_STATE_END;
    return FALSE;
}

BOOL MovementAnimation_End(MoveAnimData *data)
{
    return FALSE;
}

enum MovementAction MovementAction_TurnActionTowardsDir(int targetDir, enum MovementAction movementAction)
{
    int dir;
    GF_ASSERT(targetDir < MAX_DIR);
    const int *const *movementActionCodes = gMovementActionCodes;

    while (*movementActionCodes) {
        dir = DIR_NORTH;
        const int *movementActions = *movementActionCodes;

        do {
            if (movementActions[dir] == movementAction) {
                return movementActions[targetDir];
            }

            dir++;
        } while (dir < MAX_DIR);

        movementActionCodes++;
    }

    GF_ASSERT(FALSE);
    return movementAction;
}

int MovementAction_GetDirFromAction(enum MovementAction movementAction)
{
    int dir;
    const int *const *movementActionCodes = gMovementActionCodes;

    while (*movementActionCodes) {
        dir = DIR_NORTH;
        const int *movementActions = *movementActionCodes;

        do {
            if (movementActions[dir] == movementAction) {
                return dir;
            }

            dir++;
        } while (dir < MAX_DIR);

        movementActionCodes++;
    }

    return DIR_NONE;
}

void MapObject_DoMovementAction(MapObject *mapObj)
{
    enum MovementAction movementAction, movementStep;

    do {
        movementAction = MapObject_GetMovementAction(mapObj);

        if (movementAction == MOVEMENT_ACTION_NONE) {
            break;
        }

        movementStep = MapObject_GetMovementStep(mapObj);
    } while (MapObject_DoMovementActionStep(mapObj, movementAction, movementStep));
}

BOOL sub_020658DC(MapObject *mapObj)
{
    MapObject_DoMovementAction(mapObj);

    if (!MapObject_CheckStatusFlag(mapObj, MAP_OBJ_STATUS_5)) {
        return FALSE;
    }

    MapObject_SetStatusFlagOff(mapObj, MAP_OBJ_STATUS_5);
    MapObject_SetMovementAction(mapObj, MOVEMENT_ACTION_NONE);
    MapObject_SetMovementStep(mapObj, 0);

    return TRUE;
}

BOOL MapObject_DoMovementActionStep(MapObject *mapObj, enum MovementAction movementAction, int movementStep)
{
    return gMovementActionFuncs[movementAction][movementStep](mapObj);
}

BOOL MovementAction_End(MapObject *mapObj)
{
    MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_5);
    return FALSE;
}

void MovementAction_InitFace(MapObject *mapObj, int dir)
{
    MapObject_TryFace(mapObj, dir);
    sub_02062A0C(mapObj, MAP_OBJ_UNK_A0_00);
    MapObject_UpdateCoords(mapObj);
    MapObject_AdvanceMovementStep(mapObj);
}

BOOL MovementAction_FaceNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitFace(mapObj, DIR_NORTH);
    return TRUE;
}

BOOL MovementAction_FaceSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitFace(mapObj, DIR_SOUTH);
    return TRUE;
}

BOOL MovementAction_FaceWest_Step0(MapObject *mapObj)
{
    MovementAction_InitFace(mapObj, DIR_WEST);
    return TRUE;
}

BOOL MovementAction_FaceEast_Step0(MapObject *mapObj)
{
    MovementAction_InitFace(mapObj, DIR_EAST);
    return TRUE;
}

void MovementAction_InitWalk(MapObject *mapObj, int dir, fx32 distance, s16 duration, u16 param4)
{
    WalkMovementData *data = MapObject_InitMovementData(mapObj, sizeof(WalkMovementData));

    data->unused = param4;
    data->duration = duration;
    data->dir = dir;
    data->distance = distance;

    MapObject_StepDir(mapObj, dir);
    MapObject_TryFaceAndTurn(mapObj, dir);
    sub_02062A0C(mapObj, param4);
    MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_START_MOVEMENT);
    MapObject_AdvanceMovementStep(mapObj);
}

BOOL MovementAction_Walk_Step1(MapObject *mapObj)
{
    WalkMovementData *data = MapObject_GetMovementData(mapObj);

    MapObject_MovePosInDir(mapObj, data->dir, data->distance);
    MapObject_RecalculateObjectHeight(mapObj);

    if (--(data->duration) > 0) {
        return FALSE;
    }

    MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_END_MOVEMENT | MAP_OBJ_STATUS_5);
    MapObject_UpdateCoords(mapObj);
    sub_02062B68(mapObj);
    sub_02062A0C(mapObj, MAP_OBJ_UNK_A0_00);
    MapObject_AdvanceMovementStep(mapObj);

    return TRUE;
}

BOOL MovementAction_WalkSlowerNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_NORTH, FX32_CONST(0.5), 32, MAP_OBJ_UNK_A0_01);
    return TRUE;
}

BOOL MovementAction_WalkSlowerSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_SOUTH, FX32_CONST(0.5), 32, MAP_OBJ_UNK_A0_01);
    return TRUE;
}

BOOL MovementAction_WalkSlowerWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_WEST, FX32_CONST(0.5), 32, MAP_OBJ_UNK_A0_01);
    return TRUE;
}

BOOL MovementAction_WalkSlowerEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_EAST, FX32_CONST(0.5), 32, MAP_OBJ_UNK_A0_01);
    return TRUE;
}

BOOL MovementAction_WalkSlowNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_NORTH, FX32_CONST(1), 16, MAP_OBJ_UNK_A0_02);
    return TRUE;
}

BOOL MovementAction_WalkSlowSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_SOUTH, FX32_CONST(1), 16, MAP_OBJ_UNK_A0_02);
    return TRUE;
}

BOOL MovementAction_WalkSlowWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_WEST, FX32_CONST(1), 16, MAP_OBJ_UNK_A0_02);
    return TRUE;
}

BOOL MovementAction_WalkSlowEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_EAST, FX32_CONST(1), 16, MAP_OBJ_UNK_A0_02);
    return TRUE;
}

BOOL MovementAction_WalkNormalNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_NORTH, FX32_CONST(2), 8, MAP_OBJ_UNK_A0_03);
    return TRUE;
}

BOOL MovementAction_WalkNormalSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_SOUTH, FX32_CONST(2), 8, MAP_OBJ_UNK_A0_03);
    return TRUE;
}

BOOL MovementAction_WalkNormalWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_WEST, FX32_CONST(2), 8, MAP_OBJ_UNK_A0_03);
    return TRUE;
}

BOOL MovementAction_WalkNormalEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_EAST, FX32_CONST(2), 8, MAP_OBJ_UNK_A0_03);
    return TRUE;
}

BOOL MovementAction_WalkFastNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_NORTH, FX32_CONST(4), 4, MAP_OBJ_UNK_A0_04);
    return TRUE;
}

BOOL MovementAction_WalkFastSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_SOUTH, FX32_CONST(4), 4, MAP_OBJ_UNK_A0_04);
    return TRUE;
}

BOOL MovementAction_WalkFastWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_WEST, FX32_CONST(4), 4, MAP_OBJ_UNK_A0_04);
    return TRUE;
}

BOOL MovementAction_WalkFastEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_EAST, FX32_CONST(4), 4, MAP_OBJ_UNK_A0_04);
    return TRUE;
}

BOOL MovementAction_WalkFasterNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_NORTH, FX32_CONST(8), 2, MAP_OBJ_UNK_A0_05);
    return TRUE;
}

BOOL MovementAction_WalkFasterSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_SOUTH, FX32_CONST(8), 2, MAP_OBJ_UNK_A0_05);
    return TRUE;
}

BOOL MovementAction_WalkFasterWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_WEST, FX32_CONST(8), 2, MAP_OBJ_UNK_A0_05);
    return TRUE;
}

BOOL MovementAction_WalkFasterEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_EAST, FX32_CONST(8), 2, MAP_OBJ_UNK_A0_05);
    return TRUE;
}

BOOL MovementAction_WalkFastestNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_NORTH, FX32_CONST(16), 1, MAP_OBJ_UNK_A0_00);
    return TRUE;
}

BOOL MovementAction_WalkFastestSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_SOUTH, FX32_CONST(16), 1, MAP_OBJ_UNK_A0_00);
    return TRUE;
}

BOOL MovementAction_WalkFastestWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_WEST, FX32_CONST(16), 1, MAP_OBJ_UNK_A0_00);
    return TRUE;
}

BOOL MovementAction_WalkFastestEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_EAST, FX32_CONST(16), 1, MAP_OBJ_UNK_A0_00);
    return TRUE;
}

BOOL MovementAction_RunNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_NORTH, FX32_CONST(4), 4, MAP_OBJ_UNK_A0_09);
    return TRUE;
}

BOOL MovementAction_RunSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_SOUTH, FX32_CONST(4), 4, MAP_OBJ_UNK_A0_09);
    return TRUE;
}

BOOL MovementAction_RunWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_WEST, FX32_CONST(4), 4, MAP_OBJ_UNK_A0_09);
    return TRUE;
}

BOOL MovementAction_RunEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalk(mapObj, DIR_EAST, FX32_CONST(4), 4, MAP_OBJ_UNK_A0_09);
    return TRUE;
}

void MovementAction_InitWalkOnSpot(MapObject *mapObj, int dir, s16 duration, u16 param3)
{
    // the extra 8 bytes are needed only for matching
    WalkOnSpotMovementData *data = MapObject_InitMovementData(mapObj, sizeof(WalkOnSpotMovementData) + 8);

    data->unused = param3;
    data->duration = duration + 1;

    MapObject_TryFace(mapObj, dir);
    sub_02062A0C(mapObj, param3);
    MapObject_UpdateCoords(mapObj);
    MapObject_AdvanceMovementStep(mapObj);
}

BOOL MovementAction_WalkOnSpot_Step1(MapObject *mapObj)
{
    WalkOnSpotMovementData *data = MapObject_GetMovementData(mapObj);

    if (--(data->duration) > 0) {
        return FALSE;
    }

    MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_5);
    sub_02062A0C(mapObj, MAP_OBJ_UNK_A0_00);
    MapObject_AdvanceMovementStep(mapObj);

    return TRUE;
}

BOOL MovementAction_WalkOnSpotSlowerNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_NORTH, 32, MAP_OBJ_UNK_A0_01);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotSlowerSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_SOUTH, 32, MAP_OBJ_UNK_A0_01);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotSlowerWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_WEST, 32, MAP_OBJ_UNK_A0_01);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotSlowerEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_EAST, 32, MAP_OBJ_UNK_A0_01);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotSlowNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_NORTH, 16, MAP_OBJ_UNK_A0_02);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotSlowSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_SOUTH, 16, MAP_OBJ_UNK_A0_02);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotSlowWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_WEST, 16, MAP_OBJ_UNK_A0_02);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotSlowEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_EAST, 16, MAP_OBJ_UNK_A0_02);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotNormalNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_NORTH, 8, MAP_OBJ_UNK_A0_03);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotNormalSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_SOUTH, 8, MAP_OBJ_UNK_A0_03);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotNormalWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_WEST, 8, MAP_OBJ_UNK_A0_03);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotNormalEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_EAST, 8, MAP_OBJ_UNK_A0_03);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotFastNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_NORTH, 4, MAP_OBJ_UNK_A0_04);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotFastSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_SOUTH, 4, MAP_OBJ_UNK_A0_04);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotFastWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_WEST, 4, MAP_OBJ_UNK_A0_04);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotFastEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_EAST, 4, MAP_OBJ_UNK_A0_04);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotFasterNorth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_NORTH, 2, MAP_OBJ_UNK_A0_05);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotFasterSouth_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_SOUTH, 2, MAP_OBJ_UNK_A0_05);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotFasterWest_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_WEST, 2, MAP_OBJ_UNK_A0_05);
    return TRUE;
}

BOOL MovementAction_WalkOnSpotFasterEast_Step0(MapObject *mapObj)
{
    MovementAction_InitWalkOnSpot(mapObj, DIR_EAST, 2, MAP_OBJ_UNK_A0_05);
    return TRUE;
}

void MovementAction_InitJumpCustomSound(MapObject *mapObj, int dir, fx32 distance, s16 duration, u16 param4, s16 param5, u16 param6, u32 seqID);

void MovementAction_InitJump(MapObject *mapObj, int dir, fx32 distance, s16 duration, u16 param4, s16 param5, u16 param6);

BOOL MovementAction_Jump_Step1(MapObject *mapObj);

enum {
    JUMP_HEIGHT_HIGH,
    JUMP_HEIGHT_LOW,
    JUMP_HEIGHT_NORMAL, // unused
};

BOOL MovementAction_JumpOnSpotSlowNorth_Step0(MapObject *mapObj);

BOOL MovementAction_JumpOnSpotSlowSouth_Step0(MapObject *mapObj);

BOOL MovementAction_JumpOnSpotSlowWest_Step0(MapObject *mapObj);

BOOL MovementAction_JumpOnSpotSlowEast_Step0(MapObject *mapObj);

BOOL MovementAction_JumpOnSpotFastNorth_Step0(MapObject *mapObj);

BOOL MovementAction_JumpOnSpotFastSouth_Step0(MapObject *mapObj);

BOOL MovementAction_JumpOnSpotFastWest_Step0(MapObject *mapObj);

BOOL MovementAction_JumpOnSpotFastEast_Step0(MapObject *mapObj);

BOOL MovementAction_JumpNearFastNorth_Step0(MapObject *mapObj);

BOOL MovementAction_JumpNearFastSouth_Step0(MapObject *mapObj);

BOOL MovementAction_JumpNearFastWest_Step0(MapObject *mapObj);

BOOL MovementAction_JumpNearFastEast_Step0(MapObject *mapObj);

BOOL MovementAction_JumpFarNorth_Step0(MapObject *mapObj);

BOOL MovementAction_JumpFarSouth_Step0(MapObject *mapObj);

BOOL MovementAction_JumpFarWest_Step0(MapObject *mapObj);

BOOL MovementAction_JumpFarEast_Step0(MapObject *mapObj);

BOOL MovementAction_JumpNearSlowWest_Step0(MapObject *mapObj);

BOOL MovementAction_JumpNearSlowEast_Step0(MapObject *mapObj);

BOOL MovementAction_JumpFartherWest_Step0(MapObject *mapObj);

BOOL MovementAction_JumpFartherEast_Step0(MapObject *mapObj);

BOOL MovementAction_JumpDistortionWorldNorth_Step0(MapObject *mapObj);

BOOL MovementAction_JumpDistortionWorldSouth_Step0(MapObject *mapObj);

BOOL MovementAction_JumpDistortionWorldWest_Step0(MapObject *mapObj);

BOOL MovementAction_JumpDistortionWorldEast_Step0(MapObject *mapObj);

void MovementAction_InitDelay(MapObject *mapObj, int delay);

BOOL MovementAction_Delay_Step1(MapObject *mapObj);

BOOL MovementAction_Delay1_Step0(MapObject *mapObj);

BOOL MovementAction_Delay2_Step0(MapObject *mapObj);

BOOL MovementAction_Delay4_Step0(MapObject *mapObj);

BOOL MovementAction_Delay8_Step0(MapObject *mapObj);

BOOL MovementAction_Delay15_Step0(MapObject *mapObj);

BOOL MovementAction_Delay16_Step0(MapObject *mapObj);

BOOL MovementAction_Delay32_Step0(MapObject *mapObj);

BOOL MovementAction_WarpOut_Step0(MapObject *mapObj);

BOOL MovementAction_WarpOut_Step1(MapObject *mapObj);

BOOL MovementAction_WarpIn_Step0(MapObject *mapObj);

BOOL MovementAction_WarpIn_Step1(MapObject *mapObj);

BOOL MovementAction_SetInvisible_Step0(MapObject *mapObj);

BOOL MovementAction_SetVisible_Step0(MapObject *mapObj);

BOOL MovementAction_LockDir_Step0(MapObject *mapObj);

BOOL MovementAction_UnlockDir_Step0(MapObject *mapObj);

BOOL MovementAction_PauseAnimation_Step0(MapObject *mapObj);

BOOL MovementAction_ResumeAnimation_Step0(MapObject *mapObj);

void sub_020664A0(MapObject *mapObj, int param1, int param2);

BOOL MovementAction_Emote_Step1(MapObject *mapObj);

BOOL MovementAction_EmoteExclamationMark_Step0(MapObject *mapObj);

BOOL MovementAction_EmoteDoubleExclamationMark_Step0(MapObject *mapObj);

BOOL MovementAction_153_Step0(MapObject *mapObj);

void MovementAction_InitWalkUneven(MapObject *mapObj, int dir, s16 duration, u16 param3);

BOOL MovementAction_WalkUneven(MapObject *mapObj, const fx32 *stepSizes);

BOOL MovementAction_WalkSlightlyFastNorth_Step0(MapObject *mapObj);

BOOL MovementAction_WalkSlightlyFastSouth_Step0(MapObject *mapObj);

BOOL MovementAction_WalkSlightlyFastWest_Step0(MapObject *mapObj);

BOOL MovementAction_WalkSlightlyFastEast_Step0(MapObject *mapObj);

BOOL MovementAction_WalkSlightlyFast_Step1(MapObject *mapObj);

BOOL MovementAction_WalkSlightlyFasterNorth_Step0(MapObject *mapObj);

BOOL MovementAction_WalkSlightlyFasterSouth_Step0(MapObject *mapObj);

BOOL MovementAction_WalkSlightlyFasterWest_Step0(MapObject *mapObj);

BOOL MovementAction_WalkSlightlyFasterEast_Step0(MapObject *mapObj);

BOOL MovementAction_WalkSlightlyFaster_Step1(MapObject *mapObj);

BOOL MovementAction_WalkEverSoSlightlyFastNorth_Step0(MapObject *mapObj);

BOOL MovementAction_WalkEverSoSlightlyFastSouth_Step0(MapObject *mapObj);

BOOL MovementAction_WalkEverSoSlightlyFastWest_Step0(MapObject *mapObj);

BOOL MovementAction_WalkEverSoSlightlyFastEast_Step0(MapObject *mapObj);

BOOL MovementAction_WalkEverSoSlightlyFast_Step1(MapObject *mapObj);

BOOL MovementAction_PokecenterNurseBow_Step0(MapObject *mapObj);

BOOL MovementAction_PokecenterNurseBow_Step1(MapObject *mapObj);

BOOL MovementAction_RevealTrainer_Step0(MapObject *mapObj);

BOOL MovementAction_RevealTrainer_Step1(MapObject *mapObj);

BOOL MovementAction_PlayerGive_Step0(MapObject *mapObj);

BOOL MovementAction_PlayerReceive_Step0(MapObject *mapObj);

BOOL MovementAction_PlayerGiveReceive_Step1(MapObject *mapObj);

void sub_02066824(MapObject *mapObj, const VecFx32 *param1, int param2, int param3, int param4, u8 param5);

BOOL sub_020668EC(MapObject *mapObj);

BOOL sub_02066934(MapObject *mapObj);

BOOL sub_02066968(MapObject *mapObj);

BOOL sub_02066998(MapObject *mapObj);

BOOL sub_020669CC(MapObject *mapObj);

BOOL sub_020669FC(MapObject *mapObj);

BOOL sub_02066A2C(MapObject *mapObj);

BOOL sub_02066A60(MapObject *mapObj);

BOOL sub_02066A94(MapObject *mapObj);

BOOL sub_02066AC8(MapObject *mapObj);

BOOL sub_02066AFC(MapObject *mapObj);

BOOL sub_02066B30(MapObject *mapObj);

BOOL sub_02066B60(MapObject *mapObj);

BOOL sub_02066B90(MapObject *mapObj);

BOOL sub_02066BC0(MapObject *mapObj);

BOOL sub_02066BF0(MapObject *mapObj);

BOOL sub_02066C20(MapObject *mapObj);

BOOL sub_02066C50(MapObject *mapObj);

BOOL sub_02066C84(MapObject *mapObj);

BOOL sub_02066CB8(MapObject *mapObj);

BOOL sub_02066CE8(MapObject *mapObj);

BOOL sub_02066D18(MapObject *mapObj);

BOOL sub_02066D4C(MapObject *mapObj);

BOOL sub_02066D80(MapObject *mapObj);

BOOL sub_02066DB4(MapObject *mapObj);

BOOL sub_02066DE8(MapObject *mapObj);

BOOL sub_02066E1C(MapObject *mapObj);

BOOL sub_02066E50(MapObject *mapObj);

BOOL sub_02066E84(MapObject *mapObj);

BOOL sub_02066EB8(MapObject *mapObj);

BOOL sub_02066EEC(MapObject *mapObj);

BOOL sub_02066F20(MapObject *mapObj);

BOOL sub_02066F54(MapObject *mapObj);

void sub_02066F88(MapObject *mapObj, fx32 distance, int facingDir, int movingDir, u8 duration, u8 param5, u8 param6, u8 param7, u8 param8);

BOOL sub_02067068(MapObject *mapObj);

BOOL sub_020671F0(MapObject *mapObj);

BOOL sub_02067214(MapObject *mapObj);

BOOL sub_0206723C(MapObject *mapObj);

BOOL sub_02067260(MapObject *mapObj);

BOOL sub_02067288(MapObject *mapObj);

BOOL sub_020672AC(MapObject *mapObj);

BOOL sub_020672D4(MapObject *mapObj);

BOOL sub_020672FC(MapObject *mapObj);

BOOL sub_02067320(MapObject *mapObj);

BOOL sub_02067344(MapObject *mapObj);

BOOL sub_0206736C(MapObject *mapObj);

BOOL sub_02067394(MapObject *mapObj);

extern BOOL (*const gMovementActionFuncs_FaceNorth[2])(MapObject *);

extern BOOL (*const gMovementActionFuncs_FaceSouth[2])(MapObject *);

extern BOOL (*const gMovementActionFuncs_FaceWest[2])(MapObject *);

extern BOOL (*const gMovementActionFuncs_FaceEast[2])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlowerNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlowerSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlowerWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlowerEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlowNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlowSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlowWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlowEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkNormalNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkNormalSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkNormalWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkNormalEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFastNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFastSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFastWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFastEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFasterNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFasterSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFasterWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFasterEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFastestNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFastestSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFastestWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkFastestEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotSlowerNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotSlowerSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotSlowerWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotSlowerEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotSlowNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotSlowSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotSlowWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotSlowEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotNormalNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotNormalSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotNormalWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotNormalEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotFastNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotFastSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotFastWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotFastEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotFasterNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotFasterSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotFasterWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkOnSpotFasterEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpOnSpotSlowNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpOnSpotSlowSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpOnSpotSlowWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpOnSpotSlowEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpOnSpotFastNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpOnSpotFastSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpOnSpotFastWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpOnSpotFastEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpNearFastNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpNearFastSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpNearFastWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpNearFastEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpFarNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpFarSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpFarWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpFarEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpNearSlowWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpNearSlowEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpFartherWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpFartherEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_Delay1[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_Delay2[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_Delay4[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_Delay8[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_Delay15[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_Delay16[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_Delay32[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WarpOut[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WarpIn[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_SetInvisible[2])(MapObject *);

extern BOOL (*const gMovementActionFuncs_SetVisible[2])(MapObject *);

extern BOOL (*const gMovementActionFuncs_LockDir[2])(MapObject *);

extern BOOL (*const gMovementActionFuncs_UnlockDir[2])(MapObject *);

extern BOOL (*const gMovementActionFuncs_PauseAnimation[2])(MapObject *);

extern BOOL (*const gMovementActionFuncs_ResumeAnimation[2])(MapObject *);

extern BOOL (*const gMovementActionFuncs_EmoteExclamationMark[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_EmoteDoubleExclamationMark[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlightlyFastNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlightlyFastSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlightlyFastWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlightlyFastEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlightlyFasterNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlightlyFasterSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlightlyFasterWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkSlightlyFasterEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_RunNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_RunSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_RunWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_RunEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkEverSoSlightlyFastNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkEverSoSlightlyFastSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkEverSoSlightlyFastWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_WalkEverSoSlightlyFastEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_PokecenterNurseBow[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_RevealTrainer[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_PlayerGive[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_PlayerReceive[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_105[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_106[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_107[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_108[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_109[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_110[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_111[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_112[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_113[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_114[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_115[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_116[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_145[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_146[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_147[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_148[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_149[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_150[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_151[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_152[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpDistortionWorldNorth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpDistortionWorldSouth[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpDistortionWorldWest[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_JumpDistortionWorldEast[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_121[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_122[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_123[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_124[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_125[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_126[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_127[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_128[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_129[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_130[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_131[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_132[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_133[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_134[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_135[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_136[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_137[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_138[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_139[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_140[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_141[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_142[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_143[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_144[3])(MapObject *);

extern BOOL (*const gMovementActionFuncs_153[3])(MapObject *);

extern const fx32 sJumpHeights_High[16];

extern const fx32 sJumpHeights_Low[16];

extern const fx32 sJumpHeights_Normal[16];

extern const fx32 *sJumpHeightsTable[];

extern const fx32 sStepSizes_WalkEverSoSlightlyFast[7];

extern const fx32 sStepSizes_WalkSlightlyFast[6];

extern const fx32 sStepSizes_WalkSlightlyFaster[3];
