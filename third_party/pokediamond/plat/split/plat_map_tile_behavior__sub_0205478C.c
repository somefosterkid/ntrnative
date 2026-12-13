#include "map_tile_behavior.h"

#include "constants/field/map_tile_behaviors.h"

// clang-format off
extern const u8 sTileBehaviorFlags[];
// clang-format on

BOOL TileBehavior_IsTallGrass(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_TALL_GRASS;
}

BOOL TileBehavior_IsVeryTallGrass(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_VERY_TALL_GRASS;
}

BOOL TileBehavior_IsTable(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_TABLE;
}

BOOL TileBehavior_IsDoor(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_DOOR;
}

BOOL TileBehavior_IsWarpEntranceEast(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WARP_ENTRANCE_EAST;
}

BOOL TileBehavior_IsWarpEntranceWest(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WARP_ENTRANCE_WEST;
}

BOOL TileBehavior_IsWarpEntranceNorth(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WARP_ENTRANCE_NORTH;
}

BOOL TileBehavior_IsWarpEntranceSouth(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WARP_ENTRANCE_SOUTH;
}

BOOL TileBehavior_IsWarpEast(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WARP_EAST;
}

BOOL TileBehavior_IsWarpWest(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WARP_WEST;
}

BOOL TileBehavior_IsWarpNorth(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WARP_NORTH;
}

BOOL TileBehavior_IsWarpSouth(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WARP_SOUTH;
}

BOOL TileBehavior_IsSurfable(u8 behavior)
{
    return (sTileBehaviorFlags[behavior] & TILE_BEHAVIOR_FLAG_SURFABLE) != 0;
}

BOOL TileBehavior_IsSand(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_SAND;
}

BOOL TileBehavior_IsShallowWater(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_SHALLOW_WATER;
}

BOOL TileBehavior_IsJumpNorth(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_JUMP_NORTH;
}

BOOL TileBehavior_IsJumpSouth(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_JUMP_SOUTH;
}

BOOL TileBehavior_IsJumpWest(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_JUMP_WEST;
}

BOOL TileBehavior_IsJumpEast(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_JUMP_EAST;
}

BOOL TileBehavior_IsJumpNorthTwice(u8 behavior);

BOOL TileBehavior_IsJumpSouthTwice(u8 behavior);

BOOL TileBehavior_IsJumpWestTwice(u8 behavior);

BOOL TileBehavior_IsJumpEastTwice(u8 behavior);

BOOL TileBehavior_IsPC(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_PC;
}

BOOL TileBehavior_IsTownMap(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_TOWN_MAP;
}

BOOL TileBehavior_IsPastoriaGymHighGround(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_PASTORIA_GYM_H_GROUND;
}

BOOL TileBehavior_IsPastoriaGymMiddleGround(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_PASTORIA_GYM_M_GROUND;
}

BOOL TileBehavior_IsPastoriaGymLowGround(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_PASTORIA_GYM_L_GROUND;
}

BOOL TileBehavior_HasDynamicHeightCollision(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_DYNAMIC_HEIGHT_COLLISION;
}

BOOL TileBehavior_IsEscalatorFlipFace(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_ESCALATOR_FLIP_FACE;
}

BOOL TileBehavior_IsEscalator(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_ESCALATOR;
}

BOOL TileBehavior_IsWarpStairsEast(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WARP_STAIRS_EAST;
}

BOOL TileBehavior_IsWarpStairsWest(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WARP_STAIRS_WEST;
}

BOOL TileBehavior_IsIce(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_ICE;
}

BOOL TileBehavior_IsRockClimbNorthSouth(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_ROCK_CLIMB_N_S;
}

BOOL TileBehavior_IsRockClimbEastWest(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_ROCK_CLIMB_E_W;
}

BOOL TileBehavior_IsSmallBookshelf1(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_SMALL_BOOKSHELF_1;
}

BOOL TileBehavior_IsSmallBookshelf2(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_SMALL_BOOKSHELF_2;
}

BOOL TileBehavior_IsBookshelf1(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BOOKSHELF_1;
}

BOOL TileBehavior_IsBookshelf2(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BOOKSHELF_2;
}

BOOL TileBehavior_IsTrashCan(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_TRASH_CAN;
}

BOOL TileBehavior_IsMartShelf1(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_MART_SHELF_1;
}

BOOL TileBehavior_IsMartShelf2(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_MART_SHELF_2;
}

BOOL TileBehavior_IsMartShelf3(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_MART_SHELF_3;
}

BOOL TileBehavior_IsMud(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_MUD || behavior == TILE_BEHAVIOR_MUD_DEEP;
}

BOOL TileBehavior_IsDeepMud(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_MUD_DEEP;
}

BOOL TileBehavior_IsMudWithGrass(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_MUD_WITH_GRASS || behavior == TILE_BEHAVIOR_MUD_DEEP_WITH_GRASS;
}

