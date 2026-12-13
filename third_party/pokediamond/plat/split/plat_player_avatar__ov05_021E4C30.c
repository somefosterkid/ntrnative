#include "player_avatar.h"

#include <nitro.h>
#include <string.h>

#include "constants/field/dynamic_map_features.h"
#include "constants/scrcmd.h"
#include "generated/movement_types.h"
#include "generated/object_events_gfx.h"

#include "struct_decls/map_object.h"
#include "struct_decls/map_object_manager.h"
#include "struct_defs/player_data.h"

#include "field/field_system.h"
#include "overlay005/ov5_021F61BC.h"
#include "overlay005/surf_mount_renderer.h"

#include "heap.h"
#include "map_object.h"
#include "map_object_move.h"
#include "overworld_anim_manager.h"

static PlayerAvatar *PlayerAvatar_Alloc(void);
static void PlayerAvatar_Init(PlayerAvatar *playerAvatar, int param1, int param2, PlayerData *param3);
static void PlayerAvatar_AddMapObject(PlayerAvatar *playerAvatar, const MapObjectManager *param1, int param2, int param3, int param4, int param5);
static MapObject *MapObjectMan_GetPlayerMapObjectCheckNull(const MapObjectManager *mapObjMan);
static void PlayerAvatar_TurnOnMovementFlagBits(PlayerAvatar *playerAvatar, u32 param1);
static void PlayerAvatar_ClearMovementFlag(PlayerAvatar *playerAvatar, u32 param1);
static u32 PlayerAvatar_GetMovementFlag(PlayerAvatar *playerAvatar, u32 param1);
static void PlayerAvatar_SetPlayerData(PlayerAvatar *playerAvatar, PlayerData *param1);
static u32 PlayerData_GetAvatarState(PlayerData *player);
static void PlayerData_SetAvatarState(PlayerData *player, u32 state);
static void PlayerAvatar_PlayerData_SetAvatarState(PlayerAvatar *playerAvatar, u32 state);

/**
 * Creates and initializes a new Player Avatar map object
 */
PlayerAvatar *PlayerAvatar_New(const MapObjectManager *mapObjMan, int x, int z, int dir, int playerState, int gender, int dpSprite, PlayerData *playerData);

/**
 * Creates a new Player Avatar and loads its corresponding map object from an already existing map object
 *
 * @return playerAvatar
 */
PlayerAvatar *PlayerAvatar_NewLoad(const MapObjectManager *mapObjMan, PlayerData *playerData, int gender);

/**
 * Initializes a PlayerAvatar with dynamic map features, like starting on a surf mount
 */
void PlayerAvatar_InitMapFeatures(PlayerAvatar *playerAvatar, int dynamicMapFeaturesID);

/**
 * Frees the player avatar
 */
void PlayerAvatar_Free(PlayerAvatar *playerAvatar);

/**
 * Deletes the player avatar and its associated map object
 */
void PlayerAvatar_Delete(PlayerAvatar *playerAvatar);

/**
 * Allocates memory for a player avatar and zero initializes it
 *
 * @return playerAvatar
 */
PlayerAvatar *PlayerAvatar_Alloc(void);

/**
 * Initializes an existing player avatar
 */
void PlayerAvatar_Init(PlayerAvatar *playerAvatar, int playerState, int gender, PlayerData *player);

/**
 * Creates and adds a map object for the Player Avatar
 */
void PlayerAvatar_AddMapObject(PlayerAvatar *playerAvatar, const MapObjectManager *mapObjMan, int sprite, int dir, int x, int z);

/**
 * Gets the first map object with MOVEMENT_TYPE_PLAYER, which is the map object associated with the Player Avatar
 *
 * @return The MapObject * associated with the PlayerAvatar
 */
MapObject *MapObjectMan_GetPlayerMapObject(const MapObjectManager *mapObjMan);

/**
 * Gets the map object associated with the PlayerAvatar, throws an error when NULL
 *
 * @return The MapObject * associated with the PlayerAvatar
 */
MapObject *MapObjectMan_GetPlayerMapObjectCheckNull(const MapObjectManager *mapObjMan);

/**
 * Gets the facing direction of the player avatar's map object
 *
 * @return facing direction
 */
int PlayerAvatar_GetFacingDir(PlayerAvatar *const playerAvatar);

/**
 * Sets the facing direction of the player avatar's map object if the change direction lock is off
 */
void PlayerAvatar_TryFace(PlayerAvatar *playerAvatar, int dir);

