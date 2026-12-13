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

BOOL sub_0204A8C4(const FieldSystem *fieldSystem, const int targetMapPropModelID, const TerrainCollisionHitbox *hitbox, MapProp **mapPropOut)
{
    for (u8 i = 0; i < QUADRANT_COUNT; i++) {
        MapPropManager *mapPropMan;
        LandDataManager_GetLoadedMapPropManager(i, fieldSystem->landDataMan, &mapPropMan);
        int mapMatrixIndex = LandDataManager_GetLoadedMapMatrixIndex(fieldSystem->landDataMan, i);
        int mapMatrixWidth = MapMatrix_GetWidth(fieldSystem->mapMatrix);

        VecFx32 mapAbsoluteOrigin;
        TerrainCollisionManager_GetMapAbsoluteOrigin(mapMatrixIndex, mapMatrixWidth, &mapAbsoluteOrigin);

        for (u8 j = 0; j < MAX_LOADED_MAP_PROPS; j++) {
            MapProp *mapProp = MapPropManager_GetLoadedProp(mapPropMan, j);
            BOOL collidesWithMapProp = TerrainCollisionHitbox_CollidesWithMapProp(mapProp, hitbox, &mapAbsoluteOrigin);

            if (collidesWithMapProp) {
                int mapPropModelID = MapProp_GetModelID(mapProp);

                if (mapPropModelID == targetMapPropModelID) {
                    if (mapPropOut != NULL) {
                        *mapPropOut = mapProp;
                    }

                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

BOOL sub_0204A94C(const FieldSystem *fieldSystem, const int *mapPropModelIDs, const u8 mapPropModelIDsCount, const TerrainCollisionHitbox *hitbox, MapProp **mapPropOut, int *mapPropModelIDOut)
{
    for (u8 i = 0; i < QUADRANT_COUNT; i++) {
        MapPropManager *mapPropMan;
        LandDataManager_GetLoadedMapPropManager(i, fieldSystem->landDataMan, &mapPropMan);
        int mapMatrixIndex = LandDataManager_GetLoadedMapMatrixIndex(fieldSystem->landDataMan, i);
        int mapMatrixWidth = MapMatrix_GetWidth(fieldSystem->mapMatrix);

        VecFx32 mapAbsoluteOrigin;
        TerrainCollisionManager_GetMapAbsoluteOrigin(mapMatrixIndex, mapMatrixWidth, &mapAbsoluteOrigin);

        for (u8 j = 0; j < MAX_LOADED_MAP_PROPS; j++) {
            MapProp *mapProp = MapPropManager_GetLoadedProp(mapPropMan, j);
            BOOL collidesWithMapProp = TerrainCollisionHitbox_CollidesWithMapProp(mapProp, hitbox, &mapAbsoluteOrigin);

            if (collidesWithMapProp) {
                int mapPropModelID = MapProp_GetModelID(mapProp);

                for (u8 k = 0; k < mapPropModelIDsCount; k++) {
                    if (mapPropModelID == mapPropModelIDs[k]) {
                        if (mapPropOut != NULL) {
                            *mapPropOut = mapProp;
                        }

                        if (mapPropModelIDOut != NULL) {
                            *mapPropModelIDOut = mapPropModelID;
                        }

                        return TRUE;
                    }
                }
            }
        }
    }

    return FALSE;
}

BOOL sub_0204A9F0(const FieldSystem *fieldSystem, const int targetMapPropModelID, MapProp **mapPropOut, int *mapMatrixIndex)
{
    for (u8 i = 0; i < QUADRANT_COUNT; i++) {
        MapPropManager *mapPropMan;
        LandDataManager_GetLoadedMapPropManager(i, fieldSystem->landDataMan, &mapPropMan);
        for (u8 j = 0; j < MAX_LOADED_MAP_PROPS; j++) {
            MapProp *mapProp = MapPropManager_GetLoadedProp(mapPropMan, j);
            int mapPropModelID = MapProp_GetModelID(mapProp);

            if (mapPropModelID == targetMapPropModelID) {
                if (mapPropOut != NULL) {
                    *mapPropOut = mapProp;
                }

                if (mapMatrixIndex != NULL) {
                    *mapMatrixIndex = LandDataManager_GetLoadedMapMatrixIndex(fieldSystem->landDataMan, i);
                }

                return TRUE;
            }
        }
    }

    return FALSE;
}

BOOL sub_0204AA5C(const FieldSystem *fieldSystem, const int *mapPropModelIDs, const u8 mapPropModelIDsCount, MapProp **mapPropOut, int *mapPropModelIDOut)
{
    for (u8 i = 0; i < QUADRANT_COUNT; i++) {
        MapPropManager *mapPropMan;
        LandDataManager_GetLoadedMapPropManager(i, fieldSystem->landDataMan, &mapPropMan);
        for (u8 j = 0; j < MAX_LOADED_MAP_PROPS; j++) {
            MapProp *mapProp = MapPropManager_GetLoadedProp(mapPropMan, j);
            int mapPropModelID = MapProp_GetModelID(mapProp);

            for (u8 k = 0; k < mapPropModelIDsCount; k++) {
                if (mapPropModelID == mapPropModelIDs[k]) {
                    if (mapPropOut != NULL) {
                        *mapPropOut = mapProp;
                    }

                    if (mapPropModelIDOut != NULL) {
                        *mapPropModelIDOut = mapPropModelID;
                    }

                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}
