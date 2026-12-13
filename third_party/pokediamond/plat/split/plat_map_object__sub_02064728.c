#include "map_object.h"

#include <nitro.h>
#include <string.h>

#include "generated/movement_types.h"
#include "generated/object_events_gfx.h"

#include "struct_decls/struct_02061830_sub1_decl.h"
#include "struct_defs/struct_020EDF0C.h"

#include "field/field_system.h"
#include "functypes/funcptr_020EDF0C.h"
#include "functypes/funcptr_020EDF0C_1.h"
#include "functypes/funcptr_020EDF0C_2.h"
#include "overlay005/object_event_gfx_data.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021ECE40.h"
#include "overlay005/struct_ov5_021ED0A4.h"

#include "berry_patch_graphics.h"
#include "heap.h"
#include "map_header_data.h"
#include "map_object_move.h"
#include "narc.h"
#include "script_manager.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "unk_020655F4.h"
#include "unk_020EDBAC.h"

typedef struct MapObjectManager {
    u32 status;
    int maxObjects;
    int objectCnt;
    int taskBasePriority;
    int unk_10;
    NARC *narc;
    UnkStruct_ov5_021ED0A4 unk_18;
    UnkStruct_02061830_sub1 *unk_120;
    MapObject *mapObj;
    FieldSystem *fieldSystem;
} MapObjectManager;

typedef struct MapObject {
    u32 status;
    u32 unk_04;
    u32 localID;
    enum MapHeaderID mapHeaderID;
    u32 graphicsID;
    u32 movementType;
    u32 trainerType;
    u32 flag;
    u32 script;
    int initialDir;
    int facingDir;
    int movingDir;
    int prevFacingDir;
    int prevMovingDir;
    int data[3];
    int movementRangeX;
    int movementRangeZ;
    int xInitial;
    int yInitial;
    int zInitial;
    int xPrev;
    int yPrev;
    int zPrev;
    int x;
    int y;
    int z;
    VecFx32 pos;
    VecFx32 spriteJumpOffset;
    VecFx32 spritePosOffset;
    VecFx32 spriteTerrainOffset;
    u32 unk_A0;
    enum MovementAction movementAction;
    int movementStep;
    u16 currTileBehavior;
    u16 prevTileBehavior;
    SysTask *task;
    const MapObjectManager *mapObjMan;
    UnkFuncPtr_020EDF0C unk_B8;
    UnkFuncPtr_020EDF0C_1 unk_BC;
    UnkFuncPtr_020EDF0C_2 unk_C0;
    UnkFuncPtr_ov5_021FB0F0 unk_C4;
    UnkFuncPtr_ov5_021FB0F0_1 unk_C8;
    UnkFuncPtr_ov5_021FB0F0_2 unk_CC;
    UnkFuncPtr_ov5_021FB0F0_3 unk_D0;
    UnkFuncPtr_ov5_021FB0F0_4 unk_D4;
    u8 unk_D8[16];
    u8 unk_E8[16];
    u8 movementData[16];
    u8 unk_108[32];
} MapObject;

typedef struct {
    int unk_00;
    int unk_04;
    int unk_08;
    const MapObjectManager *mapObjMan;
    ObjectEvent *objectEvent;
} UnkStruct_020620C4;