/**
 * Gets the moving direction of the player avatar's map object
 *
 * @return moving direction
 */
int PlayerAvatar_GetMovingDir(PlayerAvatar *const playerAvatar);

/**
 * Gets the distortion world direction of the player avatar's map object
 *
 * @return facing direction when on the floor, moving direction otherwise
 */
int PlayerAvatar_GetDistortionDir(PlayerAvatar *const playerAvatar);

/**
 * Gets the X position of the player avatar's map object
 *
 * @return xPos
 */
int PlayerAvatar_GetXPos(PlayerAvatar *const playerAvatar);

/**
 * Gets the Z position of the player avatar's map object
 *
 * @return zPos
 */
int PlayerAvatar_GetZPos(PlayerAvatar *const playerAvatar);

/**
 * Gets the previous X position of the player avatar's map object
 *
 * @return xPosPrev
 */
int PlayerAvatar_XPosPrev(PlayerAvatar *const playerAvatar);

/**
 * Gets the previous Z position of the player avatar's map object
 *
 * @return zPosPrev
 */
int PlayerAvatar_ZPosPrev(PlayerAvatar *const playerAvatar);

/**
 * Gets the position vector of the player avatar's map object and stores it in pos
 */
void PlayerAvatar_GetPosPtr(PlayerAvatar *const playerAvatar, VecFx32 *pos);

/**
 * Gets the position vector of the player avatar's map object
 *
 * @return VecFx32 *pos
 */
const VecFx32 *PlayerAvatar_GetPos(PlayerAvatar *const playerAvatar);

/**
 * Sets the Player Avatar's move state, specified by enum AvatarMoveState
 */
void PlayerAvatar_SetMoveState(PlayerAvatar *playerAvatar, int state);

/**
 * Gets the Player Avatar's move state, specified by enum AvatarMoveState
 *
 * @return playerAvatar->moveState
 */
int PlayerAvatar_GetMoveState(const PlayerAvatar *playerAvatar);

/**
 * Sets the player avatar's player move state, specified by PlayerMoveState
 */
void PlayerAvatar_SetPlayerMoveState(PlayerAvatar *playerAvatar, int moveState);

/**
 * Gets the player avatar's move state, specified by PlayerMoveState
 *
 * @return playerAvatar->playerMoveState
 */
int PlayerAvatar_GetPlayerMoveState(const PlayerAvatar *playerAvatar);

/**
 * Shows or hides the Player Avatar based on the specification of visible
 */
void PlayerAvatar_SetVisible(PlayerAvatar *playerAvatar, BOOL visible);

/**
 * Directly sets the Player Avatar's mapObject
 */
void PlayerAvatar_SetMapObject(PlayerAvatar *playerAvatar, MapObject *mapObject);

/**
 * Gets the Player Avatar's map object
 *
 * @return playerAvatar->mapObject
 */
MapObject *PlayerAvatar_GetMapObject(PlayerAvatar *playerAvatar);

/**
 * Gets a constant Player Avatar's map object
 *
 * @return playerAvatar->mapObject
 */
const MapObject *PlayerAvatar_GetConstMapObject(const PlayerAvatar *playerAvatar);

/**
 * Sets the player avatar's state, specified by enum PlayerAvatarState
 */
void PlayerAvatar_SetPlayerState(PlayerAvatar *playerAvatar, int playerState);

/**
 * Gets the player's avatar state, specified by enum PlayerAvatarState
 *
 * @return playerAvatar->playerAvatarState
 */
int PlayerAvatar_GetPlayerState(PlayerAvatar *playerAvatar);

/**
 * Sets the request state flag's bits without overwriting the existing requests
 */
void PlayerAvatar_TurnOnRequestStateBit(PlayerAvatar *playerAvatar, u32 requestState);

/**
 * Sets the request state flag while overwriting the existing requests
 */
void PlayerAvatar_SetRequestStateFlag(PlayerAvatar *playerAvatar, u32 requestState);

/**
 * Gets the request state flag
 *
 * @return playerAvatar->requestStateFlag
 */
u32 PlayerAvatar_GetRequestStateFlag(PlayerAvatar *playerAvatar)
{
    return playerAvatar->requestStateFlag;
}

/**
 * Sets the player avatar's gender
 */
void PlayerAvatar_SetGender(PlayerAvatar *playerAvatar, int gender);

/**
 * Gets the player avatar's gender
 *
 * @return gender
 */
