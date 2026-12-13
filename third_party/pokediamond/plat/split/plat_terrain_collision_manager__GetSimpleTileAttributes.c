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

BOOL GetSimpleTileAttributes(const FieldSystem *fieldSystem, const int tileX, const int tileZ, u16 *attributes)
{
    const LandDataManager *landDataMan = fieldSystem->landDataMan;

    int mapMatrixWidth = MapMatrix_GetWidth(fieldSystem->mapMatrix);
    int mapMatrixWidthTiles = mapMatrixWidth * MAP_TILES_COUNT_X;

    u32 mapMatrixX = tileX / MAP_TILES_COUNT_X;
    u32 mapMatrixZ = tileZ / MAP_TILES_COUNT_Z;
    u32 mapMatrixIndex = mapMatrixX + mapMatrixZ * mapMatrixWidth;

    u32 tileIndex = (tileZ % MAP_TILES_COUNT_Z) * MAP_TILES_COUNT_X + (tileX % MAP_TILES_COUNT_X);
    u16 const *terrainAttributes = TerrainAttributes_Get(mapMatrixIndex, fieldSystem->terrainAttributes);
    *attributes = terrainAttributes[tileIndex];

    return TRUE;
}
