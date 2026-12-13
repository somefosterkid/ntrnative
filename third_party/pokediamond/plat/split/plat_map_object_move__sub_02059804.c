#include "map_object_move.h"

#include <nitro.h>
#include <string.h>

#include "constants/map_object.h"
#include "generated/movement_types.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"

#include "field/field_system.h"
#include "overlay005/object_event_gfx_data.h"
#include "overlay005/ov5_021ECC20.h"
#include "overlay005/ov5_021F134C.h"
#include "overlay005/ov5_021F17B8.h"
#include "overlay005/ov5_021F1CC8.h"
#include "overlay005/ov5_021F2A7C.h"
#include "overlay005/ov5_021F2BD0.h"
#include "overlay005/ov5_021F2D20.h"
#include "overlay005/ov5_021F3284.h"
#include "overlay005/ov5_021F348C.h"
#include "overlay005/ov5_021F37A8.h"
#include "overlay005/ov5_021F3A50.h"

#include "map_object.h"
#include "map_tile_behavior.h"
#include "terrain_collision_manager.h"
#include "unk_020655F4.h"
#include "unk_020673B8.h"

#define sinkInDeepSnowDistance    -12
#define sinkInDeeperSnowDistance  -14
#define sinkInDeepestSnowDistance -16
#define sinkInMudDistance         -12
#define sinkInDeepMudDistance     -14

