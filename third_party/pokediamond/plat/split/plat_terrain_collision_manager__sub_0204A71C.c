#include "terrain_collision_manager.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/map.h"
#include "constants/quadrant.h"

#include "field/field_system.h"
#include "overlay005/bdhc.h"
#include "overlay005/dynamic_terrain_height.h"
#include "overlay005/land_data.h"
#include "overlay005/land_data_manager_decl.h"
#include "overlay005/map_prop.h"

#include "dynamic_map_features.h"
#include "map_matrix.h"
#include "map_tile_behavior.h"
#include "terrain_attributes.h"

#define INVALID_TILE_ATTRIBUTES 0xFF
#define INVALID_TILE_BEHAVIOR   0xFF

const fx32 GetHeight(const FieldSystem *fieldSystem, const fx32 objectHeight, const fx32 objectX, const fx32 objectZ, u8 *newObjectHeightSourceOut);
const fx32 GetSimpleHeight(const FieldSystem *fieldSystem, const fx32 objectHeight, const fx32 objectX, const fx32 objectZ, u8 *newObjectHeightSourceOut);
BOOL GetTileAttributes(const FieldSystem *fieldSystem, const int tileX, const int tileZ, u16 *attributes);
BOOL GetSimpleTileAttributes(const FieldSystem *fieldSystem, const int tileX, const int tileZ, u16 *attributes);
int GetVerticalDirection(const FieldSystem *fieldSystem, const VecFx32 *param1, const int param2, const int param3, u8 *param4);

extern const TerrainCollisionManager sTerrainCollisionManagerFuncs;

extern const TerrainCollisionManager sSimpleTerrainCollisionManagerFuncs;

fx32 CalculateDistance(const fx32 lhs, const fx32 rhs);

const fx32 GetHeight(const FieldSystem *fieldSystem, const fx32 objectHeight, const fx32 objectX, const fx32 objectZ, u8 *newObjectHeightSourceOut);

const fx32 GetSimpleHeight(const FieldSystem *fieldSystem, const fx32 objectHeight, const fx32 objectX, const fx32 objectZ, u8 *newObjectHeightSourceOut);

BOOL GetTileAttributes(const FieldSystem *fieldSystem, const int tileX, const int tileZ, u16 *attributes);

BOOL GetSimpleTileAttributes(const FieldSystem *fieldSystem, const int tileX, const int tileZ, u16 *attributes);

void TerrainCollisionManager_Init(const TerrainCollisionManager **terrainCollisionMan, BOOL useSimpleTerrainCollisions);

BOOL TerrainCollisionManager_CheckCollision(const FieldSystem *fieldSystem, const int tileX, const int tileZ);

u8 TerrainCollisionManager_GetTileBehavior(const FieldSystem *fieldSystem, const int tileX, const int tileZ);

const fx32 TerrainCollisionManager_GetHeight(const FieldSystem *fieldSystem, const fx32 objectHeight, const fx32 objectX, const fx32 objectZ, u8 *newObjectHeightSource);

int GetVerticalDirection(const FieldSystem *fieldSystem, const VecFx32 *objectPosition, const int tileX, const int tileZ, u8 *newObjectHeightSource)
{
    fx32 objectX = tileX * MAP_OBJECT_TILE_SIZE + MAP_OBJECT_TILE_SIZE / 2;
    fx32 objectZ = tileZ * MAP_OBJECT_TILE_SIZE + MAP_OBJECT_TILE_SIZE / 2;
    fx32 objectHeight = TerrainCollisionManager_GetHeight(fieldSystem, objectPosition->y, objectX, objectZ, newObjectHeightSource);

    int direction;
    fx32 higherHeight, lowerHeight;

    if (objectHeight < objectPosition->y) {
        higherHeight = objectPosition->y;
        lowerHeight = objectHeight;
        direction = VERTICAL_DIRECTION_DOWN;
    } else if (objectHeight > objectPosition->y) {
        higherHeight = objectHeight;
        lowerHeight = objectPosition->y;
        direction = VERTICAL_DIRECTION_UP;
    } else {
        direction = VERTICAL_DIRECTION_NONE;
        return direction;
    }

    if (higherHeight - lowerHeight >= 20 * FX32_ONE) {
        GF_ASSERT(direction != VERTICAL_DIRECTION_NONE);
    } else {
        direction = VERTICAL_DIRECTION_NONE;
    }

    return direction;
}