int PlayerAvatar_GetGender(PlayerAvatar *playerAvatar);

/**
 * Sets the player avatar's movement flag without overwriting the existing flag
 */
void PlayerAvatar_TurnOnMovementFlagBits(PlayerAvatar *playerAvatar, u32 flag);

/**
 * Clears the given bits of the movement flag
 */
void PlayerAvatar_ClearMovementFlag(PlayerAvatar *playerAvatar, u32 flag);

/**
 * Gets the bitmap of the player avatar's movement flag and the given flag
 *
 * @return playerAvatar->movementFlag & flag
 */
u32 PlayerAvatar_GetMovementFlag(PlayerAvatar *playerAvatar, u32 flag);

/**
 * Gets the movement speed of the player avatar
 *
 * @return playerAvatar->speed
 */
int PlayerAvatar_GetSpeed(PlayerAvatar *playerAvatar);

/**
 * Sets the movement speed of the player avatar
 */
void PlayerAvatar_SetSpeed(PlayerAvatar *playerAvatar, int speed);

/**
 * Sets the movement speed of the player avatar to 0
 */
void PlayerAvatar_ClearSpeed(PlayerAvatar *playerAvatar);

/**
 * Adds dSpeed to the movement speed of the player avatar, capped out at maxSpeed
 *
 * @return playerAvatar->speed
 */
int PlayerAvatar_AddMoveSpeed(PlayerAvatar *playerAvatar, int dSpeed, int maxSpeed);

/**
 * Sets the horizontal facing direction of the player avatar
 */
void PlayerAvatar_SetFaceLeftOrRight(PlayerAvatar *playerAvatar, enum FaceDirection leftOrRight);

/**
 * Gets the horizontal facing direction of the player avatar
 *
 * @return playerAvatar->faceLeftOrRight
 */
enum FaceDirection PlayerAvatar_GetFaceLeftOrRight(PlayerAvatar *playerAvatar);

/**
 * Sets the vertical facing direction of the player avatar
 *
 */
void PlayerAvatar_SetFaceUpOrDown(PlayerAvatar *playerAvatar, enum FaceDirection faceUpOrDown);

/**
 * Gets the vertical facing direction of the player avatar
 *
 * @return playerAvatar->faceUpOrDown
 */
enum FaceDirection PlayerAvatar_GetFaceUpOrDown(PlayerAvatar *playerAvatar);

/**
 * Sets the horizontal and vertical facing directions of the player avatar
 */
void PlayerAvatar_SetFaceDirection(PlayerAvatar *playerAvatar, enum FaceDirection faceLeftOrRight, enum FaceDirection faceUpOrDown);

/**
 * Sets the surf mount animation manager for the player avatar
 */
void PlayerAvatar_SetSurfMountAnimManager(PlayerAvatar *playerAvatar, OverworldAnimManager *surfMountAnimMan);

/**
 * Gets the surf mount animation manager for the player avatar
 *
 * @return playerAvatar->surfMountAnimMan
 */
OverworldAnimManager *PlayerAvatar_GetSurfMountAnimManager(PlayerAvatar *playerAvatar);

/**
 * Sets the player data for the player avatar
 */
void PlayerAvatar_SetPlayerData(PlayerAvatar *playerAvatar, PlayerData *player);

/**
 * Gets the player data for the player avatar
 *
 * @return playerAvatar->player
 */
PlayerData *PlayerAvatar_PlayerData(PlayerAvatar *playerAvatar);

/**
 * Sets the movement action for the player avatar, specified by enum MovementAction
 */
void PlayerAvatar_SetMovementAction(PlayerAvatar *playerAvatar, u32 movementAction);

/**
 * Gets the movement action for the player avatar, specified by enum MovementAction
 *
 * @return playerAvatar->movementAction
 */
u32 PlayerAvatar_GetMovementAction(PlayerAvatar *playerAvatar);

/**
 * Sets player avatar's movement action speed as specified by enum PlayerMovementActionSpeed
 */
void PlayerAvatar_SetMovementActionSpeed(PlayerAvatar *playerAvatar, int movementActionSpeed);

/**
 * Sets player avatar's movement action speed as specified by enum PlayerMovementActionSpeed
 *
 * @return playerAvatar->movementActionSpeed
 */
int PlayerAvatar_GetMovementActionSpeed(PlayerAvatar *playerAvatar);