static MapObjectManager *MapObjectMan_Alloc(int param0);
static void MapObject_Save(FieldSystem *fieldSystem, MapObject *mapObj, MapObjectSave *mapObjSave);
static void MapObject_LoadSave(MapObject *mapObj, MapObjectSave *mapObjSave);
static void sub_02061FA8(const MapObjectManager *mapObjMan, MapObject *mapObj);
static void sub_02061FF0(MapObject *mapObj);
static void sub_02062010(MapObject *mapObj);
static void sub_020620C4(UnkStruct_020620C4 *param0);
static MapObject *sub_02062120(const MapObjectManager *mapObjMan);
static MapObject *sub_02062154(const MapObjectManager *mapObjMan, int param1, int param2);
static void MapObjectMan_AddMoveTask(const MapObjectManager *mapObjMan, MapObject *mapObj);
static void sub_020621E8(MapObject *mapObj, const ObjectEvent *objectEvent, FieldSystem *fieldSystem);
static void sub_020622B8(MapObject *mapObj, const ObjectEvent *objectEvent);
static void sub_0206234C(MapObject *mapObj, const MapObjectManager *mapObjMan);
static void sub_0206239C(MapObject *mapObj);
static void sub_020623D4(MapObject *mapObj);
static void sub_0206243C(MapObject *mapObj);
static int sub_0206244C(const MapObject *mapObj, int param1, int objEventCount, const ObjectEvent *objectEvent);
static MapObject *sub_020624CC(const MapObjectManager *mapObjMan, int localID, int flag);
static void sub_02062604(MapObject *mapObj);
static void sub_02062618(MapObject *mapObj);
static void sub_02062628(MapObject *mapObj);
static int MapObject_GetFieldSystemGraphicsID(FieldSystem *fieldSystem, int param1);
static void sub_02062648(MapObject *mapObj);
static void sub_02062660(MapObject *mapObj);
static void sub_02062670(MapObject *mapObj);
static void sub_020626D0(MapObject *mapObj, const ObjectEvent *objectEvent, enum MapHeaderID mapHeaderID);
static void sub_02062714(MapObject *mapObj, enum MapHeaderID mapHeaderID, const ObjectEvent *objectEvent);
static void MapObjectTask_Move(SysTask *task, void *param1);
static void MapObjectTask_Draw(MapObject *mapObj);
static MapObjectManager *MapObjectMan_Deconst(const MapObjectManager *mapObjMan);
static void MapObjectMan_IncObjectCount(MapObjectManager *mapObjMan);
static void MapObjectMan_DecObjectCount(MapObjectManager *mapObjMan);
static MapObject *MapObjectMan_GetMapObjectStatic(const MapObjectManager *mapObjMan);
static MapObjectManager *sub_02062A48(const MapObject *mapObj);
static const ObjectEvent *sub_020631A4(int param0, int param1, const ObjectEvent *objectEvent);
static int ObjectEvent_HasNoScript(const ObjectEvent *objectEvent);
static int ObjectEvent_GetHiddenFlagNoScript(const ObjectEvent *objectEvent);

static const UnkStruct_020EDF0C *sub_0206320C(u32 param0);
static UnkFuncPtr_020EDF0C sub_02063224(const UnkStruct_020EDF0C *param0);
static UnkFuncPtr_020EDF0C_1 sub_02063228(const UnkStruct_020EDF0C *param0);
static UnkFuncPtr_020EDF0C_2 sub_0206322C(const UnkStruct_020EDF0C *param0);
static UnkFuncPtr_ov5_021FB0F0_3 sub_0206323C(const UnkStruct_ov5_021FB0F0 *param0);
static UnkFuncPtr_ov5_021FB0F0_4 sub_02063240(const UnkStruct_ov5_021FB0F0 *param0);

static UnkFuncPtr_ov5_021FB0F0 sub_02063230(const UnkStruct_ov5_021FB0F0 *param0);
static UnkFuncPtr_ov5_021FB0F0_1 sub_02063234(const UnkStruct_ov5_021FB0F0 *param0);
static UnkFuncPtr_ov5_021FB0F0_2 RankingsMachine_PrepareForDeletingRecord(const UnkStruct_ov5_021FB0F0 *param0);
static const UnkStruct_ov5_021FB0F0 *sub_02063244(u32 param0);

MapObjectManager *MapObjectMan_New(FieldSystem *fieldSystem, int maxObjs, int taskBasePriority);

void MapObjectMan_Delete(MapObjectManager *mapObjMan);