int sub_02063478(const MapObject *mapObj);
void RankingsMachine_RemoveRankingList(MapObject *mapObj);
void sub_020634F4(MapObject *mapObj);
void MapObject_StartMove(MapObject *mapObj);
void sub_0206353C(MapObject *mapObj);
void MapObject_EndMove(MapObject *mapObj);
void sub_020635AC(MapObject *mapObj);
void sub_0206363C(MapObject *mapObj);
void sub_020636F0(MapObject *mapObj);
void sub_0206375C(MapObject *mapObj);
void sub_020637D4(MapObject *mapObj);
void MapObject_SinkIntoTerrain(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063964(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_0206397C(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063994(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063A30(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063A64(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063A70(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063A78(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063B20(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063BB4(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063C00(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063C18(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063C30(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063C48(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063C60(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063C94(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063CC8(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063CFC(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063D30(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void sub_02063DA8(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void MapObject_DetermineElevatedBridgeStatus(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);
void MapObject_EmptyFunction(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

extern BOOL (*const Unk_020EE76C[4])(u8);
extern BOOL (*const Unk_020EE77C[4])(u8);

void MapObject_InitMove(MapObject *mapObj);

void MapObject_Move(MapObject *mapObj);

BOOL sub_02063478(const MapObject *mapObj);

void RankingsMachine_RemoveRankingList(MapObject *mapObj);

void sub_020634F4(MapObject *mapObj);

void MapObject_StartMove(MapObject *mapObj);

void sub_0206353C(MapObject *mapObj);

void MapObject_EndMove(MapObject *mapObj);

void sub_020635AC(MapObject *mapObj);

void sub_0206363C(MapObject *mapObj);

void sub_020636F0(MapObject *mapObj);

void sub_0206375C(MapObject *mapObj);

void sub_020637D4(MapObject *mapObj);

void MapObject_SinkIntoTerrain(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063964(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_0206397C(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063994(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063A30(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063A64(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063A70(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063A78(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063B20(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063BB4(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063C00(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063C18(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063C30(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063C48(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063C60(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063C94(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063CC8(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063CFC(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063D30(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails);

void sub_02063DA8(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails)
{
    if (renderDetails->hasReflection == 0 || sub_02062F64(mapObj) == FALSE) {
        return;
    }

    u8 southTileBehavior = MapObject_GetTileBehaviorFromDir(mapObj, DIR_SOUTH);

    if (TileBehavior_HasReflectiveSurface(southTileBehavior) == FALSE) {
        sub_02062F48(mapObj, 0);
    }
}

void MapObject_DetermineElevatedBridgeStatus(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails)
{
    if (TileBehavior_IsBridgeStart(currTileBehavior) == TRUE) {
        MapObject_SetElevatedBridgeStatus(mapObj, TRUE);
    } else if (MapObject_IsStatusOnElevatedBridge(mapObj) == TRUE && TileBehavior_IsBridge(currTileBehavior) == FALSE) {
        MapObject_SetElevatedBridgeStatus(mapObj, FALSE);
    }
}

void MapObject_EmptyFunction(MapObject *mapObj, u8 currTileBehavior, u8 prevTileBehavior, const ObjectEventGfxRenderDetailsEntry *renderDetails)
{
    return;
}

u32 sub_02063E18(const MapObject *mapObj, const VecFx32 *pos, int x, int y, int z, int dir)
{
    u32 collisionFlag = MAP_OBJ_COLLISION_NONE;

    if (MapObject_IsOutOfRange(mapObj, x, y, z) == TRUE) {
        collisionFlag |= MAP_OBJ_COLLISION_OUT_OF_RANGE;
    }

    s8 v1;
    FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);

    if (TerrainCollisionManager_WillMapObjectCollide(fieldSystem, pos, x, z, &v1) == TRUE) {
        collisionFlag |= MAP_OBJ_COLLISION_WILL_COLLIDE;

        if (v1 != 0) {
            collisionFlag |= MAP_OBJ_COLLISION_HEIGHT_CHANGE;
        }
    }

    if (sub_02064004(mapObj, x, z, dir) == TRUE) {
        collisionFlag |= MAP_OBJ_COLLISION_WILL_COLLIDE;
    }

    if (sub_02063F00(mapObj, x, y, z) == TRUE) {
        collisionFlag |= MAP_OBJ_COLLISION_2;
    }

    return collisionFlag;
}

u32 sub_02063E94(const MapObject *mapObj, int x, int y, int z, int dir)
{
    VecFx32 pos;

    MapObject_GetPosPtr(mapObj, &pos);
    return sub_02063E18(mapObj, &pos, x, y, z, dir);
}

u32 sub_02063EBC(const MapObject *mapObj, int dir)
{
    int x = MapObject_GetX(mapObj) + MapObject_GetDxFromDir(dir);
    int y = MapObject_GetY(mapObj);
    int z = MapObject_GetZ(mapObj) + MapObject_GetDzFromDir(dir);

    return sub_02063E94(mapObj, x, y, z, dir);
}

int sub_02063F00(const MapObject *mapObj, int x, int y, int z);

int MapObject_IsOutOfRange(const MapObject *mapObj, int x, int y, int z);

int sub_02064004(const MapObject *mapObj, int x, int z, int dir);

extern BOOL (*const Unk_020EE76C[4])(u8);

extern BOOL (*const Unk_020EE77C[4])(u8);

int MapObject_IsOnWater(MapObject *mapObj, u32 tileBehavior);

int MapObject_IsOnSand(MapObject *mapObj, u32 tileBehavior);

int MapObject_IsOnSnow(MapObject *mapObj, u32 tileBehavior);

int MapObject_IsOnShallowSnow(MapObject *mapObj, u32 tileBehavior);

int MapObject_IsOnElevatedBridge(MapObject *mapObj, u32 tileBehavior);

int MapObject_IsOnBikeBridgeNorthSouth(MapObject *mapObj, u32 tileBehavior);

int MapObject_IsOnBikeBridgeEastWest(MapObject *mapObj, u32 tileBehavior);

extern const int sMapObjectDxDir[];

extern const int UNUSED_GPosY_Dir4AddTbl[4];

extern const int sMapObjectDzDir[];

int MapObject_GetDxFromDir(int dir);

int MapObject_GetDzFromDir(int dir);

void MapObject_StepDir(MapObject *mapObj, int dir);

void MapObject_UpdateCoords(MapObject *mapObj);

u32 MapObject_GetTileBehaviorFromDir(MapObject *mapObj, int dir);

void MapObject_AddVecToPos(MapObject *mapObj, const VecFx32 *vec);

void MapObject_MovePosInDir(MapObject *mapObj, int dir, fx32 distance);

int MapObject_RecalculateObjectHeight(MapObject *mapObj);

int MapObject_SetTileBehaviors(MapObject *mapObj);

void VecFx32_StepDirection(int dir, VecFx32 *vec, fx32 val);

void VecFx32_SetPosFromMapCoords(int x, int z, VecFx32 *outVec);

void sub_02064464(MapObject *mapObj);

extern const int sOppositeDirections[];

int Direction_GetOpposite(int dir);

int GetDirectionBetweenPoints(int xSrc, int zSrc, int xDst, int zDst);

int MapObject_RecalculatePositionHeight(FieldSystem *fieldSystem, VecFx32 *pos);

int MapObject_RecalculatePositionHeightEx(FieldSystem *fieldSystem, VecFx32 *pos, int dynamicHeightCalculationEnabled);