/**
 * Sets the player avatar's movement action, specified by enum MovementAction, and movement action speed, specified by enum PlayerMovementActionSpeed
 */
void PlayerAvatar_SetMovementActionAndSpeed(PlayerAvatar *playerAvatar, u32 movementAction, int movementActionSpeed);

/**
 * Zero-initializes playerData
 */
void PlayerData_Init(PlayerData *playerData);

/**
 * Checks if the player has the running shoes flag
 *
 * @return playerData->runningShoes == TRUE
 */
int PlayerData_HasRunningShoes(PlayerData *playerData);

/**
 * Sets the player's running shoes flag
 */
void PlayerData_SetRunningShoes(PlayerData *playerData, BOOL flag);

/**
 * Gets the gear that the bike is currently in
 *
 * @return playerData->cyclingGear
 */
int PlayerData_GetCyclingGear(PlayerData *playerData);

/**
 * Sets the gear the bike is currently in
 */
void PlayerData_SetCyclingGear(PlayerData *playerData, int gear);

/**
 * Sets the gear the bike is currently in
 */
void PlayerAvatar_SetCyclingGear(PlayerAvatar *playerAvatar, int gear);

/**
 * Gets the gear that the bike is currently in
 *
 * @return playerAvatar->playerData->cyclingGear
 */
int PlayerAvatar_GetCyclingGear(PlayerAvatar *playerAvatar);

/**
 * Gets the player's current state, as specified by enum PlayerAvatarState
 *
 * @return playerData->playerState
 */
u32 PlayerData_GetAvatarState(PlayerData *player);

/**
 * Sets the player's avatar state, as specified by enum PlayerAvatarState
 */
void PlayerData_SetAvatarState(PlayerData *player, u32 playerState);

/**
 * Sets the avatar state, as specified by enum PlayerAvatarState, of the internal playerData
 */
void PlayerAvatar_PlayerData_SetAvatarState(PlayerAvatar *playerAvatar, u32 playerState);

/**
 * Sets the player avatar's map object's position and direction
 */
void PlayerAvatar_SetPosDirFromVec(PlayerAvatar *playerAvatar, const VecFx32 *pos, int dir);

/**
 * Sets the player avatar's map object's position and direction
 */
void PlayerAvatar_SetPosDirFromCoords(PlayerAvatar *playerAvatar, int x, int z, int dir);

/**
 * Sets the player avatar's map object's height (y position)
 */
void Player_SetYPos(PlayerAvatar *playerAvatar, fx32 y);

/**
 * Enables or disables the height calculation of the player avatar's map object
 */
void PlayerAvatar_SetHeightCalculationEnabled(PlayerAvatar *playerAvatar, BOOL heightCalculationEnabled);

/**
 * Enables or disables the height calculation of the player avatar's map object. Recalculates the height if enabled.
 */
void PlayerAvatar_SetHeightCalculationEnabledAndUpdate(PlayerAvatar *playerAvatar, BOOL heightCalculationEnabled);

/**
 * Gets the OBJ_EVENT_GFX_ constant associated with the given player state and gender
 *
 * @return OBJ_EVENT_GFX_ constant (default OBJ_EVENT_GFX_PLAYER_M)
 */
int Player_GetSpriteFromStateAndGender(int playerState, int gender);

/**
 * Gets an enum PlayerTransitions associated with the enum PlayerAvatarState
 *
 * @return enum PlayerTransitions
 */
u32 Player_ConvertStateToTransition(int playerState);

/**
 * Gets the field system's playerAvatar, which is always the main player
 *
 * @return fieldSystem->playerAvatar
 */
PlayerAvatar *FieldSystem_GetPlayerAvatar(FieldSystem *fieldSystem);

/**
 * Sets the movement flag that forces a player's movement, taking away control
 */
void PlayerAvatar_SetForceMovement(PlayerAvatar *playerAvatar, int flag);

/**
 * Checks if the player avatar is currently being forced to move without player input
 *
 * @return TRUE if the AVATAR_MOVE_FORCED flag is on
 */
BOOL PlayerAvatar_CheckForcedMovement(PlayerAvatar *playerAvatar);

/**
 * Sets the movement flag that causes a player to ignore tile behavior (such as slipping on ice), usually while their movement is forced
 */
void PlayerAvatar_SetIgnoreTileBehavior(PlayerAvatar *playerAvatar, int flag);

/**
 * Checks the movement flag that causes a player to ignore tile behavior (such as slipping on ice), usually while their movement is forced
 *
 * @return TRUE if the AVATAR_MOVE_IGNORE_TILE_BEHAVIOR flag is on
 */