void sub_0206184C(MapObjectManager *mapObjMan, enum MapHeaderID oldMapHeaderID, enum MapHeaderID newMapHeaderID, int objEventCount, const ObjectEvent *objectEvent);

MapObjectManager *MapObjectMan_Alloc(int maxObjs);

MapObject *MapObjectMan_AddMapObjectFromHeader(const MapObjectManager *mapObjMan, const ObjectEvent *objectEvent, enum MapHeaderID mapHeaderID);

MapObject *MapObjectMan_AddMapObject(const MapObjectManager *mapObjMan, int x, int z, int initialDir, int graphicsID, int movementType, enum MapHeaderID mapHeaderID);

MapObject *MapObjectMan_AddMapObjectFromLocalID(const MapObjectManager *mapObjMan, int localID, int objEventCount, enum MapHeaderID mapHeaderID, const ObjectEvent *objectEvent);

void sub_02061AB4(MapObject *mapObj, int graphicsID);

void sub_02061AD4(MapObject *mapObj, int param1);

void MapObject_Delete(MapObject *mapObj);

void MapObject_SetFlagAndDeleteObject(MapObject *mapObj);

void sub_02061B48(MapObject *mapObj);

void MapObjectMan_DeleteAll(MapObjectManager *mapObjMan);

void sub_02061BF0(MapObjectManager *mapObjMan);

void sub_02061C48(MapObjectManager *mapObjMan);

void MapObjectMan_SaveAll(FieldSystem *fieldSystem, const MapObjectManager *mapObjMan, MapObjectSave *mapObjSave, int param3);

void MapObjectMan_LoadAllObjects(const MapObjectManager *mapObjMan, MapObjectSave *mapObjSave, int size);

void MapObject_Save(FieldSystem *fieldSystem, MapObject *mapObj, MapObjectSave *mapObjSave);

void MapObject_LoadSave(MapObject *mapObj, MapObjectSave *mapObjSave);

void sub_02061FA8(const MapObjectManager *mapObjMan, MapObject *mapObj);

void sub_02061FF0(MapObject *mapObj);

void sub_02062010(MapObject *mapObj);

void sub_02062068(const MapObjectManager *mapObjMan, enum MapHeaderID mapHeaderID, u32 numObjectEvents, const ObjectEvent *objectEvent);

void sub_020620C4(UnkStruct_020620C4 *param0);

MapObject *sub_02062120(const MapObjectManager *mapObjMan);

MapObject *sub_02062154(const MapObjectManager *mapObjMan, int param1, int param2);

void MapObjectMan_AddMoveTask(const MapObjectManager *mapObjMan, MapObject *mapObj);

void sub_020621E8(MapObject *mapObj, const ObjectEvent *objectEvent, FieldSystem *fieldSystem);

void sub_020622B8(MapObject *mapObj, const ObjectEvent *objectEvent);

void sub_0206234C(MapObject *mapObj, const MapObjectManager *mapObjMan);

void sub_0206239C(MapObject *mapObj);

void sub_020623D4(MapObject *mapObj);

void sub_0206243C(MapObject *mapObj);

int sub_0206244C(const MapObject *mapObj, int param1, int objEventCount, const ObjectEvent *objectEvent);

MapObject *sub_020624CC(const MapObjectManager *mapObjMan, int localID, int flag);

MapObject *MapObjMan_LocalMapObjByIndex(const MapObjectManager *mapObjMan, int index);

MapObject *MapObjMan_GetLocalMapObjByMovementType(const MapObjectManager *mapObjMan, int movementType);

BOOL MapObjectMan_FindObjectWithStatus(const MapObjectManager *mapObjMan, MapObject **mapObj, int *startIdx, u32 status);

void sub_02062604(MapObject *mapObj);

void sub_02062618(MapObject *mapObj);

void sub_02062628(MapObject *mapObj);

int MapObject_GetFieldSystemGraphicsID(FieldSystem *fieldSystem, int graphicsID);