BOOL TileBehavior_IsDeepMudWithGrass(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_MUD_DEEP_WITH_GRASS;
}

BOOL TileBehavior_IsSnow(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_SNOW_DEEP
        || behavior == TILE_BEHAVIOR_SNOW_DEEPER
        || behavior == TILE_BEHAVIOR_SNOW_DEEPEST
        || behavior == TILE_BEHAVIOR_SNOW_SHALLOW;
}

BOOL TileBehavior_IsShallowSnow(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_SNOW_SHALLOW;
}

BOOL TileBehavior_IsDeepSnow(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_SNOW_DEEP;
}

BOOL TileBehavior_IsDeeperSnow(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_SNOW_DEEPER;
}

BOOL TileBehavior_IsDeepestSnow(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_SNOW_DEEPEST;
}

BOOL TileBehavior_IsBikeSlope(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BIKE_SLOPE_TOP || behavior == TILE_BEHAVIOR_BIKE_SLOPE_BOTTOM;
}

BOOL TileBehavior_IsBikeSlopeTop(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BIKE_SLOPE_TOP;
}

BOOL TileBehavior_IsBikeSlopeBottom(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BIKE_SLOPE_BOTTOM;
}

BOOL TileBehavior_IsBikeRampEastward(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BIKE_RAMP_EASTWARD;
}

BOOL TileBehavior_IsBikeRampWestward(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BIKE_RAMP_WESTWARD;
}

BOOL TileBehavior_IsCaveFloor(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_CAVE_FLOOR;
}

BOOL TileBehavior_IsWaterfall(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_WATERFALL;
}

BOOL TileBehavior_IsBikeParking(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BIKE_PARKING;
}

BOOL TileBehavior_BlocksMovementNorthward(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BLOCK_NORTHWARD
        || behavior == TILE_BEHAVIOR_BLOCK_NORTH_AND_EAST
        || behavior == TILE_BEHAVIOR_BLOCK_NORTH_AND_WEST
        || behavior == TILE_BEHAVIOR_BLOCK_NORTH_AND_SOUTH;
}

BOOL TileBehavior_BlocksMovementSouthward(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BLOCK_SOUTHWARD
        || behavior == TILE_BEHAVIOR_BLOCK_SOUTH_AND_EAST
        || behavior == TILE_BEHAVIOR_BLOCK_SOUTH_AND_WEST
        || behavior == TILE_BEHAVIOR_BLOCK_NORTH_AND_SOUTH;
}

BOOL TileBehavior_BlocksMovementWestward(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BLOCK_WESTWARD
        || behavior == TILE_BEHAVIOR_BLOCK_NORTH_AND_WEST
        || behavior == TILE_BEHAVIOR_BLOCK_SOUTH_AND_WEST
        || behavior == TILE_BEHAVIOR_BLOCK_EAST_AND_WEST;
}

BOOL TileBehavior_BlocksMovementEastward(u8 behavior)
{
    return behavior == TILE_BEHAVIOR_BLOCK_EASTWARD
        || behavior == TILE_BEHAVIOR_BLOCK_NORTH_AND_EAST
        || behavior == TILE_BEHAVIOR_BLOCK_SOUTH_AND_EAST
        || behavior == TILE_BEHAVIOR_BLOCK_EAST_AND_WEST;
}

BOOL TileBehavior_IsPuddle(u8 behavior);

BOOL TileBehavior_HasEncounters(u8 behavior);

BOOL TileBehavior_IsTV(u8 behavior);

BOOL TileBehavior_HasReflectiveSurface(u8 behavior);

BOOL TileBehavior_IsSlideEastward(u8 behavior);

BOOL TileBehavior_IsSlideWestward(u8 behavior);

BOOL TileBehavior_IsSlideNorthward(u8 behavior);

BOOL TileBehavior_IsSlideSouthward(u8 behavior);

BOOL TileBehavior_IsWarpPanel(u8 behavior);

BOOL TileBehavior_IsBridgeStart(u8 behavior);

BOOL TileBehavior_IsBridge(u8 behavior);

BOOL TileBehavior_IsBridgeOverWater(u8 behavior);

BOOL TileBehavior_IsBridgeOverSand(u8 behavior);

BOOL TileBehavior_IsBridgeOverSnow(u8 behavior);

BOOL TileBehavior_IsBikeBridgeNorthSouth(u8 behavior);

BOOL TileBehavior_IsBikeBridgeEastWest(u8 behavior);

BOOL TileBehavior_IsNull(u8 behavior);

u8 GetNullTileBehaviorID(void);

BOOL TileBehavior_IsReflective(u8 behavior);

BOOL TileBehavior_IsSnowWithShadows(u8 behavior);

BOOL TileBehavior_ForbidsExplorationKit(u8 behavior);
