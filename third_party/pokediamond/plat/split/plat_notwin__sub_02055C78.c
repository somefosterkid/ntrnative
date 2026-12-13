/* sub_02055C78: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/map_object.h"
#include "constants/player_avatar.h"
#include "generated/movement_actions.h"
#include "location.h"
#include "map_object.h"
#include "map_object_move.h"
#include "nitro/fs/file.h"
#include "player_avatar.h"
#include "player_move.h"
#include "struct_decls/map_object.h"
#include "unk_020655F4.h"

void sub_02056B5C(PlayerAvatar *playerAvatar, MapObject *mapObj, int action);
void PlayerAvatar_ClearTileForcedMovement(PlayerAvatar *playerAvatar);
enum PlayerHeightChange PlayerAvatar_CheckIceHeightChange(PlayerAvatar *playerAvatar, int dir);
BOOL PlayerAvatar_UpdateIceSpeedFromHeightChange(PlayerAvatar *playerAvatar, enum PlayerHeightChange heightChange);
void PlayerAvatar_SetIceMovement(PlayerAvatar *playerAvatar, int dir);

BOOL sub_02055C78(PlayerAvatar *playerAvatar, int dir)
{
    MapObject *mapObj = PlayerAvatar_GetMapObject(playerAvatar);
    int moveDir = MapObject_GetMovingDir(mapObj);
    enum PlayerHeightChange heightChange = PlayerAvatar_CheckIceHeightChange(playerAvatar, moveDir);
    u32 collision = PlayerAvatar_CheckCollision(playerAvatar, mapObj, moveDir);

    PlayerAvatar_SetForceMovement(playerAvatar, TRUE);

    if (collision != PLAYER_COLLISION_NONE) {
        PlayerAvatar_ClearTileForcedMovement(playerAvatar);

        if (heightChange != PLAYER_HEIGHT_CHANGE_INCREASE) {
            PlayerAvatar_SetIgnoreTileBehavior(playerAvatar, 1);
            PlayerAvatar_SetMoveState(playerAvatar, AVATAR_MOVE_STATE_NONE);
            return FALSE;
        }

        moveDir = Direction_GetOpposite(moveDir);
        collision = PlayerAvatar_CheckCollision(playerAvatar, mapObj, moveDir);

        if (collision != PLAYER_COLLISION_NONE) {
            return FALSE;
        }

        MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_LOCK_DIR | MAP_OBJ_STATUS_PAUSE_ANIMATION);
        sub_02056B5C(playerAvatar, mapObj, MovementAction_TurnActionTowardsDir(moveDir, MOVEMENT_ACTION_WALK_SLOW_NORTH));
        PlayerAvatar_SetIgnoreTileBehavior(playerAvatar, 1);
        PlayerAvatar_SetForceMovement(playerAvatar, TRUE);
        PlayerAvatar_SetFaceDirection(playerAvatar, FACE_NONE, FACE_NONE);
        PlayerAvatar_SetMoveState(playerAvatar, AVATAR_MOVE_STATE_MOVING);

        return TRUE;
    }

    if (PlayerAvatar_UpdateIceSpeedFromHeightChange(playerAvatar, heightChange) == FALSE) {
        PlayerAvatar_ClearTileForcedMovement(playerAvatar);

        moveDir = Direction_GetOpposite(moveDir);
        collision = PlayerAvatar_CheckCollision(playerAvatar, mapObj, moveDir);

        if (collision != PLAYER_COLLISION_NONE) {
            return FALSE;
        }

        MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_LOCK_DIR | MAP_OBJ_STATUS_PAUSE_ANIMATION);
        sub_02056B5C(playerAvatar, mapObj, MovementAction_TurnActionTowardsDir(moveDir, MOVEMENT_ACTION_WALK_SLOW_NORTH));
        PlayerAvatar_SetIgnoreTileBehavior(playerAvatar, 1);
        PlayerAvatar_SetForceMovement(playerAvatar, TRUE);
        PlayerAvatar_SetFaceDirection(playerAvatar, FACE_NONE, FACE_NONE);
    } else {
        MapObject_SetStatusFlagOn(mapObj, MAP_OBJ_STATUS_LOCK_DIR | MAP_OBJ_STATUS_PAUSE_ANIMATION);
        PlayerAvatar_SetIceMovement(playerAvatar, moveDir);
    }

    PlayerAvatar_SetMoveState(playerAvatar, AVATAR_MOVE_STATE_MOVING);
    return TRUE;
}