void sub_02062648(MapObject *mapObj);

void sub_02062660(MapObject *mapObj);

void sub_02062670(MapObject *mapObj);

int MapObject_HasNoScript(const MapObject *mapObj);

void sub_020626D0(MapObject *mapObj, const ObjectEvent *objectEvent, enum MapHeaderID mapHeaderID);

void sub_02062714(MapObject *mapObj, enum MapHeaderID mapHeaderID, const ObjectEvent *objectEvent);

int MapObject_CalculateTaskPriority(const MapObject *mapObj, int priority);

int sub_02062764(const MapObject *mapObj, int param1, enum MapHeaderID param2);

int sub_020627B4(const MapObject *mapObj, int param1, int param2, enum MapHeaderID param3);

void MapObjectTask_Move(SysTask *task, void *_mapObject);

void MapObjectTask_Draw(MapObject *mapObj);

MapObjectManager *MapObjectMan_Deconst(const MapObjectManager *mapObjMan);

void MapObjectMan_SetMaxObjects(MapObjectManager *mapObjMan, int maxObjs);

int MapObjectMan_GetMaxObjects(const MapObjectManager *mapObjMan);

void MapObjectMan_IncObjectCount(MapObjectManager *mapObjMan);

void MapObjectMan_DecObjectCount(MapObjectManager *mapObjMan);

void MapObjectMan_SetStatusFlagOn(MapObjectManager *mapObjMan, u32 flag);

void MapObjectMan_SetStatusFlagOff(MapObjectManager *mapObjMan, u32 flag);

u32 MapObjectMan_CheckStatus(const MapObjectManager *mapObjMan, u32 flag);

void MapObjectMan_SetTaskBasePriority(MapObjectManager *mapObjMan, int basePriority);

int MapObjectMan_GetTaskBasePriority(const MapObjectManager *mapObjMan);

UnkStruct_ov5_021ED0A4 *sub_0206285C(const MapObjectManager *mapObjMan);

void MapObjectMan_SetMapObject(MapObjectManager *mapObjMan, MapObject *mapObj);

const MapObject *MapObjectMan_GetMapObjectConst(const MapObjectManager *mapObjMan);

MapObject *MapObjectMan_GetMapObjectStatic(const MapObjectManager *mapObjMan);

MapObject *MapObjectMan_GetMapObject(const MapObjectManager *mapObjMan);

void sub_02062880(const MapObject **mapObj);

void MapObjectMan_SetFieldSystem(MapObjectManager *mapObjMan, FieldSystem *fieldSystem);

FieldSystem *MapObjectMan_FieldSystem(const MapObjectManager *mapObjMan);

void MapObjectMan_SetNARC(MapObjectManager *mapObjMan, NARC *narc);

NARC *MapObjectMan_GetNARC(const MapObjectManager *mapObjMan);

void MapObject_SetStatus(MapObject *mapObj, u32 status);

u32 MapObject_GetStatus(const MapObject *mapObj);

void MapObject_SetStatusFlagOn(MapObject *mapObj, u32 flag);

void MapObject_SetStatusFlagOff(MapObject *mapObj, u32 flag);

u32 MapObject_CheckStatus(const MapObject *mapObj, u32 flag);

BOOL MapObject_CheckStatusFlag(const MapObject *mapObj, u32 flag);

void sub_020628E8(MapObject *mapObj, u32 param1);

u32 sub_020628EC(const MapObject *mapObj);

void sub_020628F0(MapObject *mapObj, u32 param1);

void sub_020628F8(MapObject *mapObj, u32 param1);

u32 sub_02062904(const MapObject *mapObj, u32 param1);

void MapObject_SetLocalID(MapObject *mapObj, u32 localID);

u32 MapObject_GetLocalID(const MapObject *mapObj);

void MapObject_SetMapHeaderID(MapObject *mapObj, enum MapHeaderID mapHeaderID);