BOOL PlayerAvatar_CheckIgnoreTileBehavior(PlayerAvatar *playerAvatar);

/**
 * Sets the movement flag that causes a player to start their bike breaks, slowing their movement to a stop
 */
void PlayerAvatar_SetBikeBrake(PlayerAvatar *playerAvatar, int flag);

/**
 * Checks if the player is currently breaking on their bike
 *
 * @return TRUE if the AVATAR_MOVE_BIKE_BRAKE flag is on
 */
BOOL PlayerAvatar_CheckBikeBrake(PlayerAvatar *playerAvatar);

/**
 * Sets the movement flag that forces a player downward while on cycling road
 */
void PlayerAvatar_SetOnCyclingRoad(PlayerAvatar *playerAvatar, BOOL flag);

/**
 * Checks the movement flag that forces a player downward while on cycling road
 *
 * @return TRUE if the AVATAR_MOVE_ON_CYCLING_ROAD flag is on
 */
BOOL PlayerAvatar_IsOnCyclingRoad(PlayerAvatar *playerAvatar);

/**
 * Sets the movement flag that causes a player to escape out of deep mud
 */
void PlayerAvatar_SetEscapedFromDeepMud(PlayerAvatar *playerAvatar, BOOL flag);

/**
 * Checks if the player has escaped from deep mud
 *
 * @return TRUE if the AVATAR_MOVE_ESCAPED_FROM_DEEP_MUD flag is on
 */
BOOL PlayerAvatar_CheckEscapedFromDeepMud(PlayerAvatar *playerAvatar);

/**
 * Sets the movement flag that indicates a player is moving through mud
 */
void PlayerAvatar_SetMoveThroughMudFlag(PlayerAvatar *playerAvatar, BOOL flag);

/**
 * Checks the movement flag that indicates a player is moving through mud
 *
 * @return TRUE if the AVATAR_MOVE_MOVE_THROUGH_MUD flag is on
 */
BOOL PlayerAvatar_CheckMoveThroughMudFlag(PlayerAvatar *playerAvatar);

/**
 * Sets the movement flag that indicates the player is currently taking a single step
 */
void PlayerAvatar_StartStep(PlayerAvatar *playerAvatar);

/**
 * Sets the movement flag that indicates the player has finished taking a single step
 */
void PlayerAvatar_EndStep(PlayerAvatar *playerAvatar);

/**
 * Checks if the player is currently taking a step
 *
 * @return TRUE if the AVATAR_MOVE_STEP is on
 */
BOOL PlayerAvatar_CheckStep(PlayerAvatar *playerAvatar);

/**
 * Sets the movement flag that forces a player's movement while retaining their current speed, taking away control
 */
void PlayerAvatar_SetForceMovementRetainSpeed(PlayerAvatar *playerAvatar, BOOL flag);

/**
 * Checks if the player avatar is currently being forced to move while retaining their initial speed without player input
 *
 * @return TRUE if the AVATAR_MOVE_FORCED flag is on
 */
int PlayerAvatar_CheckForcedMovementRetainSpeed(PlayerAvatar *playerAvatar);

/**
 * Sets the player avatar's distortion movement flags based on the given enum AvatarDistortionState
 */
void PlayerAvatar_SetDistortionState(PlayerAvatar *playerAvatar, enum AvatarDistortionState state);

/**
 * Gets the player avatar's enum AvatarDistortionState based on the set distortion state movement flags
 */
enum AvatarDistortionState PlayerAvatar_MapDistortionState(PlayerAvatar *const playerAvatar);

/**
 * Checks if the current gravity in the distortion world has changed to require a differnt movement script than normal field movement functions would allow for
 *
 * @return TRUE if the current distortion state is anything except AVATAR_DISTORTION_STATE_NONE or AVATAR_DISTORTION_STATE_ACTIVE
 */
BOOL PlayerAvatar_DistortionGravityChanged(PlayerAvatar *const playerAvatar);

/**
 * Checks if the current gravity in the distortion world is on the floor
 *
 * @return TRUE if the current distortion state is AVATAR_DISTORTION_STATE_NONE, AVATAR_DISTORTION_STATE_ACTIVE, or AVATAR_DISTORTION_STATE_FLOOR
 */
BOOL PlayerAvatar_DistortionStateOnFloor(PlayerAvatar *const playerAvatar);
