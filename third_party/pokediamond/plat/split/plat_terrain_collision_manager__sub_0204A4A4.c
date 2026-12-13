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

const fx32 sub_0204A4A4(const FieldSystem *fieldSystem, const fx32 objectHeight, const fx32 objectX, const fx32 objectZ, u8 *newObjectHeightSourceOut)
{
    BOOL dynHeightPlateFound;
    u32 tileX, tileZ;
    u32 mapMatrixX, mapMatrixZ;
    VecFx32 objectPosition;
    BOOL bdhcHeightValid;
    fx32 newObjectHeight = 0;
    int mapMatrixWidth;
    int mapMatrixWidthTiles;
    const LandDataManager *landDataMan;

    objectPosition.x = objectX;
    objectPosition.z = objectZ;
    objectPosition.y = 0;

    landDataMan = fieldSystem->landDataMan;
    mapMatrixWidth = MapMatrix_GetWidth(fieldSystem->mapMatrix);
    mapMatrixWidthTiles = mapMatrixWidth * MAP_TILES_COUNT_X;

    tileX = objectX / MAP_OBJECT_TILE_SIZE;
    tileZ = objectZ / MAP_OBJECT_TILE_SIZE;

    u8 dynHeightPlateIndex;
    dynHeightPlateFound = DynamicTerrainHeightManager_GetPlateIndexOfTile(tileX, tileZ, fieldSystem->dynamicTerrainHeightMan, &dynHeightPlateIndex);

    mapMatrixX = tileX / MAP_TILES_COUNT_X;
    mapMatrixZ = tileZ / MAP_TILES_COUNT_Z;

    fx32 currentMapOriginX = (mapMatrixX * MAP_TILES_COUNT_X + MAP_TILES_COUNT_X / 2) * MAP_OBJECT_TILE_SIZE;
    fx32 currentMapOriginZ = (mapMatrixZ * MAP_TILES_COUNT_Z + MAP_TILES_COUNT_Z / 2) * MAP_OBJECT_TILE_SIZE;

    objectPosition.x = objectX - currentMapOriginX;
    objectPosition.z = objectZ - currentMapOriginZ;

    u32 tileIndex = tileX + tileZ * mapMatrixWidthTiles;
    u8 tileMapQuadrant = LandDataManager_CalculateMapQuadrantOfTile(tileIndex, mapMatrixWidthTiles);
    u32 loadedMapIndex = LandDataManager_GetRelativeLoadedMapsQuadrant(mapMatrixX + mapMatrixZ * mapMatrixWidth, tileMapQuadrant, landDataMan);

    if (loadedMapIndex > QUADRANT_COUNT - 1) {
        bdhcHeightValid = FALSE;
    } else {
        const BDHC *bdhc = LandDataManager_GetLoadedMapBDHC(landDataMan, loadedMapIndex);
        bdhcHeightValid = CalculateObjectHeight(objectHeight, objectPosition.x, objectPosition.z, bdhc, &objectPosition.y);
    }

    u8 newObjectHeightSource;

    if (dynHeightPlateFound) {
        fx32 dynamicHeight = DynamicTerrainHeightManager_GetHeight(dynHeightPlateIndex, fieldSystem->dynamicTerrainHeightMan);

        if (bdhcHeightValid) {
            if (dynamicHeight <= objectPosition.y) {
                newObjectHeightSource = CALCULATED_HEIGHT_SOURCE_BDHC;
                newObjectHeight = objectPosition.y;
            } else {
                fx32 bdhcHeightDiff = CalculateDistance(objectPosition.y, objectHeight);
                fx32 dynamicHeightDiff = CalculateDistance(dynamicHeight, objectHeight);

                if (bdhcHeightDiff <= dynamicHeightDiff) {
                    newObjectHeight = objectPosition.y;
                    newObjectHeightSource = CALCULATED_HEIGHT_SOURCE_BDHC;
                } else {
                    newObjectHeight = dynamicHeight;
                    newObjectHeightSource = CALCULATED_HEIGHT_SOURCE_DYNAMIC;
                }
            }
        } else {
            newObjectHeightSource = CALCULATED_HEIGHT_SOURCE_DYNAMIC;
            newObjectHeight = dynamicHeight;
        }
    } else {
        if (bdhcHeightValid) {
            newObjectHeightSource = CALCULATED_HEIGHT_SOURCE_BDHC;
            newObjectHeight = objectPosition.y;
        } else {
            newObjectHeightSource = CALCULATED_HEIGHT_SOURCE_NONE;
        }
    }

    if (newObjectHeightSourceOut != NULL) {
        *newObjectHeightSourceOut = newObjectHeightSource;
    }

    return newObjectHeight;
}

const fx32 sub_0204A5C0(const FieldSystem *fieldSystem, const fx32 objectHeight, const fx32 objectX, const fx32 objectZ, u8 *newObjectHeightSourceOut)
{
    int tileX = objectX / MAP_OBJECT_TILE_SIZE;
    int tileZ = objectZ / MAP_OBJECT_TILE_SIZE;

    BOOL loadedMapIndexValid = LandDataManager_GetRelativeLoadedMapsQuadrantOfTile(fieldSystem->landDataMan, tileX, tileZ, NULL);
    u8 newObjectHeightSource;

    if (loadedMapIndexValid) {
        newObjectHeightSource = CALCULATED_HEIGHT_SOURCE_BDHC;
    } else {
        newObjectHeightSource = CALCULATED_HEIGHT_SOURCE_NONE;
    }

    if (newObjectHeightSourceOut != NULL) {
        *newObjectHeightSourceOut = newObjectHeightSource;
    }

    return 0;
}

BOOL GetTileAttributes(const FieldSystem *fieldSystem, const int tileX, const int tileZ, u16 *attributes)
{
    const LandDataManager *landDataMan = fieldSystem->landDataMan;
    u8 loadedMapIndex;
    BOOL loadedMapIndexValid = LandDataManager_GetRelativeLoadedMapsQuadrantOfTile(landDataMan, tileX, tileZ, &loadedMapIndex);

    if (loadedMapIndexValid == FALSE) {
        (*attributes) = INVALID_TILE_ATTRIBUTES;
        return FALSE;
    }

    u16 const *terrainAttributes = LandDataManager_GetLoadedMapTerrainAttributes(landDataMan, loadedMapIndex);
    *attributes = terrainAttributes[(tileX % MAP_TILES_COUNT_X) + (tileZ % MAP_TILES_COUNT_Z) * MAP_TILES_COUNT_X];

    return TRUE;
}