enum MapHeaderID MapObject_GetMapHeaderID(const MapObject *mapObj);

void MapObject_SetGraphicsID(MapObject *mapObj, u32 graphicsID);

u32 MapObject_GetGraphicsID(const MapObject *mapObj);

u32 MapObject_GetEffectiveGraphicsID(const MapObject *mapObj);

void MapObject_SetMovementType(MapObject *mapObj, u32 movementType);

u32 MapObject_GetMovementType(const MapObject *mapObj);

void MapObject_SetTrainerType(MapObject *mapObj, u32 trainerType);

u32 MapObject_GetTrainerType(const MapObject *mapObj);

void MapObject_SetFlag(MapObject *mapObj, u32 flag);

u32 MapObject_GetFlag(const MapObject *mapObj);

void MapObject_SetScript(MapObject *mapObj, u32 script);

u32 MapObject_GetScript(const MapObject *mapObj);

void MapObject_SetInitialDir(MapObject *mapObj, int initialDir);

u32 MapObject_GetInitialDir(const MapObject *mapObj);

void MapObject_Face(MapObject *mapObj, int dir);

void MapObject_TryFace(MapObject *mapObj, int dir);

int MapObject_GetFacingDir(const MapObject *mapObj);

int MapObject_GetPrevFacingDir(const MapObject *mapObj);

void MapObject_Turn(MapObject *mapObj, int dir);

int MapObject_GetMovingDir(const MapObject *mapObj);

void MapObject_TryFaceAndTurn(MapObject *mapObj, int dir);

void MapObject_SetDataAt(MapObject *mapObj, int value, int index);

int MapObject_GetDataAt(const MapObject *mapObj, int index);

void MapObject_SetMovementRangeX(MapObject *mapObj, int movementRangeX);

int MapObject_GetMovementRangeX(const MapObject *mapObj);

void MapObject_SetMovementRangeZ(MapObject *mapObj, int movementRangeZ);

int MapObject_GetMovementRangeZ(const MapObject *mapObj);

void sub_02062A0C(MapObject *mapObj, u32 param1);

u32 sub_02062A14(const MapObject *mapObj);

void sub_02062A1C(MapObject *mapObj, SysTask *task);

SysTask *sub_02062A24(const MapObject *mapObj);

void sub_02062A2C(const MapObject *mapObj);

void MapObject_SetMapObjectManager(MapObject *mapObj, const MapObjectManager *mapObjMan);

const MapObjectManager *MapObject_MapObjectManager(const MapObject *mapObj);

MapObjectManager *sub_02062A48(const MapObject *mapObj);

void *sub_02062A54(MapObject *mapObj, int size);

void *sub_02062A78(MapObject *mapObj);

void *sub_02062A7C(MapObject *mapObj, int size);

void *sub_02062AA0(MapObject *mapObj);

void *MapObject_InitMovementData(MapObject *mapObj, int size);

void *MapObject_GetMovementData(MapObject *mapObj);

void *sub_02062ACC(MapObject *mapObj, int size);

void *sub_02062AF0(MapObject *mapObj);

void sub_02062AF8(MapObject *mapObj, UnkFuncPtr_020EDF0C param1);

void sub_02062B00(MapObject *mapObj);

void sub_02062B0C(MapObject *mapObj, UnkFuncPtr_020EDF0C_1 param1);

void sub_02062B14(MapObject *mapObj);

void sub_02062B20(MapObject *mapObj, UnkFuncPtr_020EDF0C_2 param1)
{
    mapObj->unk_C0 = param1;
}

void sub_02062B28(MapObject *mapObj);

void sub_02062B34(MapObject *mapObj);

void sub_02062B4C(MapObject *mapObj, UnkFuncPtr_ov5_021FB0F0 param1)
{
    mapObj->unk_C4 = param1;
}

void sub_02062B54(MapObject *mapObj);

void sub_02062B60(MapObject *mapObj, UnkFuncPtr_ov5_021FB0F0_1 param1);

