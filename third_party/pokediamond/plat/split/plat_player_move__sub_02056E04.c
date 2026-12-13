#include "player_move.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/field/map.h"
#include "constants/map_object.h"
#include "generated/game_records.h"
#include "generated/movement_actions.h"

#include "struct_decls/map_object.h"
#include "struct_defs/player_data.h"

#include "field/field_system.h"
#include "global/utility.h"
#include "overlay005/land_data_manager_decl.h"
#include "overlay005/ov5_021DFB54.h"
#include "overlay009/ov9_02249960.h"

#include "dynamic_map_features.h"
#include "game_records.h"
#include "inlines.h"
#include "map_object.h"
#include "map_object_move.h"
#include "map_tile_behavior.h"
#include "persisted_map_features_init.h"
#include "player_avatar.h"
#include "sound_playback.h"
#include "terrain_collision_manager.h"
#include "unk_020655F4.h"

typedef BOOL (*TileBehaviorFunc)(u8);

typedef struct {
    TileBehaviorFunc func;
    u32 tileMove;
} TileBehaviorCheck;

typedef struct {
    s16 dx;
    s16 dy;
    s16 dz;
    s16 padding;
} DistortionWorldStepDirection;

BOOL PlayerAvatar_CheckStartMoveInternal(PlayerAvatar *playerAvatar, int dir);
void PlayerAvatar_StartMoveInit(PlayerAvatar *playerAvatar, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_EnableTileBehaviorCheck(PlayerAvatar *playerAvatar);
void PlayerAvatar_PlayWalkSE(PlayerAvatar *playerAvatar);
BOOL PlayerAvatar_TryMoveFromCurTileBehavior(PlayerAvatar *playerAvatar, int dir);
u32 PlayerAvatar_GetTileMovement(PlayerAvatar *playerAvatar, int dir);
int PlayerAvatar_TryMoveTileBehavior(PlayerAvatar *playerAvatar, u32 tileMove, int dir);
void PlayerAvatar_ClearTileForcedMovement(PlayerAvatar *playerAvatar);
enum PlayerHeightChange PlayerAvatar_CheckIceHeightChange(PlayerAvatar *playerAvatar, int dir);
BOOL PlayerAvatar_UpdateIceSpeedFromHeightChange(PlayerAvatar *playerAvatar, enum PlayerHeightChange heightChange);
void PlayerAvatar_SetIceMovement(PlayerAvatar *playerAvatar, int dir);
void PlayerAvatar_SetMovementFromState(PlayerAvatar *playerAvatar, const LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_Normal(PlayerAvatar *playerAvatar, MapObject *mapObj, const LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);
int PlayerAvatar_UpdateMoveState2(PlayerAvatar *playerAvatar, int dir);
enum AvatarMoveState PlayerAvatar_ValidateState(enum AvatarMoveState moveState);
enum MovementAction MapObject_GetDeepSnowMovementAction(MapObject *mapObj, u8 tileBehavior, enum MovementAction defaultAction);
static int MapObject_DummyReturnMovementAction(MapObject *mapObj, u8 tileBehavior, int movementAction);
int PlayerAvatar_UpdateMoveState(PlayerAvatar *playerAvatar, int dir);
void PlayerAvatar_SetMovement_NotMoving(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_Moving(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
static void PlayerAvatar_SetMovement_NormalOverworld(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
static void PlayerAvatar_SetMovement_DistortionFloor(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
static void PlayerAvatar_SetMovement_DistortionWestWall(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
static void PlayerAvatar_SetMovement_DistortionEastWall(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
static void PlayerAvatar_SetMovement_DistortionCeiling(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_Turning(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_Bike(PlayerAvatar *playerAvatar, MapObject *mapObj, const LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_TryCyclingGearChange(PlayerAvatar *playerAvatar, u16 pad);
int PlayerAvatar_GetMovementActionFromSpeed(PlayerAvatar *playerAvatar, int dir);
int PlayerAvatar_AccelerateBike(PlayerAvatar *playerAvatar);
int PlayerAvatar_DecelerateBike(PlayerAvatar *playerAvatar);
void PlayerAvatar_SetMovement_BikeThirdGear(PlayerAvatar *playerAvatar, MapObject *mapObj, const LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);
int PlayerAvatar_UpdateBikeStateThirdGear(PlayerAvatar *playerAvatar, int dir);
int PlayerAvatarBikeState_GetMoveStateThirdGear(int bikeState);
int PlayerAvatar_GetBikeStateThirdGear(PlayerAvatar *playerAvatar, int dir);
void PlayerAvatar_SetMovement_BikeThirdGearStop(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_BikeThirdGearMoving(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_BikeThirdGearTurning(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_BikeThirdGearBrake(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_BikeFourthGear(PlayerAvatar *playerAvatar, MapObject *mapObj, const LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);
enum AvatarBikeState PlayerAvatar_UpdateBikeStateFourthGear(PlayerAvatar *playerAvatar, int dir);
enum AvatarMoveState PlayerAvatarBikeState_GetMoveStateFourthGear(enum AvatarBikeState bikeState);
enum AvatarBikeState PlayerAvatar_GetBikeStateFourthGear(PlayerAvatar *playerAvatar, int dir);
void PlayerAvatar_SetMovement_BikeFourthGearStop(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_BikeFourthGearMoving(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_BikeFourthGearTurning(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
void PlayerAvatar_SetMovement_BikeFourthGearBrake(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);
u32 PlayerAvatar_CheckMapObjCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
static BOOL PlayerAvatar_WillJump(PlayerAvatar *playerAvatar, MapObject *mapObj, int direction);
static BOOL PlayerAvatar_WillJumpTwice(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_WillWarp(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_WillHitBikeRamp(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_WillBeOnWater(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_WillBeOnBikeBridge(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_CheckBikeCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
static BOOL PlayerAvatar_WillBeOnWaterDistortion(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
static int PlayerAvatar_CheckDistortionMapObjectCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
static BOOL PlayerAvatar_WillJumpTwiceDistortion(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
enum FaceDirection Movement_FaceLeftRightFromInput(u16 pad);
enum FaceDirection Movement_FaceUpDownFromInput(u16 pad);
enum FaceDirection PlayerAvatar_CalcFaceDirectionInternal(PlayerAvatar *playerAvatar, u16 pressedKeys, u16 heldKeys);
BOOL MovementAction_IsWalkOnSpotSlow(enum MovementAction pamovementActionram0);
void PlayerAvatar_IncrementStepsRecord(PlayerAvatar *playerAvatar);
BOOL PlayerAvatar_IsOnBikeBridgeWrongDirection(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);
BOOL PlayerAvatar_IsOnCyclingRoadBridge(PlayerAvatar *playerAvatar, u32 tileBehavior, int dir);
void PlayerAvatar_SetMovement(PlayerAvatar *playerAvatar, MapObject *mapObj, enum MovementAction movementAction, int actionSpeed);

extern const DistortionWorldStepDirection sDistortionStepDirectionFloor[4];

extern const DistortionWorldStepDirection sDistortionStepDirectionWestWall[4];

extern const DistortionWorldStepDirection sDistortionStepDirectionEastWall[4];

extern const DistortionWorldStepDirection sDistortionStepDirectionCeiling[4];

extern const TileBehaviorCheck sTileBehaviorCheckTable[];
extern int (*const sTileMovementFunctions[6])(PlayerAvatar *, int);

/**
 * Main function that handles player movement, called by the field system when processing input.
 */
void PlayerAvatar_MoveMain(PlayerAvatar *playerAvatar, const LandDataManager *landManager, int dir, u16 keyPad, u16 keyPress, BOOL tappedPoketch);

/**
 * Checks if the player has begun moving. Only calls the internal function.
 *
 * @return TRUE if the player has begun moving, FALSE if the player is still
 */
BOOL PlayerAvatar_CheckStartMove(PlayerAvatar *playerAvatar, int dir);

/**
 * Checks if the player has begun moving. Internal function.
 *
 * @return TRUE if the player has begun moving, FALSE if the player is still
 */
BOOL PlayerAvatar_CheckStartMoveInternal(PlayerAvatar *playerAvatar, int dir);

/**
 * Initializes the a player's movement action by turning them in the facing direction and ending the previous step.
 */
void PlayerAvatar_StartMoveInit(PlayerAvatar *playerAvatar, int dir, u16 keyPad, u16 keyPress);

/**
 * Enables the player to check for tile behaviors that cause forced movement
 */
void PlayerAvatar_EnableTileBehaviorCheck(PlayerAvatar *playerAvatar);

/**
 * Plays the sound effect associated with the player's current and next underfoot tile.
 */
void PlayerAvatar_PlayWalkSE(PlayerAvatar *playerAvatar);

/**
 * Updates the Player Avatar's player move state based on their current state and underfoot tile.
 */
void PlayerAvatar_UpdatePlayerMoveState(PlayerAvatar *playerAvatar);

/**
 * Clears to Player Avatar's move state, player move state, and speed
 */
void PlayerAvatar_ClearMoveState(PlayerAvatar *playerAvatar);

/**
 * Check function for PlayerAvatar_ForceStopMovement
 *
 * @return TRUE if PlayerAvatar_ForceStopMovement should be called
 */
BOOL PlayerAvatar_CheckForceStopMovement(PlayerAvatar *playerAvatar);

/**
 * Stops the player avatar's movement and turns them to face in the given direction
 */
void PlayerAvatar_ForceStopMovement(PlayerAvatar *playerAvatar, int dir);

/**
 * Gets the player avatar's current underfoot tile movment and immeidately tries the corresponding movement function.
 *
 * @return TRUE is the tile movement function altered the player's movement
 */
BOOL PlayerAvatar_TryMoveFromCurTileBehavior(PlayerAvatar *playerAvatar, int dir);

/**
 * Gets the corresponding tile movement enum associated with the player's current underfoot tile.
 *
 * @return enum TileBehavior
 */
u32 PlayerAvatar_GetTileMovement(PlayerAvatar *playerAvatar, int dir);

extern const TileBehaviorCheck sTileBehaviorCheckTable[5];

/**
 * Calls the special tile movement function based on the given tileMove index
 *
 * @return TRUE is the tile movement function altered the player's movement
 */
BOOL PlayerAvatar_TryMoveTileBehavior(PlayerAvatar *playerAvatar, u32 tileMove, int dir);

/**
 * Default movement function when there is no tile behavior that forces a special movement underfoot.
 *
 * @return FALSE
 */
BOOL PlayerAvatar_TileMove_None(PlayerAvatar *playerAvatar, int dir);

/**
 * Movement function for Ice tiles. Causes sliding until an object is hit.
 */
BOOL PlayerAvatar_TileMove_Ice(PlayerAvatar *playerAvatar, int dir);

/**
 * Movement function for Bike Slope tiles. Causes the player to go up if they're going north, on a bike, and are at full speed. Causes the player to go down when going south.
 */
BOOL PlayerAvatar_TileMove_BikeSlope(PlayerAvatar *playerAvatar, int dir);

/**
 * Movement function for Bike Ramp tiles. Causes the player to launch east if on a bike.
 */
BOOL PlayerAvatar_TileMove_BikeRampEast(PlayerAvatar *playerAvatar, int dir);

/**
 * Movement function for Bike Ramp tiles. Causes the player to launch west if on a bike.
 */
BOOL PlayerAvatar_TileMove_BikeRampWest(PlayerAvatar *playerAvatar, int dir);

/**
 * Movement function for Cycling Road tiles. Causes the player to be forced downward if there's no input.
 */
BOOL PlayerAvatar_TileMove_CyclingRoadDown(PlayerAvatar *playerAvatar, int dir);

extern BOOL (*const sTileMovementFunctions[TILE_MOVE_MAX])(PlayerAvatar *, int);

/**
 * Clears the forced movement caused by special file behavior, resetting all relevant flags.
 */
void PlayerAvatar_ClearTileForcedMovement(PlayerAvatar *playerAvatar);

/**
 * Checks if the player's height changes while moving on ice. Used for Snowpoint City gym
 *
 * @return enum PlayerHeightChange
 */
enum PlayerHeightChange PlayerAvatar_CheckIceHeightChange(PlayerAvatar *playerAvatar, int dir);

/**
 * Increasse the speed if the height change is lower and decreases the speed if the height change is higher. For use in the Snowpoint City gym.
 *
 * @return TRUE if the speed is updated or at max speed, FALSE if the speed attempted to decrease while at min speed.
 */
BOOL PlayerAvatar_UpdateIceSpeedFromHeightChange(PlayerAvatar *playerAvatar, enum PlayerHeightChange heightChange);

/**
 * Set movement function for the forced movement caused by ice tiles.
 */
void PlayerAvatar_SetIceMovement(PlayerAvatar *playerAvatar, int dir);

/**
 * General set movement function. Branches into the corresponding set movements for walking, surfing, and biking.
 */
void PlayerAvatar_SetMovementFromState(PlayerAvatar *playerAvatar, const LandDataManager *landManager, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for walking, running, and surfing
 */
void PlayerAvatar_SetMovement_Normal(PlayerAvatar *playerAvatar, MapObject *mapObj, const LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);

/**
 * Calls PlayerAvatar_UpdateMoveState with redundant checks
 */
int PlayerAvatar_UpdateMoveState2(PlayerAvatar *playerAvatar, int dir);

/**
 * Returns the input state if it's a valid state, otherwise errors
 *
 * @return moveState
 */
enum AvatarMoveState PlayerAvatar_ValidateState(enum AvatarMoveState moveState);

/**
 * Gets the movement action corresponding to the tileBehavior if the tileBehavior is a type of deep snow
 *
 * @return enum MovementAction or defaultAction if not in deep snow
 */
enum MovementAction MapObject_GetDeepSnowMovementAction(MapObject *mapObj, u8 tileBehavior, enum MovementAction defaultAction);

/**
 * Dummy function. Returns the movementAction input
 *
 * @return movementAction
 */
int MapObject_DummyReturnMovementAction(MapObject *mapObj, u8 tileBehavior, int movementAction);

/**
 * Updates and returns the player avatars current movement state
 *
 * @return enum AvatarMoveState
 */
int PlayerAvatar_UpdateMoveState(PlayerAvatar *playerAvatar, int nextDir);

/**
 * Set movement function for the not moving state while walking, running, or surfing
 */
void PlayerAvatar_SetMovement_NotMoving(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for the moving state while walking, running, or surfing. Accounts for distortion world.
 */
void PlayerAvatar_SetMovement_Moving(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for the moving state while walking, running, or surfing in the overworld.
 */
void PlayerAvatar_SetMovement_NormalOverworld(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for the moving state while walking, running, or surfing on the distortion floor.
 */
void PlayerAvatar_SetMovement_DistortionFloor(PlayerAvatar *playerAvatar, MapObject *mapObject, int dir, u16 unused3, u16 keyPress);

/**
 * Common set movement function for the moving state while walking, running, or surfing in the distortion world. Called by all gravity variants.
 */
void PlayerAvatar_UpdateMovement_NormalDistortion(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress, const int *walkActionTable, const int *runActionTable, const int *surfActionTable, const int *collisionActionTable, const int *turnDirTable);

/**
 * Set movement function for the moving state while walking, running, or surfing on the distortion west wall.
 */
void PlayerAvatar_SetMovement_DistortionWestWall(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for the moving state while walking, running, or surfing on the distortion east wall.
 */
void PlayerAvatar_SetMovement_DistortionEastWall(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for the moving state while walking, running, or surfing on the distortion ceiling.
 */
void PlayerAvatar_SetMovement_DistortionCeiling(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for the moving state while turning. Accounts for the distortion world.
 */
void PlayerAvatar_SetMovement_Turning(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for biking. Branches based on the cycling gear
 */
void PlayerAvatar_SetMovement_Bike(PlayerAvatar *playerAvatar, MapObject *mapObj, const LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);

/**
 * Changes the bike gear when the player is on the bike and the B button is pressed.
 */
void PlayerAvatar_TryCyclingGearChange(PlayerAvatar *playerAvatar, u16 pad);

/**
 * Gets the movement action in the current direction based on the player avatar's current speed.
 */
int PlayerAvatar_GetMovementActionFromSpeed(PlayerAvatar *playerAvatar, int dir);

/**
 * Accelerates the player's speed while on the bike. Max of 3.
 *
 * @return TRUE if the player is at maximum speed.
 */
int PlayerAvatar_AccelerateBike(PlayerAvatar *playerAvatar);

/**
 * Accelerates the player's speed while on the bike. Max of 3.
 *
 * @return TRUE if the player isn't at minimum speed.
 */
int PlayerAvatar_DecelerateBike(PlayerAvatar *playerAvatar);

/**
 * Set movement function for the bike in third gear.
 */
void PlayerAvatar_SetMovement_BikeThirdGear(PlayerAvatar *playerAvatar, MapObject *mapObj, const LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);

/**
 * Gets the current bike state and updates the Player Avatar's move state accordingly
 *
 * @return enum AvatarBikeState
 */
int PlayerAvatar_UpdateBikeStateThirdGear(PlayerAvatar *playerAvatar, int dir);

/**
 * Gets the enum AvatarMoveState from the given enum AvatarBikeState
 *
 * @return enum AvatarMoveState
 */
int PlayerAvatarBikeState_GetMoveStateThirdGear(int bikeState);

/**
 * Gets the Player Avatar's current bike state, calculated when the function is called.
 *
 * @return enum AvatarBikeState
 */
int PlayerAvatar_GetBikeStateThirdGear(PlayerAvatar *playerAvatar, int dir);

/**
 * Set movement function for a stopped bike in third gear.
 */
void PlayerAvatar_SetMovement_BikeThirdGearStop(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for a moving bike in third gear.
 */
void PlayerAvatar_SetMovement_BikeThirdGearMoving(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for a turning bike in third gear.
 */
void PlayerAvatar_SetMovement_BikeThirdGearTurning(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for a braking bike in third gear.
 */
void PlayerAvatar_SetMovement_BikeThirdGearBrake(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for the bike in fourth gear.
 */
void PlayerAvatar_SetMovement_BikeFourthGear(PlayerAvatar *playerAvatar, MapObject *mapObj, const LandDataManager *landDataManager, int dir, u16 keyPad, u16 keyPress);

/**
 * Gets the current bike state and updates the Player Avatar's move state accordingly
 *
 * @return enum AvatarBikeState
 */
enum AvatarBikeState PlayerAvatar_UpdateBikeStateFourthGear(PlayerAvatar *playerAvatar, int dir);

/**
 * Gets the enum AvatarMoveState from the given enum AvatarBikeState
 *
 * @return enum AvatarMoveState
 */
enum AvatarMoveState PlayerAvatarBikeState_GetMoveStateFourthGear(enum AvatarBikeState bikeState);

/**
 * Gets the Player Avatar's current bike state, calculated when the function is called.
 *
 * @return enum AvatarBikeState
 */
enum AvatarBikeState PlayerAvatar_GetBikeStateFourthGear(PlayerAvatar *playerAvatar, int dir);

/**
 * Set movement function for a stopped bike in fourth gear.
 */
void PlayerAvatar_SetMovement_BikeFourthGearStop(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for a moving bike in fourth gear.
 */
void PlayerAvatar_SetMovement_BikeFourthGearMoving(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for a turning bike in fourth gear.
 */
void PlayerAvatar_SetMovement_BikeFourthGearTurning(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Set movement function for a braking bike in fourth gear.
 */
void PlayerAvatar_SetMovement_BikeFourthGearBrake(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir, u16 keyPad, u16 keyPress);

/**
 * Sets the player avatar's movement action, action speed, and map object's animation code
 */
void PlayerAvatar_SetMovement(PlayerAvatar *playerAvatar, MapObject *mapObj, enum MovementAction movementAction, int speed);

/**
 * Gets the collision flag mask from the next tile behavior and player map object collision
 *
 * @return Collision mask as specified by PLAYER_COLLISION_ flags
 */
u32 PlayerAvatar_CheckCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int direction);

/**
 * Checks the collision of the player avatar's map object
 *
 * @return Collision mask as specified by MAP_OBJ_COLLISION_ flags
 */
u32 PlayerAvatar_CheckMapObjCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);

/**
 * Checks if the next collision is a jump tile
 *
 * @return TRUE if the next tile behavior is a Jump tile in the given direction
 */
BOOL PlayerAvatar_WillJump(PlayerAvatar *playerAvatar, MapObject *mapObj, int direction);

/**
 * Checks if the next collision is a jump twice tile
 *
 * @return TRUE if the next tile behavior is a Jump Twice tile in the given direction
 */
BOOL PlayerAvatar_WillJumpTwice(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);

/**
 * Checks if the next collision is a warp or door tile
 *
 * @return TRUE if the current tile behavior is a Warp tile or the next tile is a Door tile in the given direction is a Door tile
 */
BOOL PlayerAvatar_WillWarp(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);

/**
 * Checks if the next collision is a bike ramp tile
 *
 * @return TRUE if the next tile behavior is a Bike Ramp tile in the given direction
 */
BOOL PlayerAvatar_WillHitBikeRamp(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir)
{
    if (dir != DIR_NONE) {
        FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
        int x = MapObject_GetX(mapObj) + MapObject_GetDxFromDir(dir);
        int z = MapObject_GetZ(mapObj) + MapObject_GetDzFromDir(dir);
        u8 tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, x, z);

        if (dir == DIR_EAST && TileBehavior_IsBikeRampEastward(tileBehavior)) {
            return TRUE;
        }

        if (dir == DIR_WEST && TileBehavior_IsBikeRampWestward(tileBehavior)) {
            return TRUE;
        }
    }

    return FALSE;
}

/**
 * Checks if the next collision is a water tile
 *
 * @return TRUE if the next tile behavior is a Water tile in the given direction
 */
BOOL PlayerAvatar_WillBeOnWater(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir)
{
    if (dir != DIR_NONE) {
        FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
        int x = MapObject_GetX(mapObj) + MapObject_GetDxFromDir(dir);
        int z = MapObject_GetZ(mapObj) + MapObject_GetDzFromDir(dir);
        u8 tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, x, z);

        if (MapObject_IsOnWater(mapObj, tileBehavior)) {
            return TRUE;
        }
    }

    return FALSE;
}

/**
 * Checks if the next collision is a bike bridge
 *
 * @return TRUE if the next tile behavior is a Bike Bridge tile in the given direction
 */
BOOL PlayerAvatar_WillBeOnBikeBridge(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir)
{
    if (dir != DIR_NONE) {
        FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
        int x = MapObject_GetX(mapObj) + MapObject_GetDxFromDir(dir);
        int z = MapObject_GetZ(mapObj) + MapObject_GetDzFromDir(dir);
        u8 tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, x, z);

        if (PlayerAvatar_GetPlayerState(playerAvatar) == PLAYER_AVATAR_CYCLING) {
            if (MapObject_IsOnBikeBridgeNorthSouth(mapObj, tileBehavior) == TRUE) {
                if (dir == DIR_NORTH || dir == DIR_SOUTH) {
                    return FALSE;
                }

                return TRUE;
            }

            if (MapObject_IsOnBikeBridgeEastWest(mapObj, tileBehavior) == TRUE) {
                if (dir == DIR_WEST || dir == DIR_EAST) {
                    return FALSE;
                }

                return TRUE;
            }
        } else if (MapObject_IsOnBikeBridgeNorthSouth(mapObj, tileBehavior) == TRUE || MapObject_IsOnBikeBridgeEastWest(mapObj, tileBehavior) == TRUE) {
            return TRUE;
        }
    }

    return FALSE;
}

/**
 * Checks if the next collision is a tile that doesn't allow bike movement
 *
 * @return TRUE if the player is on a bike and next tile behavior is a tile that doesn't allow bike movement in the given direction
 */
BOOL PlayerAvatar_CheckBikeCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir)
{
    if (dir != DIR_NONE && PlayerAvatar_GetPlayerState(playerAvatar) == PLAYER_AVATAR_CYCLING) {
        FieldSystem *fieldSystem = MapObject_FieldSystem(mapObj);
        int x = MapObject_GetX(mapObj) + MapObject_GetDxFromDir(dir);
        int z = MapObject_GetZ(mapObj) + MapObject_GetDzFromDir(dir);
        u8 tileBehavior = TerrainCollisionManager_GetTileBehavior(fieldSystem, x, z);

        if (MapObject_IsOnWater(mapObj, tileBehavior)) {
            return TRUE;
        }

        if (MapObject_IsOnSnow(mapObj, tileBehavior)) {
            return TRUE;
        }

        if (TileBehavior_IsVeryTallGrass(tileBehavior)) {
            return TRUE;
        }

        if (TileBehavior_IsMud(tileBehavior)) {
            return TRUE;
        }

        if (TileBehavior_IsMudWithGrass(tileBehavior)) {
            return TRUE;
        }
    }

    return FALSE;
}

/**
 * Checks the player avatar's map object's collision in the distortion world
 *
 * @return MAP_OBJ_COLLISION_ mask
 */
int PlayerAvatar_CheckDistortionMapObjectCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);

/**
 * Checks if the next collision is a tile that allows surfing in the distortion world
 *
 * @return TRUE if the player is on a bike and next tile behavior is a distortion world surf tile in the given direction
 */
BOOL PlayerAvatar_WillBeOnWaterDistortion(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);

/**
 * Gets the collision flag mask from the next tile behavior and player map object collision in the distortion world
 *
 * @return Collision mask as specified by PLAYER_COLLISION_ flags
 */
u32 PlayerAvatar_CheckDistortionCollision(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);

/**
 * Checks if the next collision is a tile that jumps twice in the distortion world
 *
 * @return TRUE if the player is on a bike and next tile behavior is a distortion world jump twice tile in the given direction
 */
BOOL PlayerAvatar_WillJumpTwiceDistortion(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);

/**
 * Calculates the player's direction based on their most recent movement. Wrapper for the internal function.
 *
 * @return enum FaceDirection
 */
enum FaceDirection PlayerAvatar_CalcFaceDirection(PlayerAvatar *playerAvatar, u16 pressedKeys, u16 heldKeys)
{
    return PlayerAvatar_CalcFaceDirectionInternal(playerAvatar, pressedKeys, heldKeys);
}

/**
 * Gets the facing direction, only considering left and right directions
 *
 * @return FACE_LEFT, FACE_RIGHT, or FACE_NONE
 */
enum FaceDirection Movement_FaceLeftRightFromInput(u16 pad)
{
    if (pad & PAD_KEY_LEFT) {
        return FACE_LEFT;
    }

    if (pad & PAD_KEY_RIGHT) {
        return FACE_RIGHT;
    }

    return FACE_NONE;
}

/**
 * Gets the facing direction, only considering up and down directions
 *
 * @return FACE_UP, FACE_DOWN, or FACE_NONE
 */
enum FaceDirection Movement_FaceUpDownFromInput(u16 pad)
{
    if (pad & PAD_KEY_UP) {
        return FACE_UP;
    }

    if (pad & PAD_KEY_DOWN) {
        return FACE_DOWN;
    }

    return FACE_NONE;
}

/**
 * Internal function to calculate the player's facing direction based on their most recent movement direction
 *
 * @return enum FaceDirection
 */
enum FaceDirection PlayerAvatar_CalcFaceDirectionInternal(PlayerAvatar *playerAvatar, u16 pressedKeys, u16 heldKeys)
{
    enum FaceDirection inputFaceLeftOrRight = Movement_FaceLeftRightFromInput(heldKeys);
    enum FaceDirection inputFaceUpOrDown = Movement_FaceUpDownFromInput(heldKeys);

    if (inputFaceLeftOrRight == FACE_NONE) {
        return inputFaceUpOrDown;
    }

    if (inputFaceUpOrDown == FACE_NONE) {
        return inputFaceLeftOrRight;
    }

    int dir = PlayerAvatar_GetMovingDir(playerAvatar);
    enum FaceDirection avatarFaceLeftOrRight = PlayerAvatar_GetFaceLeftOrRight(playerAvatar);
    enum FaceDirection avatarFaceUpOrDown = PlayerAvatar_GetFaceUpOrDown(playerAvatar);

    if (dir != DIR_NONE) {
        if (inputFaceLeftOrRight == avatarFaceLeftOrRight && inputFaceUpOrDown == avatarFaceUpOrDown) {
            return dir;
        }

        if (inputFaceUpOrDown != avatarFaceUpOrDown) {
            return inputFaceUpOrDown;
        }

        return inputFaceLeftOrRight;
    }

    return inputFaceUpOrDown;
}

/**
 * Checks if the player's map object animation is set or the player's current movement action is walking on a slow spot
 *
 * @return LocalMapObj_IsAnimationSet or MovementAction_IsWalkOnSpotSlow
 */
BOOL PlayerAvatar_IsAnimationSetOrWalkOnSpotSlow(PlayerAvatar *playerAvatar)
{
    MapObject *mapObj = PlayerAvatar_GetMapObject(playerAvatar);

    if (LocalMapObj_IsAnimationSet(mapObj) == TRUE) {
        return TRUE;
    }

    enum MovementAction movementAction = MapObject_GetMovementAction(mapObj);

    if (MovementAction_IsWalkOnSpotSlow(movementAction) == TRUE) {
        return TRUE;
    }

    return FALSE;
}

/**
 * Checks if the given movement action is a slow walk spot
 *
 * @return TRUE if the given movementAction is MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_[direction]
 */
BOOL MovementAction_IsWalkOnSpotSlow(enum MovementAction movementAction)
{
    switch (movementAction) {
    case MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_NORTH:
    case MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_SOUTH:
    case MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_WEST:
    case MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_EAST:
        return TRUE;
    }

    return FALSE;
}

/**
 * Checks if the run button is held
 *
 * @return TRUE if PAD_BUTTON_B is on
 */
BOOL PlayerAvatar_IsRunButtonHeld(PlayerAvatar *playerAvatar, u16 pad)
{
    if (pad & PAD_BUTTON_B) {
        return TRUE;
    }

    return FALSE;
}

/**
 * Checks if the player is currently in the run action
 *
 * @return TRUE if the player avatar's movement action is MOVEMENT_ACTION_RUN_[direction]
 */
BOOL PlayerAvatar_IsRunning(PlayerAvatar *playerAvatar)
{
    u32 movementAction = PlayerAvatar_GetMovementAction(playerAvatar);

    switch (movementAction) {
    case MOVEMENT_ACTION_RUN_NORTH:
    case MOVEMENT_ACTION_RUN_SOUTH:
    case MOVEMENT_ACTION_RUN_WEST:
    case MOVEMENT_ACTION_RUN_EAST:
        return TRUE;
    }

    return FALSE;
}

/**
 * Gets and updates the move state based on the player avatar's current player state.
 *
 * @return enum AvatarMoveState
 */
enum AvatarMoveState PlayerAvatar_GetMoveStateFromPlayerAvatarState(PlayerAvatar *playerAvatar, int dir)
{
    int tempState, avatarMoveState, state = PlayerAvatar_GetPlayerState(playerAvatar);

    switch (state) {
    case PLAYER_AVATAR_WALKING:
    case PLAYER_AVATAR_SURFING:
        tempState = PlayerAvatar_UpdateMoveState(playerAvatar, dir);
        avatarMoveState = PlayerAvatar_ValidateState(tempState);
        break;
    case PLAYER_AVATAR_CYCLING:
        if (PlayerAvatar_GetCyclingGear(playerAvatar) == 1) {
            tempState = PlayerAvatar_GetBikeStateFourthGear(playerAvatar, dir);
            avatarMoveState = PlayerAvatarBikeState_GetMoveStateFourthGear(tempState);
        } else {
            tempState = PlayerAvatar_GetBikeStateFourthGear(playerAvatar, dir);
            avatarMoveState = PlayerAvatarBikeState_GetMoveStateFourthGear(tempState);
        }

        break;
    default:
        avatarMoveState = AVATAR_MOVE_STATE_NONE;
        GF_ASSERT(FALSE);
    }

    return avatarMoveState;
}

/**
 * Gets the movement action code associated with the player's current movement action speed or collision type.
 *
 * @return enum MovementAction
 */
u32 PlayerAvatar_GetMovementActionAnimCode(PlayerAvatar *playerAvatar, u16 pressedKeys, u16 heldKeys, int actionSpeed, int isRunning, int _collision);

/**
 * Checks if the player avatar's map object's animation code has been set
 *
 * @return LocalMapObj_IsAnimationSet(playerMapObj)
 */
BOOL PlayerAvatar_IsMapObjectAnimationSet(PlayerAvatar *playerAvatar);

/**
 * Sets the player avatar's movement action, action speed, and map object's animation code
 */
void PlayerAvatar_SetMapObjMovement(PlayerAvatar *playerAvatar, enum MovementAction movementAction, int speed);

/**
 * Gets the tile behavior in the direction of the player
 *
 * @return Tile behavior as specified by TILE_BEHAVIOR_ enum
 */
u32 PlayerAvatar_GetTileBehaviorFromDir(PlayerAvatar *playerAvatar, int dir);

/**
 * Gets the coordinates in the direction of the player, outputed into x and z
 *
 * @return Sets *x and *z values to coordinates in the direction of the player
 */
void PlayerAvatar_MoveCoordsInDirection(PlayerAvatar *playerAvatar, int dir, int *x, int *z);

/**
 * Gets the coordinates directly in front of the player, outputed into x and z
 *
 * @return Sets *x and *z values to coordinates directly in front of the player
 */
void PlayerAvatar_GetFacingTileCoords(PlayerAvatar *playerAvatar, int *x, int *z);

/**
 * Increments the RECORD_STEPS record by one
 */
void PlayerAvatar_IncrementStepsRecord(PlayerAvatar *playerAvatar);

/**
 * Checks if the player is on an elevated bike-only bridge and if they're facing the wrong direction if they're on that bridge
 *
 * @return FALSE if the player is not on the bridge or is on the bridge and facing the right direction, TRUE if the player is on the bridge and facing the wrong direction
 */
BOOL PlayerAvatar_IsOnBikeBridgeWrongDirection(PlayerAvatar *playerAvatar, MapObject *mapObj, int dir);

/**
 * Checks if the player is on a bridge tile on cycling road, so their movement can be forced down
 *
 * @return TRUE if the player is on a bicycle on cyling road while the current tile behavior is an elevated bridge
 */
BOOL PlayerAvatar_IsOnCyclingRoadBridge(PlayerAvatar *playerAvatar, u32 tileBehavior, int dir);

/**
 * Gets the distortion world position in the step of a given direction of the player.
 *
 * @return Sets xOut, yOut, and zOut to the coordinates in a step distance of the given direction of the player
 */
void PlayerAvatar_GetStepDistortionWorldPos(PlayerAvatar *playerAvatar, int dir, int *xOut, int *yOut, int *zOut);

/**
 * Gets the current tile behavior of the tile the player is facing in the distortion world.
 *
 * @return enum TileBehavior
 */
u32 PlayerAvatar_GetDistortionFacingTileBehaviour(PlayerAvatar *playerAvatar, int distortionDir);

/**
 * Gets the current tile behavior of the tile the player is on in the distortion world.
 *
 * @return enum TileBehavior
 */
u32 PlayerAvatar_GetDistortionCurrTileBehaviour(PlayerAvatar *playerAvatar);

/**
 * Gets the distortion world position of the direction the player is currently facing in.
 *
 * @return Sets xOut, yOut, and zOut to the coordinates in front of the player
 */
void PlayerAvatar_GetFacingDistortionWorldPos(PlayerAvatar *const playerAvatar, int *xOut, int *yOut, int *zOut);