BOOL TerrainCollisionManager_WillMapObjectCollide(const FieldSystem *fieldSystem, const VecFx32 *objectPosition, const int tileX, const int tileZ, s8 *verticalDirection)
{
    u8 newObjectHeightSource;
    int direction = GetVerticalDirection(fieldSystem, objectPosition, tileX, tileZ, &newObjectHeightSource);

    if (verticalDirection != NULL) {
        *verticalDirection = direction;
    }

    if (direction == VERTICAL_DIRECTION_NONE) {
        BOOL isColliding = TerrainCollisionManager_CheckCollision(fieldSystem, tileX, tileZ);

        if (!isColliding && newObjectHeightSource == CALCULATED_HEIGHT_SOURCE_DYNAMIC) {
            u8 tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, tileX, tileZ);

            if (TileBehavior_HasDynamicHeightCollision(tileBehavior)) {
                return TRUE;
            }
        }

        return isColliding;
    } else {
        return TRUE;
    }
}

BOOL TerrainCollisionManager_WillPlayerCollide(FieldSystem *fieldSystem, const VecFx32 *objectPosition, const int tileX, const int tileZ, s8 *verticalDirection)
{
    u8 newObjectHeightSource;
    int direction = GetVerticalDirection(fieldSystem, objectPosition, tileX, tileZ, &newObjectHeightSource);

    if (verticalDirection != NULL) {
        *verticalDirection = direction;
    }

    if (direction == VERTICAL_DIRECTION_NONE) {
        BOOL isColliding;
        BOOL hasDynamicCollision = DynamicMapFeatures_CheckCollision(fieldSystem, tileX, tileZ, objectPosition->y, &isColliding);

        if (!hasDynamicCollision) {
            isColliding = TerrainCollisionManager_CheckCollision(fieldSystem, tileX, tileZ);

            if (!isColliding && newObjectHeightSource == CALCULATED_HEIGHT_SOURCE_DYNAMIC) {
                u8 tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, tileX, tileZ);

                if (TileBehavior_HasDynamicHeightCollision(tileBehavior)) {
                    return TRUE;
                }
            }

            return isColliding;
        } else {
            return isColliding;
        }
    } else {
        return TRUE;
    }
}

void TerrainCollisionHitbox_Init(const int tileX, const int tileZ, const int offsetTileX, const int offsetTileZ, const u32 sizeX, const u32 sizeZ, TerrainCollisionHitbox *hitbox)
{
    int startTileX = tileX + offsetTileX;
    int startTileZ = tileZ + offsetTileZ;

    int endTileX = startTileX + sizeX;
    int endTileZ = startTileZ + sizeZ;

    if (startTileX < 0 || startTileZ < 0 || endTileX < 0 || endTileZ < 0) {
        GF_ASSERT(FALSE);
    }

    hitbox->startX = startTileX * MAP_OBJECT_TILE_SIZE;
    hitbox->startZ = startTileZ * MAP_OBJECT_TILE_SIZE;
    hitbox->endX = endTileX * MAP_OBJECT_TILE_SIZE;
    hitbox->endZ = endTileZ * MAP_OBJECT_TILE_SIZE;
}

BOOL TerrainCollisionHitbox_CollidesWithMapProp(const MapProp *mapProp, const TerrainCollisionHitbox *hitbox, const VecFx32 *mapAbsoluteOrigin)
{
    VecFx32 mapPropPosition;
    mapPropPosition = MapProp_GetPosition(mapProp);

    mapPropPosition.x += mapAbsoluteOrigin->x;
    mapPropPosition.z += mapAbsoluteOrigin->z;

    if (hitbox->startX <= mapPropPosition.x && mapPropPosition.x <= hitbox->endX && hitbox->startZ <= mapPropPosition.z && mapPropPosition.z <= hitbox->endZ) {
        return TRUE;
    }

    return FALSE;
}

BOOL FieldSystem_FindCollidingLoadedMapPropByModelID(const FieldSystem *fieldSystem, const int targetMapPropModelID, const TerrainCollisionHitbox *hitbox, MapProp **mapPropOut);

BOOL FieldSystem_FindCollidingLoadedMapPropByModelIDs(const FieldSystem *fieldSystem, const int *mapPropModelIDs, const u8 mapPropModelIDsCount, const TerrainCollisionHitbox *hitbox, MapProp **mapPropOut, int *mapPropModelIDOut);

BOOL FieldSystem_FindLoadedMapPropByModelID(const FieldSystem *fieldSystem, const int targetMapPropModelID, MapProp **mapPropOut, int *mapMatrixIndex);

BOOL FieldSystem_FindLoadedMapPropByModelIDs(const FieldSystem *fieldSystem, const int *mapPropModelIDs, const u8 mapPropModelIDsCount, MapProp **mapPropOut, int *mapPropModelIDOut);

void TerrainCollisionManager_GetMapAbsoluteOrigin(const int mapMatrixIndex, const int mapMatrixWidth, VecFx32 *mapAbsoluteOrigin);