void sub_02062B68(MapObject *mapObj);

void sub_02062B74(MapObject *mapObj, UnkFuncPtr_ov5_021FB0F0_2 param1);

void sub_02062B7C(MapObject *mapObj);

void sub_02062B88(MapObject *mapObj, UnkFuncPtr_ov5_021FB0F0_3 param1);

void sub_02062B90(MapObject *mapObj);

void sub_02062B9C(MapObject *mapObj, UnkFuncPtr_ov5_021FB0F0_4 param1);

void sub_02062BA4(MapObject *mapObj);

void MapObject_SetMovementAction(MapObject *mapObj, enum MovementAction movementAction);

enum MovementAction MapObject_GetMovementAction(const MapObject *mapObj);

void MapObject_SetMovementStep(MapObject *mapObj, int movementStep);

void MapObject_AdvanceMovementStep(MapObject *mapObj);

int MapObject_GetMovementStep(const MapObject *mapObj);

void MapObject_SetCurrTileBehavior(MapObject *mapObj, u32 tileBehavior);

u32 MapObject_GetCurrTileBehavior(const MapObject *mapObj);

void MapObject_SetPrevTileBehavior(MapObject *mapObj, u32 tileBehavior);

u32 MapObject_GetPrevTileBehavior(const MapObject *mapObj);

FieldSystem *MapObject_FieldSystem(const MapObject *mapObj);

int MapObject_GetTaskBasePriority(const MapObject *mapObj);

int sub_02062C18(const MapObject *mapObj);

void MapObjectMan_StopAllMovement(MapObjectManager *mapObjMan);

void sub_02062C3C(MapObjectManager *mapObjMan);

void MapObjectMan_PauseAllMovement(MapObjectManager *mapObjMan);

void MapObjectMan_UnpauseAllMovement(MapObjectManager *mapObjMan);

int MapObjectMan_IsDrawInitialized(const MapObjectManager *mapObjMan);

u32 MapObject_CheckManagerStatus(const MapObject *mapObj, u32 flag);

void MapObjectMan_SetEndMovement(MapObjectManager *mapObjMan, int param1);

int sub_02062CE4(const MapObjectManager *mapObjMan);

int sub_02062CF8(const MapObject *mapObj);

void sub_02062D04(MapObject *mapObj);

void sub_02062D10(MapObject *mapObj);

int MapObject_IsMoving(const MapObject *mapObj);

void MapObject_SetStartMovement(MapObject *mapObj);

void MapObject_SetEndMovementOff(MapObject *mapObj);

void sub_02062D40(MapObject *mapObj);

int sub_02062D4C(const MapObject *mapObj);

int MapObject_IsHidden(const MapObject *mapObj);

void MapObject_SetHidden(MapObject *mapObj, int hidden);

void sub_02062D80(MapObject *mapObj, int param1);

int sub_02062D9C(MapObject *mapObj);

void sub_02062DB4(MapObject *mapObj, int param1);

void MapObject_SetPauseMovementOn(MapObject *mapObj);

void MapObject_SetPauseMovementOff(MapObject *mapObj);

int MapObject_IsMovementPaused(const MapObject *mapObj);

int sub_02062DFC(const MapObject *mapObj);

void MapObject_SetHeightCalculationDisabled(MapObject *mapObj, BOOL heightCalculationDisabled);

int MapObject_IsHeightCalculationDisabled(const MapObject *mapObj);

void MapObject_SetFlagIsPersistent(MapObject *mapObj, BOOL flag);

void sub_02062E78(MapObject *mapObj, int param1);

int sub_02062E94(const MapObject *mapObj);

void sub_02062EAC(MapObject *mapObj, int param1);

int sub_02062EC8(const MapObject *mapObj);

void MapObject_SetFlagDoNotSinkIntoTerrain(MapObject *mapObj, BOOL flag);

int MapObject_CheckFlagDoNotSinkIntoTerrain(const MapObject *mapObj);

void MapObject_SetElevatedBridgeStatus(MapObject *mapObj, BOOL isOnElevatedBridge);

int MapObject_IsStatusOnElevatedBridge(const MapObject *mapObj);

void sub_02062F48(MapObject *mapObj, int param1);

int sub_02062F64(const MapObject *mapObj);

int sub_02062F7C(const MapObject *mapObj);

void MapObject_SetDynamicHeightCalculationEnabled(MapObject *mapObj, int enabled);

int MapObject_IsDynamicHeightCalculationEnabled(const MapObject *mapObj);

void sub_02062FC4(MapObject *mapObj, int param1);

int sub_02062FDC(const MapObject *mapObj);

int MapObject_GetXInitial(const MapObject *mapObj);

void MapObject_SetXInitial(MapObject *mapObj, int x);

int MapObject_GetYInitial(const MapObject *mapObj);

void MapObject_SetYInitial(MapObject *mapObj, int y);

int MapObject_GetZInitial(const MapObject *mapObj);

void MapObject_SetZInitial(MapObject *mapObj, int z);

int MapObject_GetXPrev(const MapObject *mapObj);

void MapObject_SetXPrev(MapObject *mapObj, int x);

int MapObject_GetYPrev(const MapObject *mapObj);

void MapObject_SetYPrev(MapObject *mapObj, int y);

int MapObject_GetZPrev(const MapObject *mapObj);

void MapObject_SetZPrev(MapObject *mapObj, int z);

int MapObject_GetX(const MapObject *mapObj);

void MapObject_SetX(MapObject *mapObj, int x);

void MapObject_AddX(MapObject *mapObj, int dx);

int MapObject_GetY(const MapObject *mapObj);

void MapObject_SetY(MapObject *mapObj, int y);

void MapObject_AddY(MapObject *mapObj, int dy);

int MapObject_GetZ(const MapObject *mapObj);

void MapObject_SetZ(MapObject *mapObj, int z);

void MapObject_AddZ(MapObject *mapObj, int dz);

void MapObject_GetPosPtr(const MapObject *mapObj, VecFx32 *pos);

void MapObject_SetPos(MapObject *mapObj, const VecFx32 *pos);

const VecFx32 *MapObject_GetPos(const MapObject *mapObj);

fx32 MapObject_GetPosY(const MapObject *mapObj);

void MapObject_GetSpriteJumpOffset(const MapObject *mapObj, VecFx32 *vec);

void MapObject_SetSpriteJumpOffset(MapObject *mapObj, const VecFx32 *vec);

VecFx32 *MapObject_GetSpriteJumpOffset1(MapObject *mapObj);

void MapObject_GetSpritePosOffset(const MapObject *mapObj, VecFx32 *vec);

void MapObject_SetSpritePosOffset(MapObject *mapObj, const VecFx32 *vec);

void MapObject_GetSpriteTerrainOffset(const MapObject *mapObj, VecFx32 *spriteOffset);

void MapObject_SetSpriteTerrainOffset(MapObject *mapObj, const VecFx32 *spriteOffset);

int sub_020630DC(const MapObject *mapObj);

void ObjectEvent_SetLocalID(ObjectEvent *objectEvent, int localID);

int ObjectEvent_GetLocalID(const ObjectEvent *objectEvent);

void ObjectEvent_SetGraphicsID(ObjectEvent *objectEvent, int graphicsID);

int ObjectEvent_GetGraphicsID(const ObjectEvent *objectEvent);

void ObjectEvent_SetMovementType(ObjectEvent *objectEvent, int movementType);

int ObjectEvent_GetMovementType(const ObjectEvent *objectEvent);

void ObjectEvent_SetTrainerType(ObjectEvent *objectEvent, int trainerType);

int ObjectEvent_GetTrainerType(const ObjectEvent *objectEvent);

void ObjectEvent_SetHiddenFlag(ObjectEvent *objectEvent, int flag);

int ObjectEvent_GetHiddenFlag(const ObjectEvent *objectEvent);

void ObjectEvent_SetScript(ObjectEvent *objectEvent, int script);

int ObjectEvent_GetScript(const ObjectEvent *objectEvent);

void ObjectEvent_SetInitialDir(ObjectEvent *objectEvent, int initialDir);

int ObjectEvent_GetInitialDir(const ObjectEvent *objectEvent);

void ObjectEvent_SetDataAt(ObjectEvent *objectEvent, int value, int index);

int ObjectEvent_GetDataAt(const ObjectEvent *objectEvent, int index);

void ObjectEvent_SetMovementRangeX(ObjectEvent *objectEvent, int movementRangeX);

int ObjectEvent_GetMovementRangeX(const ObjectEvent *objectEvent);

void ObjectEvent_SetMovementRangeZ(ObjectEvent *objectEvent, int movementRangeZ);

int ObjectEvent_GetMovementRangeZ(const ObjectEvent *objectEvent);

void ObjectEvent_SetX(ObjectEvent *objectEvent, int x);

int ObjectEvent_GetX(const ObjectEvent *objectEvent);

void ObjectEvent_SetY(ObjectEvent *objectEvent, int y);

int ObjectEvent_GetY(const ObjectEvent *objectEvent);

void ObjectEvent_SetZ(ObjectEvent *objectEvent, int z);

int ObjectEvent_GetZ(const ObjectEvent *objectEvent);

const ObjectEvent *sub_020631A4(int localID, int objEventCount, const ObjectEvent *objectEvent);

int ObjectEvent_HasNoScript(const ObjectEvent *objectEvent);

int ObjectEvent_GetHiddenFlagNoScript(const ObjectEvent *objectEvent);

const UnkStruct_020EDF0C *sub_0206320C(u32 param0);

UnkFuncPtr_020EDF0C sub_02063224(const UnkStruct_020EDF0C *param0);

UnkFuncPtr_020EDF0C_1 sub_02063228(const UnkStruct_020EDF0C *param0);

UnkFuncPtr_020EDF0C_2 sub_0206322C(const UnkStruct_020EDF0C *param0);

UnkFuncPtr_ov5_021FB0F0 sub_02063230(const UnkStruct_ov5_021FB0F0 *param0);

UnkFuncPtr_ov5_021FB0F0_1 sub_02063234(const UnkStruct_ov5_021FB0F0 *param0);

UnkFuncPtr_ov5_021FB0F0_2 RankingsMachine_PrepareForDeletingRecord(const UnkStruct_ov5_021FB0F0 *param0);

UnkFuncPtr_ov5_021FB0F0_3 sub_0206323C(const UnkStruct_ov5_021FB0F0 *param0);

UnkFuncPtr_ov5_021FB0F0_4 sub_02063240(const UnkStruct_ov5_021FB0F0 *param0);

const UnkStruct_ov5_021FB0F0 *sub_02063244(u32 param0);

MapObject *sub_0206326C(const MapObjectManager *mapObjMan, int x, int z, int param3);

void MapObject_SetPosDirFromVec(MapObject *mapObj, const VecFx32 *pos, int dir);

void MapObject_SetPosDirFromCoords(MapObject *mapObj, int x, int y, int z, int dir);

void MapObject_SwitchMovementType(MapObject *mapObj, u32 movementType);

void sub_020633C8(MapObject *mapObj, int localID);

void sub_020633E0(MapObject *mapObj);

void sub_020633E4(MapObject *mapObj);

void sub_020633E8(MapObject *mapObj);

void sub_020633EC(MapObject *mapObj);

void sub_020633F0(MapObject *mapObj);

void sub_020633F4(MapObject *mapObj);

void sub_020633F8(MapObject *mapObj);

void sub_020633FC(MapObject *mapObj);
